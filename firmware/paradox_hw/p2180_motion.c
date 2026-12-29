/**
 * Paradox 2180 - motion: BMI270 IMU + DEEPCRAFT anti-theft model (NPU).
 *
 * Motion task, 100 Hz:
 *   guard off: every sample -> fall model (p2180_fall.c) -> P2180_MOTION_FALL
 *              and -> compass heading + steps (p2180_nav.c)
 *   guard on (anti-theft):
 *   BMI270 sample -> IMAI_enqueue()            (model keeps a 2 s window)
 *   every 10th sample IMAI_dequeue() -> scores (10 predictions per second)
 *   decision rule -> event queue -> UI thread (ui_guard_pickup / ui_guard_bump)
 *
 * Bosch BMI270 SensorAPI is used only for init/config/read, through our own
 * bus callbacks on p2180_sbus_* (the shared, mutex-protected SCB0 bus).
 */
#include <stdio.h>
#include <string.h>
#include "cy_pdl.h"
#include "FreeRTOS.h"
#include "task.h"
#include "queue.h"
#include "bmi2.h"
#include "bmi270.h"
#include "antitheft.h"
#include "p2180_env.h"
#include "p2180_motion.h"
#include "p2180_fall.h"
#include "p2180_nav.h"

/* ---- tuning ------------------------------------------------------------- */
#define MOTION_TASK_PRIO        2U        /* above env/touch (1), below GFX (3) */
#define MOTION_TASK_STACK       2048U     /* words */
#define MOTION_PERIOD_MS        10U       /* 100 Hz, same as the training data */

#define P2180_GUARD_GRACE_MS    3000U     /* after arming: window fill + hand away */
#define PICKUP_MIN_SCORE        0.70f     /* picked_up probability ...            */
#define PICKUP_RUN              3U        /* ... in N predictions in a row (300 ms) */
#define PICKUP_COOLDOWN_MS      3000U
#define BUMP_MIN_SCORE          0.60f
#define BUMP_RUN                2U
#define BUMP_COOLDOWN_MS        1500U

#ifndef P2180_MOTION_LOG
#define P2180_MOTION_LOG        1         /* print scores at 2 Hz while armed */
#endif
#ifndef P2180_USE_FALL
#define P2180_USE_FALL          1         /* fall model runs whenever the guard is off */
#endif

/* ---- IMU: must match the DEEPCRAFT data-collection firmware --------------- */
#define IMU_ADDR                BMI2_I2C_PRIM_ADDR   /* 0x68 */
#define ACC_RANGE_G             8.0f
#define GYR_RANGE_DPS           1000.0f
#define GRAVITY                 9.80665f
#define LSB_HALF                32768.0f             /* 16-bit sensor */
#define IMU_RW_CHUNK            32U                  /* config-upload burst */

static struct bmi2_dev s_imu;
static uint8_t s_imu_addr = IMU_ADDR;

static BMI2_INTF_RETURN_TYPE imu_read(uint8_t reg, uint8_t *data, uint32_t len, void *ctx)
{
    return p2180_sbus_read_reg(*(uint8_t *)ctx, reg, data, len) ? BMI2_INTF_RET_SUCCESS : -1;
}

static BMI2_INTF_RETURN_TYPE imu_write(uint8_t reg, const uint8_t *data, uint32_t len, void *ctx)
{
    uint8_t buf[1U + IMU_RW_CHUNK];
    if (len > IMU_RW_CHUNK) return -1;
    buf[0] = reg;
    memcpy(&buf[1], data, len);
    return p2180_sbus_write(*(uint8_t *)ctx, buf, len + 1U) ? BMI2_INTF_RET_SUCCESS : -1;
}

static void imu_delay_us(uint32_t us, void *ctx)
{
    (void)ctx;
    if (us >= 1000U) vTaskDelay(pdMS_TO_TICKS((us + 999U) / 1000U));
    else             Cy_SysLib_DelayUs((uint16_t)us);
}

