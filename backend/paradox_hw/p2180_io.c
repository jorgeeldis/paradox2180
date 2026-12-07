/**
 * Paradox 2180 - buttons, status LEDs and flashlight on the CM55.
 * See p2180_io_config.h for wiring and p2180_io.h for the threading model.
 */
#include <stdio.h>
#include <string.h>

#include "cybsp.h"
#include "cy_pdl.h"
#include "FreeRTOS.h"
#include "task.h"
#include "queue.h"

#include "p2180_io.h"
#include "p2180_io_config.h"

#define IO_TASK_STACK           (configMINIMAL_STACK_SIZE * 2)
#define IO_TASK_PRIORITY        (configMAX_PRIORITIES - 3)   /* above GFX, below USB host */
#define IO_TICK_MS              10U
#define LED_FRAME_TICKS         2U                           /* 50 fps */

#define DIV_GROUP(g)            ((en_clk_dst_t)((uint32_t)(g) << PERI_PCLK_GR_NUM_Pos))

/* ======================================================================== */
/* Shared state (single writer per field, word-sized)                        */
/* ======================================================================== */
static volatile uint8_t  s_flash_pct;
static volatile uint8_t  s_flash_mode = UI_FLASH_STEADY;
static volatile bool     s_sos;
static volatile bool     s_alarm;
static volatile uint8_t  s_led_state = UI_LED_OK;
static volatile uint32_t s_btn_pulse_t[4];    /* tick of last press, 0 = none */
static volatile bool     s_morse_on;          /* for the ring to mirror SOS */

static QueueHandle_t     s_btn_q;
static void buttons_scan(void);
static volatile uint32_t s_ticks;             /* IO task time base, ms */

/* ======================================================================== */
/* Clock helper                                                              */
/* ======================================================================== */
/* One 8-bit divider feeds both SCB11 (LED SPI) and TCPWM0 cnt 256
 * (flashlight). It is chosen for the SPI bit rate; the TCPWM prescaler then
 * brings the PWM counter clock down. */
#define SPI_BITRATE         2941176UL      /* 0.34 us per SPI bit */

static uint32_t s_clk_hz;                  /* divided clock, shared */
static uint32_t s_spi_ovs;

static void clk_init(void)
{
    const en_clk_dst_t grp = DIV_GROUP(P2180_CLK_GROUP);

    /* Source frequency of the group: run the divider at /1 and ask. */
    Cy_SysClk_PeriPclkDisableDivider(grp, P2180_CLK_DIV_TYPE, P2180_CLK_DIV_NUM);
    Cy_SysClk_PeriPclkSetDivider(grp, P2180_CLK_DIV_TYPE, P2180_CLK_DIV_NUM, 0U);
    Cy_SysClk_PeriPclkEnableDivider(grp, P2180_CLK_DIV_TYPE, P2180_CLK_DIV_NUM);
    Cy_SysClk_PeriPclkAssignDivider(P2180_LED_PCLK,   P2180_CLK_DIV_TYPE, P2180_CLK_DIV_NUM);
    Cy_SysClk_PeriPclkAssignDivider(P2180_FLASH_PCLK, P2180_CLK_DIV_TYPE, P2180_CLK_DIV_NUM);
    uint32_t f = Cy_SysClk_PeriPclkGetFrequency(P2180_LED_PCLK, P2180_CLK_DIV_TYPE, P2180_CLK_DIV_NUM);

    uint32_t best_div = 1U, best_ovs = 4U, best_err = 0xFFFFFFFFUL;
    for (uint32_t div = 1U; div <= 256U; div++) {
        for (uint32_t ovs = 4U; ovs <= 16U; ovs++) {
            uint32_t rate = f / (div * ovs);
            uint32_t err  = (rate > SPI_BITRATE) ? rate - SPI_BITRATE : SPI_BITRATE - rate;
            if (err < best_err) { best_err = err; best_div = div; best_ovs = ovs; }
        }
    }
    Cy_SysClk_PeriPclkDisableDivider(grp, P2180_CLK_DIV_TYPE, P2180_CLK_DIV_NUM);
    Cy_SysClk_PeriPclkSetDivider(grp, P2180_CLK_DIV_TYPE, P2180_CLK_DIV_NUM, best_div - 1U);
    Cy_SysClk_PeriPclkEnableDivider(grp, P2180_CLK_DIV_TYPE, P2180_CLK_DIV_NUM);

    s_clk_hz  = f / best_div;
    s_spi_ovs = best_ovs;
    printf("[io] clock group %lu: %lu Hz / %lu = %lu Hz, LED SPI %lu Hz\r\n",
           (unsigned long)P2180_CLK_GROUP, (unsigned long)f, (unsigned long)best_div,
           (unsigned long)s_clk_hz, (unsigned long)(s_clk_hz / best_ovs));
}

