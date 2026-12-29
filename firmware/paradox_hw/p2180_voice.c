/* Paradox 2180 - voice commands (see p2180_voice.h). */
#include "p2180_voice.h"

#include <stdio.h>
#include <string.h>
#include <math.h>

#include "cy_pdl.h"
#include "cybsp.h"
#include "FreeRTOS.h"
#include "task.h"
#include "queue.h"

#include "voicecommand.h"

#define CH_A            2U                      /* the mic answers on one of these */
#define CH_B            3U
#define MIC_IRQ_PRIO    6U
#define RING_LEN        16384U                  /* ~1 s of audio, power of two      */
#define TASK_PRIO       4U                      /* above the GFX task (3): the UI must not starve the mic */
#define TASK_STACK      2048U                   /* words                            */

extern const cy_stc_pdm_pcm_channel_config_t channel_2_config;   /* BSP (design.modus) */
extern const cy_stc_pdm_pcm_channel_config_t channel_3_config;

static const char *const k_names[P2180_VC_COUNT] = {
    "unlabeled", "background_noise", "flashlight_on", "weather", "sos",
    "unknown_speech", "music", "scan", "lock_device", "take_picture", "paradox"
};

static int16_t           s_ring[RING_LEN];
static volatile uint32_t s_wr, s_rd;            /* free-running indices             */
static volatile uint32_t s_count, s_drop;       /* samples captured / lost          */
static QueueHandle_t     s_events;
static float             s_floor = -1.0f;      /* room noise energy (per sample)   */
static bool              s_reset_model;        /* clear the model's 2 s context    */
static TickType_t        s_voice_until;        /* gate open until this tick        */

/* ------------------------------------------------------------------------ */
/* PDM interrupt: FIFO -> ring buffer                                         */
/* ------------------------------------------------------------------------ */
static volatile uint32_t s_sel = (P2180_VOICE_MIC_CH == 2) ? CH_A : CH_B;   /* channel fed to the model */
static volatile int32_t  s_peak[2];             /* per-channel peak, reset by the task */

static void read_ch(uint32_t ch)
{
    uint32_t st = Cy_PDM_PCM_Channel_GetInterruptStatusMasked(CYBSP_PDM_HW, (uint8_t) ch);
    if (st & CY_PDM_PCM_INTR_RX_TRIGGER) {
        uint32_t n = Cy_PDM_PCM_Channel_GetNumInFifo(CYBSP_PDM_HW, (uint8_t) ch);
        const uint32_t k = ch - CH_A;
        while (n--) {
            int16_t v = (int16_t) Cy_PDM_PCM_Channel_ReadFifo(CYBSP_PDM_HW, (uint8_t) ch);
            int32_t a = (v < 0) ? -(int32_t) v : (int32_t) v;
            if (a > s_peak[k]) { s_peak[k] = a; }
            if (ch != s_sel) { continue; }
            if ((s_wr - s_rd) < RING_LEN) {
                s_ring[s_wr & (RING_LEN - 1U)] = v;
                s_wr++;
            } else {
                s_drop++;                       /* model task fell behind */
            }
            s_count++;
        }
    }
    Cy_PDM_PCM_Channel_ClearInterrupt(CYBSP_PDM_HW, (uint8_t) ch, CY_PDM_PCM_INTR_MASK);
}

static void pdm_isr_a(void) { read_ch(CH_A); }
static void pdm_isr_b(void) { read_ch(CH_B); }

static bool ch_start(uint32_t ch, const cy_stc_pdm_pcm_channel_config_t *cfg, IRQn_Type irqn, void (*isr)(void))
{
    Cy_PDM_PCM_Channel_Enable(CYBSP_PDM_HW, (uint8_t) ch);
    if (CY_PDM_PCM_SUCCESS != Cy_PDM_PCM_Channel_Init(CYBSP_PDM_HW, cfg, (uint8_t) ch)) {
        printf("[voice] PDM channel %lu init failed\r\n", (unsigned long) ch);
        return false;
    }
    /* Same hardware gain as the DEEPCRAFT recording firmware. */
    if (CY_PDM_PCM_SUCCESS != Cy_PDM_PCM_SetGain(CYBSP_PDM_HW, (uint8_t) ch, P2180_VOICE_PDM_GAIN)) {
        printf("[voice] PDM gain set failed on channel %lu\r\n", (unsigned long) ch);
    }
    Cy_PDM_PCM_Channel_ClearInterrupt(CYBSP_PDM_HW, (uint8_t) ch, CY_PDM_PCM_INTR_MASK);
    Cy_PDM_PCM_Channel_SetInterruptMask(CYBSP_PDM_HW, (uint8_t) ch, CY_PDM_PCM_INTR_RX_TRIGGER);
    const cy_stc_sysint_t irq = { .intrSrc = irqn, .intrPriority = MIC_IRQ_PRIO };
    Cy_SysInt_Init(&irq, isr);
    NVIC_ClearPendingIRQ(irq.intrSrc);
    NVIC_EnableIRQ(irq.intrSrc);
    return true;
}