static bool imu_init(void)
{
    s_imu.intf           = BMI2_I2C_INTF;
    s_imu.read           = imu_read;
    s_imu.write          = imu_write;
    s_imu.delay_us       = imu_delay_us;
    s_imu.intf_ptr       = &s_imu_addr;
    s_imu.read_write_len = IMU_RW_CHUNK;
    s_imu.config_file_ptr = NULL;                     /* Bosch default config */

    int8_t r = bmi270_init(&s_imu);                   /* uploads the 8 KB config */
    if (r != BMI2_OK) { printf("[motion] bmi270_init failed %d\r\n", r); return false; }

    struct bmi2_sens_config cfg[2] = { { .type = BMI2_ACCEL }, { .type = BMI2_GYRO } };
    r = bmi2_get_sensor_config(cfg, 2, &s_imu);
    cfg[0].cfg.acc.odr         = BMI2_ACC_ODR_100HZ;
    cfg[0].cfg.acc.range       = BMI2_ACC_RANGE_8G;
    cfg[0].cfg.acc.bwp         = BMI2_ACC_OSR4_AVG1;
    cfg[0].cfg.acc.filter_perf = BMI2_PERF_OPT_MODE;
    cfg[1].cfg.gyr.odr         = BMI2_GYR_ODR_100HZ;
    cfg[1].cfg.gyr.range       = BMI2_GYR_RANGE_1000;
    cfg[1].cfg.gyr.bwp         = BMI2_GYR_NORMAL_MODE;
    cfg[1].cfg.gyr.noise_perf  = BMI2_POWER_OPT_MODE;
    cfg[1].cfg.gyr.filter_perf = BMI2_PERF_OPT_MODE;
    if (r == BMI2_OK) r = bmi2_set_sensor_config(cfg, 2, &s_imu);

    const uint8_t sens[2] = { BMI2_ACCEL, BMI2_GYRO };
    if (r == BMI2_OK) r = bmi2_sensor_enable(sens, 2, &s_imu);
    if (r != BMI2_OK) { printf("[motion] bmi270 config failed %d\r\n", r); return false; }

    printf("[motion] bmi270 ok: 100 Hz, 8 g, 1000 dps\r\n");
    return true;
}

/* [ax ay az] m/s^2, [gx gy gz] deg/s, X/Y negated like USE_SENSOR_REMAPPING. */
static bool imu_sample(float out[6])
{
    struct bmi2_sens_data d;
    if (bmi2_get_sensor_data(&d, &s_imu) != BMI2_OK) return false;
    const float ka = GRAVITY * ACC_RANGE_G / LSB_HALF;
    const float kg = GYR_RANGE_DPS / LSB_HALF;
    out[0] = -(float)d.acc.x * ka;  out[1] = -(float)d.acc.y * ka;  out[2] = (float)d.acc.z * ka;
    out[3] = -(float)d.gyr.x * kg;  out[4] = -(float)d.gyr.y * kg;  out[5] = (float)d.gyr.z * kg;
    return true;
}

/* ---- model + decision rule ----------------------------------------------- */
static QueueHandle_t      s_evq;
static volatile bool      s_armed;
static volatile bool      s_rearm;            /* armed edge: reset window + grace */
static int                s_i_pick = -1, s_i_bump = -1;

static void class_indices(void)
{
    static const char *names[] = IMAI_DATA_OUT_SYMBOLS;
    for (int i = 0; i < IMAI_DATA_OUT_COUNT; i++) {
        if (!strcmp(names[i], "picked_up")) s_i_pick = i;
        if (!strcmp(names[i], "bump"))      s_i_bump = i;
    }
}

static int argmax(const float *s)
{
    int b = 0;
    for (int i = 1; i < IMAI_DATA_OUT_COUNT; i++) if (s[i] > s[b]) b = i;
    return b;
}

static void post(p2180_motion_evt_t e)
{
    (void)xQueueSend(s_evq, &e, 0);
}

