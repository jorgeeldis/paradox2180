/* Paradox 2180 - breadcrumb navigation sensors. See p2180_nav.h. */
#include <stdio.h>
#include <string.h>
#include "cy_pdl.h"
#include "FreeRTOS.h"
#include "task.h"
#include "queue.h"
#include "p2180_env.h"
#include "p2180_nav.h"
#include "p2180_nav_cal.h"

/* ---- BMM350 ------------------------------------------------------------------ */
#define BMM_REG_CHIP_ID     0x00U       /* reads 0x33 */
#define BMM_REG_AGGR        0x04U       /* data rate and averaging */
#define BMM_REG_AXIS_EN     0x05U
#define BMM_REG_PMU_CMD     0x06U
#define BMM_REG_DATA        0x31U       /* X, Y, Z: 24 bit each, little-endian */
#define BMM_REG_OTP_CMD     0x50U
#define BMM_REG_CMD         0x7EU

#define BMM_LSB_XY_UT       0.0070700f  /* typical sensitivity, uT per count */
#define BMM_LSB_Z_UT        0.0071750f

#define MAG_EVERY           5U          /* IMU samples per compass sample: 20 Hz */

static uint8_t s_addr;

/* The chip sends two dummy bytes before the data on every read. */
static bool bmm_read(uint8_t reg, uint8_t *d, uint32_t n)
{
    uint8_t b[2U + 9U];
    if (n > 9U || !p2180_sbus_read_reg(s_addr, reg, b, n + 2U)) return false;
    memcpy(d, &b[2], n);
    return true;
}

static bool bmm_write(uint8_t reg, uint8_t v, uint32_t wait_ms)
{
    const uint8_t b[2] = { reg, v };
    bool ok = p2180_sbus_write(s_addr, b, 2U);
    vTaskDelay(pdMS_TO_TICKS(wait_ms));
    return ok;
}

static bool bmm_init(void)
{
    static const uint8_t ADDR[2] = { 0x15U, 0x14U };          /* the kit straps ADSEL high */
    for (uint32_t i = 0U; i < 2U; i++) {
        uint8_t id = 0U;
        s_addr = ADDR[i];
        (void)bmm_write(BMM_REG_CMD, 0xB6U, 30U);             /* soft reset */
        if (!bmm_read(BMM_REG_CHIP_ID, &id, 1U) || id != 0x33U) continue;
        bool ok = bmm_write(BMM_REG_OTP_CMD, 0x80U, 2U)       /* OTP off, not needed       */
               && bmm_write(BMM_REG_PMU_CMD, 0x07U, 20U)      /* magnetic reset, both ways */
               && bmm_write(BMM_REG_PMU_CMD, 0x05U, 25U)
               && bmm_write(BMM_REG_AGGR, 0x25U, 1U)          /* 50 Hz, average of 4       */
               && bmm_write(BMM_REG_PMU_CMD, 0x02U, 2U)       /* apply rate                */
               && bmm_write(BMM_REG_AXIS_EN, 0x07U, 1U)
               && bmm_write(BMM_REG_PMU_CMD, 0x01U, 45U);     /* normal mode               */
        printf("[nav] BMM350 at 0x%02X: %s\r\n", s_addr, ok ? "ok" : "set-up failed");
        return ok;
    }
    printf("[nav] BMM350 not found: heading from the gyro only\r\n");
    return false;
}

static float s24(const uint8_t *p)
{
    int32_t v = (int32_t)((uint32_t)p[0] | ((uint32_t)p[1] << 8) | ((uint32_t)p[2] << 16));
    return (float)((v ^ 0x800000) - 0x800000);
}

static bool bmm_sample(float m[3])
{
    uint8_t d[9];
    if (!bmm_read(BMM_REG_DATA, d, 9U)) return false;
    m[0] = s24(&d[0]) * BMM_LSB_XY_UT;
    m[1] = s24(&d[3]) * BMM_LSB_XY_UT;
    m[2] = s24(&d[6]) * BMM_LSB_Z_UT;
    return true;
}

/* ---- glue ----------------------------------------------------------------------- */
CY_SECTION(".cy_socmem_data") static nav_t s_nav;             /* ~10 KB, mostly calibration samples */
static QueueHandle_t s_evq;
static bool          s_mag_ok;
static volatile bool s_req_cal, s_req_north, s_req_begin;
static p2180_nav_state_t s_state;