/* ======================================================================== */
/* Flashlight: TCPWM PWM                                                     */
/* ======================================================================== */
static uint32_t s_pwm_period;

static void flash_hw_init(void)
{
    /* Smallest power-of-two prescaler that keeps the period within 16 bits. */
    uint32_t psc = 0U;                                     /* 2^psc, 0..7 */
    while ((psc < 7U) && (((s_clk_hz >> psc) / P2180_FLASH_PWM_HZ) > 65000U)) psc++;
    s_pwm_period = (s_clk_hz >> psc) / P2180_FLASH_PWM_HZ;
    if (s_pwm_period < 100U) s_pwm_period = 100U;

    cy_stc_tcpwm_pwm_config_t cfg;
    memset(&cfg, 0, sizeof cfg);
    cfg.pwmMode           = CY_TCPWM_PWM_MODE_PWM;
    cfg.clockPrescaler    = psc;                       /* CY_TCPWM_PWM_PRESCALER_DIVBY_x */
    cfg.pwmAlignment      = CY_TCPWM_PWM_LEFT_ALIGN;
    cfg.runMode           = CY_TCPWM_PWM_CONTINUOUS;
    cfg.period0           = s_pwm_period - 1U;
    cfg.period1           = s_pwm_period - 1U;
    cfg.compare0          = 0U;                       /* start dark */
    cfg.compare1          = 0U;
    cfg.invertPWMOut      = P2180_FLASH_ACTIVE_HIGH ? CY_TCPWM_PWM_INVERT_DISABLE
                                                    : CY_TCPWM_PWM_INVERT_ENABLE;
    cfg.invertPWMOutN     = CY_TCPWM_PWM_INVERT_ENABLE;
    cfg.killMode          = CY_TCPWM_PWM_ASYNC_KILL;
    cfg.swapInputMode     = 3U; cfg.swapInput   = CY_TCPWM_INPUT_0;   /* 3 = input disabled */
    cfg.reloadInputMode   = 3U; cfg.reloadInput = CY_TCPWM_INPUT_0;
    cfg.startInputMode    = 3U; cfg.startInput  = CY_TCPWM_INPUT_0;
    cfg.killInputMode     = 3U; cfg.killInput   = CY_TCPWM_INPUT_0;
    cfg.countInputMode    = 3U; cfg.countInput  = CY_TCPWM_INPUT_1;
    cfg.kill1InputMode    = 3U; cfg.kill1Input  = CY_TCPWM_INPUT_0;
    cfg.compare0MatchUp   = true;
    cfg.compare1MatchUp   = true;
    cfg.compare2          = CY_TCPWM_GRP_CNT_CC0_DEFAULT;
    cfg.compare3          = CY_TCPWM_GRP_CNT_CC0_BUFF_DEFAULT;
    cfg.pwmOnDisable      = P2180_FLASH_ACTIVE_HIGH ? CY_TCPWM_PWM_OUTPUT_LOW
                                                    : CY_TCPWM_PWM_OUTPUT_HIGH;
    cfg.trigger0Event     = CY_TCPWM_CNT_TRIGGER_ON_DISABLED;
    cfg.trigger1Event     = CY_TCPWM_CNT_TRIGGER_ON_DISABLED;
    cfg.line_out_sel           = CY_TCPWM_OUTPUT_PWM_SIGNAL;
    cfg.linecompl_out_sel      = CY_TCPWM_OUTPUT_INVERTED_PWM_SIGNAL;
    cfg.line_out_sel_buff      = CY_TCPWM_OUTPUT_PWM_SIGNAL;
    cfg.linecompl_out_sel_buff = CY_TCPWM_OUTPUT_INVERTED_PWM_SIGNAL;
#if defined (CY_IP_MXS40TCPWM)
    cfg.hrpwm_input_freq  = CY_TCPWM_HRPWM_FREQ_80MHZ_OR_100MHZ;
    cfg.kill_line_polarity = CY_TCPWM_LINEOUT_AND_LINECMPOUT_IS_LOW;
    cfg.gf_depth          = CY_GLITCH_FILTER_DEPTH_SUPPORT_VALUE_0;
    cfg.dithering_mode    = CY_TCPWM_DITHERING_DISABLE;
    cfg.period_dithering_value = 128U;
    cfg.duty_dithering_value   = 128U;
    cfg.limiter           = CY_TCPWM_DITHERING_LIMITER_7;
#endif

    if (CY_TCPWM_SUCCESS != Cy_TCPWM_PWM_Init(P2180_FLASH_TCPWM, P2180_FLASH_CNT, &cfg)) {
        printf("[io] flashlight PWM init failed\r\n");
        return;
    }
    Cy_TCPWM_PWM_Enable(P2180_FLASH_TCPWM, P2180_FLASH_CNT);
    Cy_TCPWM_TriggerStart_Single(P2180_FLASH_TCPWM, P2180_FLASH_CNT);

    Cy_GPIO_Pin_FastInit(P2180_FLASH_PORT, P2180_FLASH_PIN, CY_GPIO_DM_STRONG_IN_OFF,
                         P2180_FLASH_ACTIVE_HIGH ? 0U : 1U, P2180_FLASH_HSIOM);
    printf("[io] flashlight PWM %lu Hz, period %lu counts\r\n",
           (unsigned long)P2180_FLASH_PWM_HZ, (unsigned long)s_pwm_period);
}