static void motion_task(void *arg)
{
    (void)arg;
    bool imu_ok = imu_init();
    int  r = IMAI_init();                          /* model to NPU, window cleared */
    if (r != IMAI_RET_SUCCESS) printf("[motion] IMAI_init failed %d\r\n", r);
    if (!imu_ok || r != IMAI_RET_SUCCESS) { vTaskDelete(NULL); return; }
    class_indices();
    if (s_i_pick < 0 || s_i_bump < 0) { printf("[motion] model has no picked_up/bump class\r\n"); vTaskDelete(NULL); return; }
    printf("[motion] antitheft model ready (pick=%d bump=%d)\r\n", s_i_pick, s_i_bump);
    p2180_nav_start();
#if P2180_USE_FALL
    p2180_fall_init();
    bool fall_was_on = true;
#endif

    TickType_t wake = xTaskGetTickCount();
    TickType_t quiet_until = 0, pick_block = 0, bump_block = 0;
    uint32_t   pick_run = 0, bump_run = 0, n_pred = 0;
    float      x[6], s[IMAI_DATA_OUT_COUNT];

    for (;;) {
        if (!s_armed) {
#if P2180_USE_FALL
            /* Guard off: the IMU feeds the fall model at 100 Hz. */
            if (!fall_was_on) { p2180_fall_reset(); fall_was_on = true; wake = xTaskGetTickCount(); }
            vTaskDelayUntil(&wake, pdMS_TO_TICKS(MOTION_PERIOD_MS));
            if (imu_sample(x)) {
                if (p2180_fall_feed(x)) { post(P2180_MOTION_FALL); }
                p2180_nav_imu(x);
            }
#else
            vTaskDelayUntil(&wake, pdMS_TO_TICKS(MOTION_PERIOD_MS));
            if (imu_sample(x)) p2180_nav_imu(x);
#endif
            continue;
        }
#if P2180_USE_FALL
        fall_was_on = false;                       /* guard on: anti-theft owns the IMU */
#endif
        if (s_rearm) {
            s_rearm = false;
            (void)IMAI_soft_reset();
            pick_run = bump_run = 0;
            quiet_until = xTaskGetTickCount() + pdMS_TO_TICKS(P2180_GUARD_GRACE_MS);
        }

        vTaskDelayUntil(&wake, pdMS_TO_TICKS(MOTION_PERIOD_MS));
        if (!imu_sample(x)) continue;
        if (IMAI_enqueue(x) != IMAI_RET_SUCCESS) continue;
        if (IMAI_dequeue(s) != IMAI_RET_SUCCESS) continue;    /* NODATA 9 of 10 */

        TickType_t now = xTaskGetTickCount();
        int top = argmax(s);
        pick_run = (s[s_i_pick] >= PICKUP_MIN_SCORE) ? pick_run + 1U : 0U;
        bump_run = (top == s_i_bump && s[s_i_bump] >= BUMP_MIN_SCORE) ? bump_run + 1U : 0U;

#if P2180_MOTION_LOG
        if ((++n_pred % 5U) == 0U || pick_run || bump_run) {
            static const char *nm[] = IMAI_DATA_OUT_SYMBOLS;
            printf("[motion]");
            for (int i = 0; i < IMAI_DATA_OUT_COUNT; i++) printf(" %s %.2f", nm[i], (double)s[i]);
            printf("%s\r\n", (now < quiet_until) ? " (grace)" : "");
        }
#else
        (void)n_pred;
#endif
        if (now < quiet_until) continue;

        if (pick_run >= PICKUP_RUN && now >= pick_block) {
            post(P2180_MOTION_PICKUP);
            pick_block = now + pdMS_TO_TICKS(PICKUP_COOLDOWN_MS);
            bump_block = pick_block;                /* a lift is not also a bump */
            pick_run = bump_run = 0;
        } else if (bump_run >= BUMP_RUN && now >= bump_block) {
            post(P2180_MOTION_BUMP);
            bump_block = now + pdMS_TO_TICKS(BUMP_COOLDOWN_MS);
            bump_run = 0;
        }
    }
}

/* ---- API ------------------------------------------------------------------ */
void p2180_motion_init(void)
{
    s_evq = xQueueCreate(8, sizeof(p2180_motion_evt_t));
    if (xTaskCreate(motion_task, "motion", MOTION_TASK_STACK, NULL, MOTION_TASK_PRIO, NULL) != pdPASS)
        printf("[motion] task create failed\r\n");
}

void p2180_motion_guard(bool armed)
{
    if (armed && !s_armed) s_rearm = true;
    s_armed = armed;
}

bool p2180_motion_event_get(p2180_motion_evt_t *e)
{
    return s_evq && xQueueReceive(s_evq, e, 0) == pdTRUE;
}
