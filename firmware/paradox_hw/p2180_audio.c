/**
 * Paradox 2180 - speaker driver. See p2180_audio.h.
 *
 *   audio task: commands -> synth_render() -> ring buffer (~32 ms ahead)
 *   TDM TX ISR: ring buffer -> I2S FIFO (same sample on L and R), zeros if empty
 *   TLV320DAC3100: configured once over the shared I2C bus, then left running
 *
 * Clocks come from the BSP: TDM0 MCLK 2.048 MHz, BCLK = MCLK/4 = 512 kHz,
 * 2 x 16-bit slots -> 16 kHz. The DAC runs NDAC = MDAC = 1, DOSR = 128.
 */
#include <stdio.h>
#include "cy_pdl.h"
#include "cybsp.h"
#include "FreeRTOS.h"
#include "task.h"
#include "queue.h"
#include "p2180_env.h"
#include "p2180_audio.h"

/* ---- tuning --------------------------------------------------------------- */
#define AUD_RATE            16000U
#define AUD_TASK_PRIO       4U          /* above GFX (3) so audio never starves */
#define AUD_TASK_STACK      1024U       /* words */
#define AUD_ISR_PRIO        5U          /* FreeRTOS-safe (configMAX_SYSCALL = 1) */
#define AUD_BLOCK           128U        /* samples rendered per step (8 ms)      */
#define AUD_AHEAD           512U        /* keep ~32 ms queued: low tap latency   */
#define AUD_RING            2048U       /* power of two                          */
#define AUD_FIFO_FRAMES     32U         /* written per FIFO trigger (64 words)   */

/* Speaker loudness chain: DAC digital (0.5 dB steps) -> speaker analog -> class-D. */
#ifndef P2180_DAC_HALF_DB
#define P2180_DAC_HALF_DB   (-12)       /* -6 dB                                   */
#endif
#ifndef P2180_SPK_DRV_GAIN
#define P2180_SPK_DRV_GAIN  2U          /* class-D: 0=6 dB 1=12 dB 2=18 dB 3=24 dB  */
#endif

#define TLV_ADDR            0x18U

/* ---- ring buffer (task writes head, ISR reads tail) ------------------------ */
static int16_t           s_ring[AUD_RING];
static volatile uint32_t s_head, s_tail;
static volatile uint32_t s_underruns;
static TaskHandle_t      s_task;

static void tdm_isr(void)
{
    TDM_TX_STRUCT_Type *tx = CYBSP_TDM_CONTROLLER_0_TX_HW;
    uint32_t st = Cy_AudioTDM_GetTxInterruptStatusMasked(tx);
    if (st & CY_TDM_INTR_TX_FIFO_TRIGGER) {
        uint32_t t = s_tail, h = s_head;
        for (uint32_t i = 0; i < AUD_FIFO_FRAMES; i++) {
            int16_t v = 0;
            if (t != h) { v = s_ring[t & (AUD_RING - 1U)]; t++; }
            else s_underruns++;
            Cy_AudioTDM_WriteTxData(tx, (uint32_t)(uint16_t)v);   /* left  */
            Cy_AudioTDM_WriteTxData(tx, (uint32_t)(uint16_t)v);   /* right */
        }
        s_tail = t;
        BaseType_t woke = pdFALSE;
        if (s_task) vTaskNotifyGiveFromISR(s_task, &woke);
        Cy_AudioTDM_ClearTxInterrupt(tx, CY_TDM_INTR_TX_MASK);
        portYIELD_FROM_ISR(woke);
        return;
    }
    Cy_AudioTDM_ClearTxInterrupt(tx, CY_TDM_INTR_TX_MASK);       /* underflow etc. */
}

static bool tdm_start(void)
{
    static const cy_stc_sysint_t irq = {
        .intrSrc = (IRQn_Type)CYBSP_TDM_CONTROLLER_0_TX_IRQ,
        .intrPriority = AUD_ISR_PRIO,
    };
    TDM_TX_STRUCT_Type *tx = CYBSP_TDM_CONTROLLER_0_TX_HW;

    if (Cy_AudioTDM_Init(CYBSP_TDM_CONTROLLER_0_HW, &CYBSP_TDM_CONTROLLER_0_config) != CY_TDM_SUCCESS) {
        printf("[audio] TDM init failed\r\n");
        return false;
    }
    Cy_SysInt_Init(&irq, tdm_isr);
    NVIC_EnableIRQ(irq.intrSrc);

    Cy_AudioTDM_EnableTx(tx);
    Cy_AudioTDM_ClearTxInterrupt(tx, CY_TDM_INTR_TX_MASK);
    Cy_AudioTDM_SetTxInterruptMask(tx, CY_TDM_INTR_TX_FIFO_TRIGGER);
    for (uint32_t i = 0; i < AUD_FIFO_FRAMES * 2U; i++) Cy_AudioTDM_WriteTxData(tx, 0U);   /* prime */
    Cy_AudioTDM_ActivateTx(tx);
    return true;
}