/* pct 0..100 -> duty with a gentle curve so low levels are usable */
static void flash_out(uint8_t pct)
{
    if (pct > 100U) pct = 100U;
    uint32_t duty = (pct == 0U) ? 0U : ((uint32_t)pct * pct + 99U) / 100U;   /* 1..100 */
    Cy_TCPWM_PWM_SetCompare0BufVal(P2180_FLASH_TCPWM, P2180_FLASH_CNT,
                                   (s_pwm_period * duty) / 100U);
    Cy_TCPWM_PWM_SetCompare0Val(P2180_FLASH_TCPWM, P2180_FLASH_CNT,
                                (s_pwm_period * duty) / 100U);
}

/* S O S: on/off durations in Morse units, starting with "on" */
static const uint8_t MORSE_SOS[] = { 1,1,1,1,1,3,  3,1,3,1,3,3,  1,1,1,1,1,7 };

static void flash_tick(void)
{
    static uint8_t  m_idx;
    static uint32_t m_until;
    static uint8_t  last_out = 0xFFU;

    bool    morse = s_sos || (s_flash_pct && s_flash_mode == UI_FLASH_SOS);
    uint8_t level = s_sos ? 100U : s_flash_pct;
    uint8_t out   = 0U;
    uint32_t now  = s_ticks;

    if (morse) {
        if ((int32_t)(now - m_until) >= 0) {
            m_idx   = (uint8_t)((m_idx + 1U) % sizeof MORSE_SOS);
            m_until = now + MORSE_SOS[m_idx] * P2180_SOS_UNIT_MS;
        }
        s_morse_on = ((m_idx & 1U) == 0U);
        out = s_morse_on ? level : 0U;
    } else {
        m_idx = (uint8_t)(sizeof MORSE_SOS - 1U);    /* next start = first "on" */
        m_until = now;
        s_morse_on = false;
        if (level) out = (s_flash_mode == UI_FLASH_STROBE) ? (((now / 50U) & 1U) ? 0U : level) : level;
    }
    if (out != last_out) { flash_out(out); last_out = out; }
}

/* ======================================================================== */
/* LEDs: SCB SPI encodes the one-wire signal                                 */
/* ======================================================================== */
/* One LED bit = 5 SPI bits at ~2.94 MHz (0.34 us each):
 *   0 -> 10000  (0.34 us high, 1.36 us low)
 *   1 -> 11110  (1.36 us high, 0.34 us low)      = PL9823 nominal timing   */