static void post(int steps, int floors)
{
    p2180_nav_evt_t e = { (int8_t)steps, (int8_t)floors, nav_heading(&s_nav) };
    if (s_evq) (void)xQueueSend(s_evq, &e, 0);
}

/* newlib-nano friendly fixed-point print */
static void cal_print(void)
{
    const nav_cal_t *c = &s_nav.cal;
    printf("[nav] compass calibrated. Paste into p2180_nav_cal.h:\r\n");
    printf("#define P2180_NAV_CAL_OFFS      { %.2ff, %.2ff, %.2ff }\r\n", (double)c->offs[0], (double)c->offs[1], (double)c->offs[2]);
    printf("#define P2180_NAV_CAL_RADIUS    %.2ff\r\n", (double)c->radius);
    printf("#define P2180_NAV_CAL_MAP       { %d, %d, %d }\r\n", c->map[0], c->map[1], c->map[2]);
    printf("#define P2180_NAV_CAL_NORTH     %.1ff\r\n", (double)c->north_deg);
}

void p2180_nav_start(void)
{
    static const nav_cal_t saved = {
        P2180_NAV_CAL_OFFS, P2180_NAV_CAL_RADIUS, P2180_NAV_CAL_MAP, P2180_NAV_CAL_NORTH
    };
    s_evq = xQueueCreate(16, sizeof(p2180_nav_evt_t));
    nav_init(&s_nav, &saved);
    s_mag_ok = bmm_init();
    printf("[nav] %s\r\n", s_nav.cal_valid ? "using the saved compass calibration" : "compass not calibrated yet");
}

void p2180_nav_imu(const float x[6])
{
    static TickType_t last;
    static uint32_t   n, mag_err;
    static uint32_t   p_seq;

    TickType_t now = xTaskGetTickCount();
    float dt = last ? (float)(now - last) / (float)configTICK_RATE_HZ : 0.01f;
    last = now;
    if (dt > 0.1f) dt = 0.1f;                                 /* back from anti-theft mode */

    if (s_req_cal)   { s_req_cal = false;   if (s_mag_ok) nav_cal_start(&s_nav); }
    if (s_req_north) { s_req_north = false; nav_set_north(&s_nav); cal_print(); }
    if (s_req_begin) { s_req_begin = false; nav_floor_reset(&s_nav); }

    uint32_t steps = nav_imu(&s_nav, x, dt);
    if (steps) post((int)steps, 0);

    if (++n % MAG_EVERY == 0U) {
        float m[3];
        if (s_mag_ok && bmm_sample(m)) {
            nav_cal_state_t was = s_nav.cal_state;
            nav_mag(&s_nav, m);
            if (was == NAV_CAL_RUNNING && s_nav.cal_state != NAV_CAL_RUNNING) {
                if (s_nav.cal_state == NAV_CAL_OK) cal_print();
                else printf("[nav] calibration failed: %s\r\n",
                            s_nav.cal_state == NAV_CAL_FAIL_MOVE ? "turn it more, in every direction" : "strange field, move away from metal");
            }
            mag_err = 0U;
        } else if (s_mag_ok && ++mag_err > 40U) {
            s_mag_ok = false;
            printf("[nav] BMM350 stopped answering\r\n");
        }

        p2180_env_t e;
        if (p2180_env_get(&e, &p_seq) && e.has_p) {
            int f = nav_press(&s_nav, e.press_hpa);
            if (f) post(0, f);
        }

        p2180_nav_state_t s = {
            s_mag_ok, s_nav.cal_state,
            (uint8_t)(s_nav.cal_n * 100U / NAV_CAL_SAMPLES), nav_heading(&s_nav)
        };
        taskENTER_CRITICAL();
        s_state = s;
        taskEXIT_CRITICAL();
    }
}

/* ---- UI side ------------------------------------------------------------------------ */
bool p2180_nav_event_get(p2180_nav_evt_t *e) { return s_evq && xQueueReceive(s_evq, e, 0) == pdTRUE; }

void p2180_nav_state(p2180_nav_state_t *s)
{
    taskENTER_CRITICAL();
    *s = s_state;
    taskEXIT_CRITICAL();
}

void p2180_nav_calibrate(void) { s_req_cal = true; }
void p2180_nav_set_north(void) { s_req_north = true; }
void p2180_nav_begin(void)     { s_req_begin = true; }