/* ---- TLV320DAC3100 over the shared bus ---------------------------------------- */
static uint8_t s_page = 0xFF;

static bool tlv_wr(uint8_t page, uint8_t reg, uint8_t val)
{
    if (page != s_page) {
        const uint8_t p[2] = { 0x00, page };
        if (!p2180_sbus_write(TLV_ADDR, p, 2)) return false;
        s_page = page;
    }
    const uint8_t b[2] = { reg, val };
    return p2180_sbus_write(TLV_ADDR, b, 2);
}

static bool tlv_init(void)
{
    const uint8_t dac_vol = (uint8_t)(int8_t)P2180_DAC_HALF_DB;
    const uint8_t spk_drv = (uint8_t)(((P2180_SPK_DRV_GAIN & 3U) << 3) | 0x04U);   /* gain, unmuted */
    bool ok = tlv_wr(0, 0x01, 0x01);                  /* software reset */
    s_page = 0xFF;
    vTaskDelay(pdMS_TO_TICKS(10));
    ok = ok
      && tlv_wr(0, 0x04, 0x00)                        /* CODEC_CLKIN = MCLK pin, PLL unused */
      && tlv_wr(0, 0x05, 0x13)                        /* PLL powered down                   */
      && tlv_wr(0, 0x0D, 0x00) && tlv_wr(0, 0x0E, 0x80)   /* DOSR = 128 -> 2.048 MHz / 128 = 16 kHz */
      && tlv_wr(0, 0x1B, 0x00)                        /* I2S, 16-bit, BCLK/WCLK are inputs  */
      && tlv_wr(0, 0x3C, 0x01)                        /* processing block PRB_P1            */
      && tlv_wr(8, 0x01, 0x04)                        /* adaptive filtering on              */
      && tlv_wr(0, 0x74, 0x00)                        /* volume from registers, not pin     */
      && tlv_wr(1, 0x1F, 0x04)                        /* headphone drivers off              */
      && tlv_wr(1, 0x21, 0x4E)                        /* pop removal timing                 */
      && tlv_wr(1, 0x23, 0x44)                        /* DAC L/R -> output mixers           */
      && tlv_wr(1, 0x2A, spk_drv)                     /* class-D stage gain, unmuted        */
      && tlv_wr(1, 0x20, 0x86)                        /* class-D power up                   */
      && tlv_wr(1, 0x26, 0x92)                        /* speaker analog volume, routed      */
      && tlv_wr(0, 0x3F, 0xD4)                        /* DAC L/R power up, soft stepping    */
      && tlv_wr(0, 0x41, dac_vol) && tlv_wr(0, 0x42, dac_vol)
      && tlv_wr(0, 0x40, 0x00);                       /* unmute                             */
    return ok;
}

static bool tlv_clocks_on(void)
{
    return tlv_wr(0, 0x0B, 0x81) && tlv_wr(0, 0x0C, 0x81);   /* NDAC = 1, MDAC = 1, powered */
}

static bool tlv_rd(uint8_t page, uint8_t reg, uint8_t *v)
{
    if (page != s_page) {
        const uint8_t p[2] = { 0x00, page };
        if (!p2180_sbus_write(TLV_ADDR, p, 2)) return false;
        s_page = page;
    }
    return p2180_sbus_read_reg(TLV_ADDR, reg, v, 1);
}

/* Is the chip still set up? A supply dip resets it and the speaker goes silent
 * without any other sign, so look every few seconds and set it up again. */
static void tlv_check(void)
{
    static uint32_t n;
    static bool     was_ok;
    uint8_t dac = 0U, spk = 0U;
    bool answers = tlv_rd(0, 0x3F, &dac) && tlv_rd(1, 0x20, &spk);
    bool ok      = answers && dac == 0xD4U && (spk & 0x80U);
    bool shorted = answers && (spk & 0x01U);               /* class-D short-circuit flag */

    if (ok != was_ok || shorted || (n % 6U) == 1U)
        printf("[audio] speaker chip: %s (dac 0x%02X, spk 0x%02X)%s\r\n",
               !answers ? "NOT ANSWERING" : ok ? "ok" : "lost its settings", dac, spk,
               shorted ? " SHORT on the speaker wires" : "");
    n++;
    was_ok = ok;
    if (!ok) {
        s_page = 0xFF;
        bool again = tlv_init() && tlv_clocks_on();
        printf("[audio] speaker chip set up again: %s\r\n", again ? "ok" : "failed");
    }
}

/* ---- commands --------------------------------------------------------------------- */
typedef enum { C_VOL, C_SFX, C_ALARM, C_SOS, C_MUSIC, C_TONE } cmd_type_t;
typedef struct { uint8_t type, a, b; uint16_t c, d; } cmd_t;