#define SYM_BITS            5U
#define LED_BYTES           ((P2180_LED_COUNT * 24U * SYM_BITS + 7U) / 8U)
#define RESET_BYTES         128U          /* ~350 us low: latch for both types */
static uint8_t s_spi_buf[1U + LED_BYTES + RESET_BYTES];
static bool    s_led_ok;

static void led_hw_init(void)
{
    /* SCB11 is not used by the BSP, so its bus clock is still off: any
     * register access would stall the CPU. Turn it on first. */
    Cy_SysClk_PeriGroupSlaveInit(CY_MMIO_SCB11_PERI_NR, CY_MMIO_SCB11_GROUP_NR,
                                 CY_MMIO_SCB11_SLAVE_NR, CY_MMIO_SCB11_CLK_HF_NR);

    cy_stc_scb_spi_config_t cfg;
    memset(&cfg, 0, sizeof cfg);
    cfg.spiMode              = CY_SCB_SPI_MASTER;
    cfg.subMode              = CY_SCB_SPI_MOTOROLA;
    cfg.sclkMode             = CY_SCB_SPI_CPHA0_CPOL0;
    cfg.parity               = CY_SCB_SPI_PARITY_NONE;
    cfg.oversample           = s_spi_ovs;
    cfg.rxDataWidth          = 8UL;
    cfg.txDataWidth          = 8UL;
    cfg.enableMsbFirst       = true;
    cfg.enableMisoLateSample = true;
    cfg.ssPolarity           = CY_SCB_SPI_ACTIVE_LOW;
    cfg.rxFifoTriggerLevel   = 0UL;
    cfg.txFifoTriggerLevel   = 0UL;

    if (CY_SCB_SPI_SUCCESS != Cy_SCB_SPI_Init(P2180_LED_SCB, &cfg, NULL)) {
        printf("[io] LED SPI init failed\r\n");
        return;
    }
    /* Idle low between frames (the PDL already clears this; be explicit). */
    SCB_SPI_TX_CTRL(P2180_LED_SCB) &= ~SCB_SPI_TX_CTRL_MOSI_IDLE_HIGH_Msk;
    Cy_SCB_SPI_Enable(P2180_LED_SCB);

    Cy_GPIO_Pin_FastInit(P2180_LED_PORT, P2180_LED_PIN, CY_GPIO_DM_STRONG_IN_OFF,
                         0U, P2180_LED_HSIOM);
    s_led_ok = true;
    printf("[io] LED chain: %u LEDs\r\n", (unsigned)P2180_LED_COUNT);
}

typedef struct { uint8_t r, g, b; } rgb_t;
static rgb_t s_px[P2180_LED_COUNT];

static void led_send(void)
{
    if (!s_led_ok) return;

    memset(s_spi_buf, 0, sizeof s_spi_buf);
    uint32_t bitpos = 8U;                         /* first byte stays low */
    for (uint32_t i = 0U; i < P2180_LED_COUNT; i++) {
        uint8_t c[3];
        bool rgb_order = (i < P2180_BTN_LED_COUNT);   /* PL9823: R G B, WS2812: G R B */
        c[0] = rgb_order ? s_px[i].r : s_px[i].g;
        c[1] = rgb_order ? s_px[i].g : s_px[i].r;
        c[2] = s_px[i].b;
        for (uint32_t k = 0U; k < 3U; k++) {
            for (int32_t b = 7; b >= 0; b--) {
                uint32_t ones = ((c[k] >> b) & 1U) ? 4U : 1U;
                for (uint32_t s = 0U; s < ones; s++, bitpos++)
                    s_spi_buf[bitpos >> 3] |= (uint8_t)(0x80U >> (bitpos & 7U));
                bitpos += SYM_BITS - ones;
            }
        }
    }

    /* Only send when something changed. The task is not locked against the
     * USB host tasks (the camera needs them more); a rare preemption longer
     * than ~50 us mid-frame just shows one glitched frame. */
    static uint8_t last[sizeof s_spi_buf];
    static bool    sent;
    if (sent && memcmp(last, s_spi_buf, sizeof s_spi_buf) == 0) return;
    memcpy(last, s_spi_buf, sizeof s_spi_buf);
    sent = true;
    Cy_SCB_SPI_WriteArrayBlocking(P2180_LED_SCB, s_spi_buf, sizeof s_spi_buf);
    while (!Cy_SCB_SPI_IsTxComplete(P2180_LED_SCB)) { }
}

