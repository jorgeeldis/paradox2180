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
static volatile uint32_t s_ring_rgb  = P2180_RING_COLOR;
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
#define SPI_BITRATE         2500000UL      /* 0.40 us per SPI bit */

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
static bool     s_pwm_ok;                  /* the PWM reaches the pin */
static bool     s_flash_pin_ok;
static bool     s_pwm_inv;                 /* complement output: comes out upside down */

static void flash_compare(uint32_t duty)   /* 0..100 % */
{
    uint32_t c = (s_pwm_period * (s_pwm_inv ? 100U - duty : duty)) / 100U;
    Cy_TCPWM_PWM_SetCompare0BufVal(P2180_FLASH_TCPWM, P2180_FLASH_CNT, c);
    Cy_TCPWM_PWM_SetCompare0Val(P2180_FLASH_TCPWM, P2180_FLASH_CNT, c);
}

static void flash_pin(en_hsiom_sel_t sel, uint32_t level)
{
    Cy_GPIO_Pin_FastInit(P2180_FLASH_PORT, P2180_FLASH_PIN, CY_GPIO_DM_STRONG, level, sel);
}

/* Look at the pin itself for ~5 ms: how much of the time is it high, in %? */
static uint32_t flash_measure(void)
{
    uint32_t high = 0U;
    for (uint32_t i = 0U; i < 200U; i++) {
        high += Cy_GPIO_Read(P2180_FLASH_PORT, P2180_FLASH_PIN);
        Cy_SysLib_DelayUs(25U);
    }
    return high / 2U;
}

static void flash_hw_init(void)
{
#if P2180_FLASH_IS_RING
    printf("[io] flashlight: LED ring in white\r\n");
    return;
#endif
    /* 1. Can the pin itself go high and low? */
    flash_pin(HSIOM_SEL_GPIO, 1U);
    Cy_SysLib_DelayUs(50U);
    uint32_t hi = Cy_GPIO_Read(P2180_FLASH_PORT, P2180_FLASH_PIN);
    Cy_GPIO_Write(P2180_FLASH_PORT, P2180_FLASH_PIN, 0U);
    Cy_SysLib_DelayUs(50U);
    uint32_t lo = Cy_GPIO_Read(P2180_FLASH_PORT, P2180_FLASH_PIN);
    s_flash_pin_ok = (hi == 1U) && (lo == 0U);
    printf("[io] flashlight pin " P2180_FLASH_PIN_NAME ": %s (high reads %lu, low reads %lu)\r\n",
           s_flash_pin_ok ? "ok" : "DAMAGED", (unsigned long)hi, (unsigned long)lo);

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

    /* 2. Does the PWM reach it? A quarter for a few ms: a short blink.
     * Three quarters on the pin means that the output is inverted. */
    flash_compare(25U);
    flash_pin(P2180_FLASH_HSIOM, 0U);
    Cy_SysLib_DelayUs(2000U);
    uint32_t pct = flash_measure();
    s_pwm_inv = (pct >= 65U) && (pct <= 85U);
    s_pwm_ok  = s_pwm_inv || ((pct >= 15U) && (pct <= 35U));
    flash_pin(HSIOM_SEL_GPIO, P2180_FLASH_ACTIVE_HIGH ? 0U : 1U);
    printf("[io] flashlight PWM %lu Hz: %s (asked 25%%, pin shows %lu%%%s)\r\n", (unsigned long)P2180_FLASH_PWM_HZ,
           s_pwm_ok ? "ok" : "NOT WORKING, on/off only", (unsigned long)pct,
           s_pwm_inv ? ", inverted" : "");
}

/* pct 0..100 -> duty with a gentle curve so low levels are usable */
static volatile uint8_t s_light;           /* flashlight level right now, 0..100 */