static bool mic_start(void)
{
    printf("[voice] PDM pins: CLK P8_5 hsiom %lu, DATA P8_6 hsiom %lu\r\n",
           (unsigned long) Cy_GPIO_GetHSIOM(CYBSP_PDM_CLK_PORT, CYBSP_PDM_CLK_PIN),
           (unsigned long) Cy_GPIO_GetHSIOM(CYBSP_PDM_DATA_PORT, CYBSP_PDM_DATA_PIN));
    if (CY_PDM_PCM_SUCCESS != Cy_PDM_PCM_Init(CYBSP_PDM_HW, &CYBSP_PDM_config)) {
        printf("[voice] PDM init failed\r\n");
        return false;
    }
    bool ok = ch_start(CH_A, &channel_2_config, (IRQn_Type) CYBSP_PDM_CHANNEL_2_IRQ, pdm_isr_a);
    ok = ch_start(CH_B, &channel_3_config, (IRQn_Type) CYBSP_PDM_CHANNEL_3_IRQ, pdm_isr_b) && ok;
    Cy_PDM_PCM_Activate_Channel(CYBSP_PDM_HW, (uint8_t) CH_A);
    Cy_PDM_PCM_Activate_Channel(CYBSP_PDM_HW, (uint8_t) CH_B);
    return ok;
}

/* ------------------------------------------------------------------------ */
/* Model task                                                                 */
/* ------------------------------------------------------------------------ */
static bool is_command(uint32_t c)
{
    return (c != P2180_VC_UNLABELED) && (c != P2180_VC_BACKGROUND) && (c != P2180_VC_UNKNOWN_SPEECH);
}

static void decide(const float *p)
{
    static float      hist[P2180_VOICE_AVG][P2180_VC_COUNT];
    static uint32_t   hn, hi;
    static uint32_t   last = P2180_VC_COUNT, streak;
    static TickType_t awake_until, quiet_until;
    static bool       awake;

    const TickType_t now = xTaskGetTickCount();

    /* Average the last few predictions: one noisy window can't win alone. */
    memcpy(hist[hi], p, sizeof hist[0]);
    hi = (hi + 1U) % (uint32_t) P2180_VOICE_AVG;
    if (hn < (uint32_t) P2180_VOICE_AVG) { hn++; }
    float avg[P2180_VC_COUNT];
    for (uint32_t c = 0U; c < P2180_VC_COUNT; c++) {
        float sum = 0.0f;
        for (uint32_t k = 0U; k < hn; k++) { sum += hist[k][c]; }
        avg[c] = sum / (float) hn;
    }

    if (awake && ((int32_t)(now - awake_until) > 0)) {
        awake = false;
        printf("[voice] listening window closed\r\n");
    }

    /* No speech above the room's noise: ignore whatever the model says. */
    if ((int32_t)(now - s_voice_until) > 0) { streak = 0U; last = P2180_VC_COUNT; return; }

    uint32_t best = 0U;
    for (uint32_t i = 1U; i < P2180_VC_COUNT; i++) { if (avg[i] > avg[best]) { best = i; } }

#if P2180_VOICE_DEBUG
    if (is_command(best) && (avg[best] > 0.35f)) {
        printf("[voice] %-13s %.2f%s\r\n", k_names[best], (double) avg[best], awake ? "  (listening)" : "");
    }
#endif

    /* Which classes can fire right now? */
    float thr;
    if (best == P2180_VC_PARADOX) {
        thr = P2180_VOICE_THR_WAKE;
    } else if (!is_command(best)) {
        streak = 0U; last = P2180_VC_COUNT; return;
    } else if (P2180_VOICE_REQUIRE_WAKE && !awake) {
        streak = 0U; last = P2180_VC_COUNT; return;      /* a command without "Paradox" first */
    } else {
        thr = (best == P2180_VC_SOS) ? P2180_VOICE_THR_SOS
            : (best == P2180_VC_FLASHLIGHT_ON) ? P2180_VOICE_THR_FLASH
            : P2180_VOICE_THR_CMD;
    }

    if (avg[best] < thr) { streak = 0U; last = P2180_VC_COUNT; return; }
    streak = (best == last) ? streak + 1U : 1U;
    last = best;
    if ((streak < (uint32_t) P2180_VOICE_HITS) || ((int32_t)(now - quiet_until) < 0)) { return; }

    p2180_vc_t ev = (p2180_vc_t) best;
    streak = 0U;
    last = P2180_VC_COUNT;

    if (ev == P2180_VC_PARADOX) {
        if (awake) { awake_until = now + pdMS_TO_TICKS(P2180_VOICE_WAKE_MS); return; }  /* just extend */
        awake = true;
        awake_until = now + pdMS_TO_TICKS(P2180_VOICE_WAKE_MS);
        /* Start the command from a clean slate: the model's window would
         * otherwise hold the tail of "Paradox" mixed into the command. */
        s_reset_model = true;
        hn = 0U;
        printf("[voice] >>> paradox (%.2f): listening for %lu s\r\n", (double) avg[best],
               (unsigned long) (P2180_VOICE_WAKE_MS / 1000U));
    } else {
        printf("[voice] >>> %s (%.2f)\r\n", k_names[best], (double) avg[best]);
        awake = false;                                    /* one command per "Paradox" */
        quiet_until = now + pdMS_TO_TICKS(1500U);
        hn = 0U;                                          /* fresh average for the next one */
        s_reset_model = true;
    }
    (void) xQueueSend(s_events, &ev, 0);
}