/* ---- animation helpers -------------------------------------------------- */
static uint8_t gamma8(uint32_t v) { return (uint8_t)((v * v + 254U) / 255U); }

static rgb_t scale(rgb_t c, uint32_t lvl)          /* lvl 0..255 */
{
    rgb_t o;
    o.r = (uint8_t)((gamma8((c.r * lvl) / 255U) * P2180_LED_MAX_BRIGHT) / 255U);
    o.g = (uint8_t)((gamma8((c.g * lvl) / 255U) * P2180_LED_MAX_BRIGHT) / 255U);
    o.b = (uint8_t)((gamma8((c.b * lvl) / 255U) * P2180_LED_MAX_BRIGHT) / 255U);
    return o;
}

static uint32_t tri(uint32_t t, uint32_t period, uint32_t lo, uint32_t hi)
{
    uint32_t p = t % period, half = period / 2U;
    uint32_t v = (p < half) ? (p * 255U) / half : ((period - p) * 255U) / half;
    return lo + ((hi - lo) * v) / 255U;
}

static uint32_t ring_index(uint32_t k)                /* k: 0 = top, clockwise */
{
    uint32_t n = P2180_RING_LED_COUNT;
    uint32_t pos = P2180_RING_CLOCKWISE ? (P2180_RING_TOP + k) % n
                                        : (P2180_RING_TOP + n - (k % n)) % n;
    return P2180_BTN_LED_COUNT + pos;
}

static void ring_fill(rgb_t c)
{
    for (uint32_t k = 0U; k < P2180_RING_LED_COUNT; k++) s_px[ring_index(k)] = c;
}

static const rgb_t C_OFF   = {   0,   0,   0 };
static const rgb_t C_GREEN = {  40, 255,  90 };
static const rgb_t C_CYAN  = {  40, 160, 255 };
static const rgb_t C_AMBER = { 255, 120,   0 };
static const rgb_t C_RED   = { 255,   0,   0 };
static const rgb_t C_BLUE  = {   0,  60, 255 };
static const rgb_t C_WHITE = { 255, 255, 255 };
static const rgb_t C_BTN[4] = { { 255, 0, 0 }, { 0, 255, 0 }, { 0, 0, 255 }, { 255, 255, 255 } };
static const uint8_t BTN_LED[4] = P2180_BTN_LED_MAP;

static void led_frame(void)
{
    uint32_t t = s_ticks;
    uint8_t  st = s_alarm ? (uint8_t)UI_LED_ALARM : s_led_state;
    if (s_sos) st = UI_LED_SOS;

    /* ---- ring ---- */
    switch (st) {
    case UI_LED_LISTEN: {                         /* spinning comet */
        ring_fill(C_OFF);
        uint32_t head = (t / 66U) % P2180_RING_LED_COUNT;
        for (uint32_t i = 0U; i < 4U; i++)
            s_px[ring_index((head + P2180_RING_LED_COUNT - i) % P2180_RING_LED_COUNT)] =
                scale(C_CYAN, 255U >> i);
        break;
    }
    case UI_LED_HAZARD:  ring_fill(((t / 200U) & 1U) ? C_OFF : scale(C_AMBER, 255U)); break;
    case UI_LED_WARN:    ring_fill(scale(C_AMBER, tri(t, 1500U, 30U, 255U)));          break;
    case UI_LED_DANGER:  ring_fill(scale(C_RED,   tri(t,  700U, 40U, 255U)));          break;
    case UI_LED_ARMED: {                          /* slow blue double pulse */
        uint32_t p = t % 2400U;
        uint32_t l = (p < 120U || (p >= 300U && p < 420U)) ? 200U : 12U;
        ring_fill(scale(C_BLUE, l));
        break;
    }
    case UI_LED_ALARM: {                          /* red / white halves, 8 Hz */
        bool ph = ((t / 62U) & 1U) != 0U;
        for (uint32_t k = 0U; k < P2180_RING_LED_COUNT; k++)
            s_px[ring_index(k)] = scale(((k < P2180_RING_LED_COUNT / 2U) ^ ph) ? C_RED : C_WHITE, 255U);
        break;
    }
    case UI_LED_SOS:     ring_fill(s_morse_on ? scale(C_RED, 255U) : scale(C_RED, 10U)); break;
    case UI_LED_OK:
    default:             ring_fill(scale(C_GREEN, tri(t, 4000U, 15U, 70U)));           break;
    }

    /* ---- button lights ---- */
    for (uint32_t b = 0U; b < 4U; b++) {
        rgb_t c;
        if (st == UI_LED_ALARM || st == UI_LED_SOS) {
            c = ((t / 125U) & 1U) ? scale(C_RED, 255U) : C_OFF;
        } else {
            uint32_t lvl = (st == UI_LED_ARMED) ? 20U : 60U;
            uint32_t tp  = s_btn_pulse_t[b];
            if (tp && (t - tp) < 400U) {              /* press flash, fades out */
                uint32_t f = 255U - ((t - tp) * (255U - lvl)) / 400U;
                if (f > lvl) lvl = f;
            }
            c = scale(C_BTN[b], lvl);
        }
        s_px[BTN_LED[b]] = c;
    }
    led_send();
}