static void flash_out(uint8_t pct)
{
#if P2180_FLASH_IS_RING
    s_light = (pct > 100U) ? 100U : pct;               /* led_frame() draws it */
    return;
#endif
    if (pct > 100U) pct = 100U;
    uint32_t duty = (pct == 0U) ? 0U : ((uint32_t)pct * pct + 99U) / 100U;   /* 1..100 */
    /* Fully off, fully on, or no working PWM: hold the pin steady. */
    if (duty == 0U || duty >= 100U || !s_pwm_ok) {
        bool on = (duty != 0U);
        flash_pin(HSIOM_SEL_GPIO, (on == (P2180_FLASH_ACTIVE_HIGH != 0)) ? 1U : 0U);
        return;
    }
    flash_compare(duty);
    flash_pin(P2180_FLASH_HSIOM, 0U);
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
    static uint32_t t_check;
    if (out != last_out) { flash_out(out); last_out = out; t_check = now + 300U; }
    if (t_check != 0U && (int32_t)(now - t_check) >= 0) {      /* once, after the last change */
        t_check = 0U;
#if P2180_FLASH_IS_RING
        printf("[io] flashlight (LED ring) set to %u%%\r\n", out);
#else
        printf("[io] flashlight set to %u%%, pin " P2180_FLASH_PIN_NAME " (%s) is high %lu%% of the time\r\n", out,
               s_flash_pin_ok ? "ok" : "DAMAGED", (unsigned long)flash_measure());
#endif
    }
}

/* ======================================================================== */
/* LEDs: one-wire signal made in software                                    */
/* ======================================================================== */
/* P16_6 has no SPI data output, so the CPU times each bit with its cycle
 * counter: 0 = 0.35 us high, 1 = 0.75 us high, 1.25 us per bit. Interrupts are
 * off only during the high part (< 1 us), so audio and the camera don't notice. The
 * low part may stretch; only a gap long enough to latch the ring ruins a frame,
 * and then the frame is sent again. */
typedef struct { uint8_t r, g, b; } rgb_t;
static rgb_t    s_px[P2180_LED_COUNT];
static uint32_t s_t0h, s_t1h, s_tbit, s_tgap;      /* in CPU cycles */
static bool     s_led_ok;
static bool     s_pin_ok;

/* Can the pin still go high and low? Leaves it as an input. */
static bool pin_check(GPIO_PRT_Type *prt, uint32_t pin, const char *name)
{
    Cy_GPIO_Pin_FastInit(prt, pin, CY_GPIO_DM_STRONG, 1U, HSIOM_SEL_GPIO);
    Cy_SysLib_DelayUs(50U);
    uint32_t hi = Cy_GPIO_Read(prt, pin);
    Cy_GPIO_Write(prt, pin, 0U);
    Cy_SysLib_DelayUs(50U);
    uint32_t lo = Cy_GPIO_Read(prt, pin);
    Cy_GPIO_Pin_FastInit(prt, pin, CY_GPIO_DM_HIGHZ, 0U, HSIOM_SEL_GPIO);
    bool ok = (hi == 1U) && (lo == 0U);
    printf("[io] %s: %s (high reads %lu, low reads %lu)\r\n", name, ok ? "ok" : "DAMAGED",
           (unsigned long)hi, (unsigned long)lo);
    return ok;
}

static void led_hw_init(void)
{
    s_pin_ok = pin_check(P2180_LED_PORT, P2180_LED_PIN, "LED data pin " P2180_LED_PIN_NAME);
    Cy_GPIO_Pin_FastInit(P2180_LED_PORT, P2180_LED_PIN, CY_GPIO_DM_STRONG_IN_OFF, 0U, HSIOM_SEL_GPIO);

    DCB->DEMCR |= DCB_DEMCR_TRCENA_Msk;            /* start the cycle counter */
    DWT->CTRL  |= DWT_CTRL_CYCCNTENA_Msk;
    uint32_t c0 = DWT->CYCCNT;
    Cy_SysLib_DelayUs(100U);
    uint32_t per100us = DWT->CYCCNT - c0;
    uint32_t mhz = SystemCoreClock / 1000000UL;
    if (per100us < 50U * mhz) {
        printf("[io] cycle counter not running, LED ring off\r\n");
        return;
    }
    s_t0h  = (mhz * 35U)  / 100U;
    s_t1h  = (mhz * 75U)  / 100U;
    s_tbit = (mhz * 125U) / 100U;
    s_tgap = mhz * 40U;
    s_led_ok = true;
    printf("[io] LED ring: %u LEDs, CPU %lu MHz\r\n", (unsigned)P2180_LED_COUNT, (unsigned long)mhz);
}