static void voice_task(void *arg)
{
    (void) arg;
    float out[IMAI_DATA_OUT_COUNT];
    const float k = P2180_VOICE_GAIN / 32768.0f;
#if P2180_VOICE_DEBUG
    TickType_t t_log = xTaskGetTickCount();
    uint32_t c0 = s_count;
    int32_t peak = 0; float acc = 0.0f; uint32_t na = 0U;
#endif

    for (;;) {
        while (s_rd != s_wr) {
            int16_t v = s_ring[s_rd & (RING_LEN - 1U)];
            s_rd++;
            float x = (float) v * k;
            {   /* voice gate: frame energy against a slowly learned noise floor */
                static float e_acc; static uint32_t e_n;
                e_acc += x * x;
                if (++e_n == 256U) {                    /* 16 ms frame */
                    float e = e_acc / 256.0f;
                    e_acc = 0.0f; e_n = 0U;
                    if (s_floor < 0.0f || e < s_floor) { s_floor = e; }          /* falls fast  */
                    else { s_floor += (e - s_floor) * 0.002f; }                 /* rises ~8 s  */
                    if (e > s_floor * P2180_VOICE_VAD_RATIO && e > 1e-7f) {
                        s_voice_until = xTaskGetTickCount() + pdMS_TO_TICKS(P2180_VOICE_VAD_HOLD_MS);
                    }
                }
            }
            (void) VOICE_enqueue(&x);
            while (VOICE_dequeue(out) == IMAI_RET_SUCCESS) { decide(out); if (s_reset_model) { break; } }
            if (s_reset_model) {
                s_reset_model = false;
                VOICE_init();                           /* empty the 2 s window */
            }
#if P2180_VOICE_DEBUG
            int32_t a = (v < 0) ? -(int32_t) v : (int32_t) v;
            if (a > peak) { peak = a; }
            acc += x * x; na++;
#endif
        }
#if P2180_VOICE_DEBUG
        TickType_t now = xTaskGetTickCount();
        if ((now - t_log) >= pdMS_TO_TICKS(5000)) {
            uint32_t c = s_count;
            int32_t pa = s_peak[0], pb = s_peak[1];
            s_peak[0] = 0; s_peak[1] = 0;
            printf("[voice] mic ch%lu %lu samples/s, peak %ld, rms %.4f, room %.4f, dropped %lu | peaks ch2 %ld ch3 %ld\r\n",
                   (unsigned long) s_sel, (unsigned long) ((c - c0) / 5U), (long) peak,
                   (double) sqrtf(na ? acc / (float) na : 0.0f),
                   (double) sqrtf(s_floor > 0.0f ? s_floor : 0.0f), (unsigned long) s_drop,
                   (long) pa, (long) pb);
            /* Feed the model from whichever channel actually carries sound. */
            uint32_t want = (pb > pa) ? CH_B : CH_A;
            if ((P2180_VOICE_MIC_CH == 0) && (want != s_sel) && (((want == CH_B) ? pb : pa) > 50)) {
                s_sel = want;
                printf("[voice] switching the model to channel %lu\r\n", (unsigned long) want);
            }
            c0 = c; peak = 0; acc = 0.0f; na = 0U; t_log = now;
        }
#endif
        vTaskDelay(pdMS_TO_TICKS(10));
    }
}

bool p2180_voice_init(void)
{
    s_events = xQueueCreate(4, sizeof(p2180_vc_t));
    VOICE_init();
    if (!mic_start()) { return false; }
    if (pdPASS != xTaskCreate(voice_task, "voice", TASK_STACK, NULL, TASK_PRIO, NULL)) {
        printf("[voice] task create failed\r\n");
        return false;
    }
    printf("[voice] mic PDM0 ch%lu, gain setting %u, model ready (%u classes)\r\n", (unsigned long) s_sel, (unsigned) P2180_VOICE_PDM_GAIN, (unsigned) P2180_VC_COUNT);
    return true;
}

bool p2180_voice_event_get(p2180_vc_t *cmd)
{
    return (s_events != NULL) && (pdTRUE == xQueueReceive(s_events, cmd, 0));
}

const char *p2180_voice_name(p2180_vc_t c)
{
    return ((uint32_t) c < P2180_VC_COUNT) ? k_names[c] : "?";
}