/* ======================================================================== */
/* IO task                                                                   */
/* ======================================================================== */
static void io_task(void *arg)
{
    (void)arg;
    TickType_t last = xTaskGetTickCount();
    uint32_t n = 0U;
    for (;;) {
        vTaskDelayUntil(&last, pdMS_TO_TICKS(IO_TICK_MS));
        s_ticks += IO_TICK_MS;
        buttons_scan();
        flash_tick();
        if ((++n % LED_FRAME_TICKS) == 0U) led_frame();
    }
}

/* ======================================================================== */
/* Buttons: GPIO with pull-up, scanned by the IO task                        */
/* ======================================================================== */
static GPIO_PRT_Type * const BTN_PORT[4] = P2180_BTN_PORTS;
static const uint8_t         BTN_PIN[4]  = P2180_BTN_PINS;

static void buttons_init(void)
{
    for (uint32_t b = 0U; b < 4U; b++)
        Cy_GPIO_Pin_FastInit(BTN_PORT[b], BTN_PIN[b], CY_GPIO_DM_PULLUP, 1U, HSIOM_SEL_GPIO);
}

/* Called every IO tick (10 ms). Two equal reads in a row = 20 ms debounce. */
static void buttons_scan(void)
{
    static uint8_t prev, cand;
    uint8_t pressed = 0U;
    for (uint32_t b = 0U; b < 4U; b++)
        if (0U == Cy_GPIO_Read(BTN_PORT[b], BTN_PIN[b])) pressed |= (uint8_t)(1U << b);

    if (pressed != cand) { cand = pressed; return; }
    uint8_t edges = (uint8_t)(pressed & ~prev);
    prev = pressed;

    for (uint32_t b = 0U; b < 4U; b++) {
        if (edges & (1U << b)) {
            ui_btn_t ev = (ui_btn_t)b;
            s_btn_pulse_t[b] = s_ticks ? s_ticks : 1U;
            (void)xQueueSend(s_btn_q, &ev, 0);
        }
    }
}

/* ======================================================================== */
/* Public API                                                                */
/* ======================================================================== */
void p2180_io_init(void)
{
    static bool done;
    if (done) return;
    done = true;

    s_btn_q = xQueueCreate(8, sizeof(ui_btn_t));
    clk_init();
    flash_hw_init();
    led_hw_init();
    buttons_init();
    if (pdPASS != xTaskCreate(io_task, "P2180 IO", IO_TASK_STACK, NULL, IO_TASK_PRIORITY, NULL))
        printf("[io] could not start IO task\r\n");
}

bool p2180_io_button_get(ui_btn_t *out)
{
    return (s_btn_q != NULL) && (xQueueReceive(s_btn_q, out, 0) == pdPASS);
}

void p2180_io_flash_level(uint8_t pct)       { s_flash_pct  = (pct > 100U) ? 100U : pct; }
void p2180_io_flash_mode(ui_flash_mode_t m)  { s_flash_mode = (uint8_t)m; }
void p2180_io_sos(bool active)               { s_sos   = active; }
void p2180_io_leds(ui_led_state_t state)     { s_led_state = (uint8_t)state; }
void p2180_io_alarm(bool on)                 { s_alarm = on; }