static QueueHandle_t s_q;
static volatile struct { uint8_t idx; bool playing; uint32_t pos; bool changed; } s_stat;

static void send(uint8_t type, uint8_t a, uint8_t b)
{
    cmd_t c = { type, a, b, 0U, 0U };
    if (s_q) (void)xQueueSend(s_q, &c, 0);
}

void p2180_audio_volume(uint8_t pct)                    { send(C_VOL, pct, 0); }
void p2180_audio_sfx(syn_sfx_t s)                       { send(C_SFX, (uint8_t)s, 0); }
void p2180_audio_alarm(bool on)                         { send(C_ALARM, on, 0); }
void p2180_audio_sos(bool on)                           { send(C_SOS, on, 0); }
void p2180_audio_music(syn_music_cmd_t cmd, uint8_t i)  { send(C_MUSIC, (uint8_t)cmd, i); }
void p2180_audio_tone(uint16_t hz, uint16_t ms, uint8_t vol)
{
    cmd_t c = { C_TONE, vol, 0U, hz, ms };
    if (s_q) (void)xQueueSend(s_q, &c, 0);
}

bool p2180_audio_music_status(uint8_t *index, bool *playing, uint32_t *pos_s)
{
    taskENTER_CRITICAL();
    bool c = s_stat.changed;
    s_stat.changed = false;
    if (index)   *index = s_stat.idx;
    if (playing) *playing = s_stat.playing;
    if (pos_s)   *pos_s = s_stat.pos;
    taskEXIT_CRITICAL();
    return c;
}

static void apply(const cmd_t *c)
{
    switch (c->type) {
    case C_VOL:   synth_volume(c->a); break;
    case C_SFX:   synth_sfx((syn_sfx_t)c->a); break;
    case C_ALARM: synth_alarm(c->a != 0U); break;
    case C_SOS:   synth_sos(c->a != 0U); break;
    case C_MUSIC: synth_music((syn_music_cmd_t)c->a, c->b); break;
    case C_TONE:  synth_tone(c->c, c->d, c->a); break;
    }
}

static void audio_task(void *arg)
{
    (void)arg;
    synth_init(AUD_RATE);
    bool ok = tlv_init();
    for (uint32_t i = 0; i < 4U && !ok; i++) { vTaskDelay(pdMS_TO_TICKS(20)); ok = tlv_init(); }
    if (!ok) printf("[audio] TLV320DAC3100 not answering at 0x%02X\r\n", TLV_ADDR);
    if (!tdm_start()) { vTaskDelete(NULL); return; }
    if (ok) ok = tlv_clocks_on();
    printf("[audio] speaker %s: %u Hz, DAC %d.%d dB, class-D +%u dB\r\n", ok ? "ready" : "DAC ERROR",
           AUD_RATE, P2180_DAC_HALF_DB / 2, (P2180_DAC_HALF_DB & 1) ? 5 : 0, 6U * (P2180_SPK_DRV_GAIN + 1U));

    uint32_t last_report = xTaskGetTickCount(), last_under = 0;
    cmd_t c;
    for (;;) {
        while (xQueueReceive(s_q, &c, 0) == pdTRUE) apply(&c);

        while ((uint32_t)(s_head - s_tail) < AUD_AHEAD) {
            int16_t blk[AUD_BLOCK];
            synth_render(blk, AUD_BLOCK);
            uint32_t h = s_head;
            for (uint32_t i = 0; i < AUD_BLOCK; i++) s_ring[(h + i) & (AUD_RING - 1U)] = blk[i];
            __DMB();
            s_head = h + AUD_BLOCK;
        }

        uint8_t idx; bool pl; uint32_t pos;
        bool ch = synth_music_status(&idx, &pl, &pos);
        taskENTER_CRITICAL();
        s_stat.idx = idx; s_stat.playing = pl; s_stat.pos = pos;
        if (ch) s_stat.changed = true;
        taskEXIT_CRITICAL();

        if (xTaskGetTickCount() - last_report > pdMS_TO_TICKS(5000)) {       /* health */
            last_report = xTaskGetTickCount();
            tlv_check();
            if (s_underruns != last_under) {
                printf("[audio] underruns %lu\r\n", (unsigned long)s_underruns);
                last_under = s_underruns;
            }
        }
        (void)ulTaskNotifyTake(pdTRUE, pdMS_TO_TICKS(20));
    }
}

void p2180_audio_init(void)
{
    s_q = xQueueCreate(16, sizeof(cmd_t));
    if (xTaskCreate(audio_task, "audio", AUD_TASK_STACK, NULL, AUD_TASK_PRIO, &s_task) != pdPASS)
        printf("[audio] task create failed\r\n");
}