/* mask 0 = dry run: loads the loop into the cache so the first bit is on time. */
__attribute__((noinline)) static bool led_shift(const uint8_t *d, uint32_t len, uint32_t mask)
{
    GPIO_PRT_Type *prt = P2180_LED_PORT;
    bool     clean = true;
    uint32_t start = DWT->CYCCNT - s_tbit;
    for (uint32_t i = 0U; i < len; i++) {
        for (uint32_t b = 0x80U; b != 0U; b >>= 1) {
            uint32_t high = (d[i] & b) ? s_t1h : s_t0h;
            while (DWT->CYCCNT - start < s_tbit) { }
            uint32_t pm = __get_PRIMASK();
            __disable_irq();
            uint32_t now = DWT->CYCCNT;
            if (now - start > s_tgap) clean = false;
            start = now;
            GPIO_PRT_OUT_SET(prt) = mask;
            while (DWT->CYCCNT - start < high) { }
            GPIO_PRT_OUT_CLR(prt) = mask;
            __set_PRIMASK(pm);
        }
    }
    return clean;
}

static void led_send(void)
{
    if (!s_led_ok) return;

    uint8_t buf[P2180_LED_COUNT * 3U];
    for (uint32_t i = 0U; i < P2180_LED_COUNT; i++) {              /* WS2812: G R B */
        buf[3U * i] = s_px[i].g; buf[3U * i + 1U] = s_px[i].r; buf[3U * i + 2U] = s_px[i].b;
    }

    /* Send when something changed, and at least 5 times a second: the ring runs
     * from the battery boost, so it can power up long after the board, and it
     * only knows its color once it has been told. */
    static uint8_t  last[sizeof buf];
    static bool     sent;
    static uint32_t t_sent;
    if (sent && memcmp(last, buf, sizeof buf) == 0 && s_ticks - t_sent < 200U) return;
    t_sent = s_ticks;
    memcpy(last, buf, sizeof buf);
    sent = true;

    (void)led_shift(buf, 2U, 0U);
    for (uint32_t tries = 0U; tries < 3U; tries++) {
        if (led_shift(buf, sizeof buf, 1UL << P2180_LED_PIN)) break;
        Cy_SysLib_DelayUs(300U);                                   /* latch, then again */
    }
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
    return pos;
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

static void led_frame(void)
{
    uint32_t t = s_ticks;
    uint8_t  st = s_alarm ? (uint8_t)UI_LED_ALARM : s_led_state;
    if (s_sos) st = UI_LED_SOS;

    /* Start-up check: red, green, blue, half a second each. */
    if (t < 1500U && !s_sos && !s_alarm) {
        ring_fill(scale(t < 500U ? C_RED : t < 1000U ? C_GREEN : C_BLUE, 255U));
        led_send();
        return;
    }

#if P2180_FLASH_IS_RING
    /* Flashlight: all white. Only SOS, the alarm and a climate danger come first. */
    if (s_flash_pct && st != UI_LED_SOS && st != UI_LED_ALARM && st != UI_LED_DANGER) {
        uint8_t v = (uint8_t)((s_light * P2180_RING_WHITE_MAX) / 100U);
        rgb_t   w = { v, v, v };
        ring_fill(w);
        led_send();
        return;
    }
#endif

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
    default: {                                    /* always on, color from Settings */
        uint32_t c = s_ring_rgb;
        rgb_t idle = { (uint8_t)(c >> 16), (uint8_t)(c >> 8), (uint8_t)c };
        ring_fill(scale(idle, 255U));
        break;
    }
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
        if ((s_ticks % 30000U) == 10000U)      /* the boot lines are easy to miss */
            printf("[io] LED data pin %s: %s, ring %s, state %u, first LED %u,%u,%u\r\n",
                   P2180_LED_PIN_NAME, s_pin_ok ? "ok" : "DAMAGED", s_led_ok ? "running" : "NOT STARTED",
                   (unsigned)s_led_state, s_px[0].r, s_px[0].g, s_px[0].b);
    }
}

/* ======================================================================== */
/* Buttons: GPIO with pull-up, scanned by the IO task                        */
/* ======================================================================== */
static GPIO_PRT_Type * const BTN_PORT[4] = P2180_BTN_PORTS;
static const uint8_t         BTN_PIN[4]  = P2180_BTN_PINS;

static void buttons_init(void)
{
    if (!P2180_USE_BUTTONS) return;
    for (uint32_t b = 0U; b < 4U; b++)
        Cy_GPIO_Pin_FastInit(BTN_PORT[b], BTN_PIN[b], CY_GPIO_DM_PULLUP, 1U, HSIOM_SEL_GPIO);
}

/* Called every IO tick (10 ms). Two equal reads in a row = 20 ms debounce. */
static void buttons_scan(void)
{
    if (!P2180_USE_BUTTONS) return;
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
void p2180_io_ring_color(uint32_t rgb)       { s_ring_rgb = rgb; }
void p2180_io_alarm(bool on)                 { s_alarm = on; }
