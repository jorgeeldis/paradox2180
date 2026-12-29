/**
 * Paradox 2180 - climate sensors (SHT40 + DPS368) on the 1.8 V sensor bus.
 * See p2180_env.h. Both drivers are written from the sensor datasheets.
 */
#include <stdio.h>
#include <string.h>

#include "cybsp.h"
#include "cy_pdl.h"
#include "FreeRTOS.h"
#include "task.h"
#include "semphr.h"

#include "p2180_env.h"

/* ---- sensor bus: SCB0 on P8_0 (SCL) / P8_1 (SDA), 1.8 V ----------------- */
#define SBUS_HW             SCB0
#define SBUS_PCLK           PCLK_SCB0_CLOCK_SCB_EN
/* The BSP already runs 16-bit divider 0 of clock group 1 at 100 MHz / 32 =
 * 3.125 MHz for "CYBSP_I2C_CONTROLLER" but never connects SCB0 to it. */
#define SBUS_DIV_TYPE       CY_SYSCLK_DIV_16_BIT
#define SBUS_DIV_NUM        0U
#define SBUS_RATE_HZ        100000UL
#define SBUS_TIMEOUT_MS     5U

/* ---- calibration -------------------------------------------------------- */
/* The SHT40 sits on the kit PCB next to the MCU, so it reads the board's
 * temperature, not the room's. Measured against a room thermometer after
 * warm-up: the sensor reads 7.0 C high. Humidity is then corrected from the
 * same offset (the water content of the air does not change, only the
 * temperature it is measured at). */
#ifndef P2180_TEMP_OFFSET_C
#define P2180_TEMP_OFFSET_C (-7.0f)
#endif

#define ENV_TASK_STACK      (configMINIMAL_STACK_SIZE * 2)
#define ENV_TASK_PRIO       2U         /* like the motion task: it must not starve the climate readings */
#define ENV_PERIOD_MS       1000U

static cy_stc_scb_i2c_context_t s_ctx;
static SemaphoreHandle_t        s_bus_mx;
static bool                     s_bus_ok;

static bool sbus_init(void)
{
    Cy_SysClk_PeriGroupSlaveInit(CY_MMIO_SCB0_PERI_NR, CY_MMIO_SCB0_GROUP_NR,
                                 CY_MMIO_SCB0_SLAVE_NR, CY_MMIO_SCB0_CLK_HF_NR);
    Cy_SysClk_PeriPclkAssignDivider(SBUS_PCLK, SBUS_DIV_TYPE, SBUS_DIV_NUM);
    uint32_t clk = Cy_SysClk_PeriPclkGetFrequency(SBUS_PCLK, SBUS_DIV_TYPE, SBUS_DIV_NUM);

    cy_stc_scb_i2c_config_t cfg;
    memset(&cfg, 0, sizeof cfg);
    cfg.i2cMode            = CY_SCB_I2C_MASTER;
    cfg.useRxFifo          = false;    /* low-level API: firmware sends ACK/NAK */
    cfg.useTxFifo          = false;
    cfg.lowPhaseDutyCycle  = 8U;
    cfg.highPhaseDutyCycle = 8U;

    if (Cy_SCB_I2C_Init(SBUS_HW, &cfg, &s_ctx) != CY_SCB_I2C_SUCCESS) return false;
    uint32_t rate = Cy_SCB_I2C_SetDataRate(SBUS_HW, SBUS_RATE_HZ, clk);
    Cy_SCB_I2C_Enable(SBUS_HW);

    Cy_GPIO_Pin_FastInit(GPIO_PRT8, 0U, CY_GPIO_DM_OD_DRIVESLOW, 1U, P8_0_SCB0_I2C_SCL);
    Cy_GPIO_Pin_FastInit(GPIO_PRT8, 1U, CY_GPIO_DM_OD_DRIVESLOW, 1U, P8_1_SCB0_I2C_SDA);

    s_bus_mx = xSemaphoreCreateMutex();
    printf("[env] sensor bus SCB0: clk %lu Hz, I2C %lu Hz\r\n", (unsigned long)clk, (unsigned long)rate);
    return (s_bus_mx != NULL) && (rate != 0U);
}

/* Free a stuck bus: clock out whatever a sensor still holds, send a STOP and
 * restart the I2C block. Called with the bus mutex held. */
static void sbus_recover(void)
{
    static uint32_t count;
    Cy_SCB_I2C_Disable(SBUS_HW, &s_ctx);
    Cy_GPIO_Pin_FastInit(GPIO_PRT8, 0U, CY_GPIO_DM_OD_DRIVESLOW, 1U, HSIOM_SEL_GPIO);
    Cy_GPIO_Pin_FastInit(GPIO_PRT8, 1U, CY_GPIO_DM_OD_DRIVESLOW, 1U, HSIOM_SEL_GPIO);
    for (uint32_t i = 0U; i < 9U; i++) {
        Cy_GPIO_Write(GPIO_PRT8, 0U, 0U); Cy_SysLib_DelayUs(6U);
        Cy_GPIO_Write(GPIO_PRT8, 0U, 1U); Cy_SysLib_DelayUs(6U);
    }
    Cy_GPIO_Write(GPIO_PRT8, 0U, 0U); Cy_SysLib_DelayUs(6U);
    Cy_GPIO_Write(GPIO_PRT8, 1U, 0U); Cy_SysLib_DelayUs(6U);
    Cy_GPIO_Write(GPIO_PRT8, 0U, 1U); Cy_SysLib_DelayUs(6U);
    Cy_GPIO_Write(GPIO_PRT8, 1U, 1U); Cy_SysLib_DelayUs(6U);
    Cy_GPIO_Pin_FastInit(GPIO_PRT8, 0U, CY_GPIO_DM_OD_DRIVESLOW, 1U, P8_0_SCB0_I2C_SCL);
    Cy_GPIO_Pin_FastInit(GPIO_PRT8, 1U, CY_GPIO_DM_OD_DRIVESLOW, 1U, P8_1_SCB0_I2C_SDA);
    Cy_SCB_I2C_Enable(SBUS_HW);
    if ((count++ % 100U) == 0U) printf("[env] sensor bus was stuck, restarted (%lu)\r\n", (unsigned long)count);
}

/* One transaction: optional write phase, optional read phase (repeated start). */
static bool sbus_xfer(uint8_t addr, const uint8_t *wr, uint32_t wlen, uint8_t *rd, uint32_t rlen)
{
    if (!s_bus_ok) return false;
    cy_en_scb_i2c_status_t st = CY_SCB_I2C_SUCCESS;
    bool started = false;

    xSemaphoreTake(s_bus_mx, portMAX_DELAY);
    if (wlen) {
        st = Cy_SCB_I2C_MasterSendStart(SBUS_HW, addr, CY_SCB_I2C_WRITE_XFER, SBUS_TIMEOUT_MS, &s_ctx);
        started = (st == CY_SCB_I2C_SUCCESS);
        for (uint32_t i = 0U; i < wlen && st == CY_SCB_I2C_SUCCESS; i++)
            st = Cy_SCB_I2C_MasterWriteByte(SBUS_HW, wr[i], SBUS_TIMEOUT_MS, &s_ctx);
    }
    if (rlen && st == CY_SCB_I2C_SUCCESS) {
        st = started ? Cy_SCB_I2C_MasterSendReStart(SBUS_HW, addr, CY_SCB_I2C_READ_XFER, SBUS_TIMEOUT_MS, &s_ctx)
                     : Cy_SCB_I2C_MasterSendStart  (SBUS_HW, addr, CY_SCB_I2C_READ_XFER, SBUS_TIMEOUT_MS, &s_ctx);
        started = started || (st == CY_SCB_I2C_SUCCESS);
        for (uint32_t i = 0U; i < rlen && st == CY_SCB_I2C_SUCCESS; i++)
            st = Cy_SCB_I2C_MasterReadByte(SBUS_HW, (i + 1U < rlen) ? CY_SCB_I2C_ACK : CY_SCB_I2C_NAK,
                                           &rd[i], SBUS_TIMEOUT_MS, &s_ctx);
    }
    /* A sensor that does not answer its address still needs the STOP:
     * without it the bus stays taken and every later transfer fails. */
    if (started || st == CY_SCB_I2C_MASTER_MANUAL_ADDR_NAK) {
        cy_en_scb_i2c_status_t e = Cy_SCB_I2C_MasterSendStop(SBUS_HW, SBUS_TIMEOUT_MS, &s_ctx);
        if (st == CY_SCB_I2C_SUCCESS) st = e;
    }
    if (st != CY_SCB_I2C_SUCCESS && st != CY_SCB_I2C_MASTER_MANUAL_ADDR_NAK && st != CY_SCB_I2C_MASTER_MANUAL_NAK)
        sbus_recover();
    xSemaphoreGive(s_bus_mx);
    return st == CY_SCB_I2C_SUCCESS;
}

bool p2180_sbus_write(uint8_t addr, const uint8_t *data, uint32_t len) { return sbus_xfer(addr, data, len, NULL, 0U); }
bool p2180_sbus_read(uint8_t addr, uint8_t *data, uint32_t len)        { return sbus_xfer(addr, NULL, 0U, data, len); }
bool p2180_sbus_read_reg(uint8_t addr, uint8_t reg, uint8_t *data, uint32_t len)
{
    return sbus_xfer(addr, &reg, 1U, data, len);
}

static bool reg_write(uint8_t addr, uint8_t reg, uint8_t val)
{
    uint8_t b[2] = { reg, val };
    return p2180_sbus_write(addr, b, 2U);
}

/* ========================================================================= */
/* SHT40: temperature + humidity                                             */
/* ========================================================================= */
#define SHT40_ADDR          0x44U
#define SHT40_MEASURE_HIGH  0xFDU     /* high repeatability, ~8.3 ms */
#define SHT40_SOFT_RESET    0x94U

static uint8_t sht_crc(const uint8_t *d)          /* CRC-8, poly 0x31, init 0xFF */
{
    uint8_t crc = 0xFFU;
    for (uint32_t i = 0U; i < 2U; i++) {
        crc ^= d[i];
        for (uint32_t b = 0U; b < 8U; b++) crc = (crc & 0x80U) ? (uint8_t)((crc << 1) ^ 0x31U) : (uint8_t)(crc << 1);
    }
    return crc;
}

static bool sht40_read(float *t, float *rh)
{
    uint8_t cmd = SHT40_MEASURE_HIGH, d[6];
    if (!p2180_sbus_write(SHT40_ADDR, &cmd, 1U)) return false;
    vTaskDelay(pdMS_TO_TICKS(10));
    if (!p2180_sbus_read(SHT40_ADDR, d, 6U)) return false;
    if (sht_crc(&d[0]) != d[2] || sht_crc(&d[3]) != d[5]) return false;

    uint16_t raw_t = (uint16_t)((d[0] << 8) | d[1]);
    uint16_t raw_h = (uint16_t)((d[3] << 8) | d[4]);
    *t  = -45.0f + 175.0f * (float)raw_t / 65535.0f;
    float h = -6.0f + 125.0f * (float)raw_h / 65535.0f;
    *rh = (h < 0.0f) ? 0.0f : ((h > 100.0f) ? 100.0f : h);
    return true;
}

/* ========================================================================= */
/* DPS368: pressure (its own temperature is only used for compensation)      */
/* ========================================================================= */
#define DPS_ADDR            0x77U
#define DPS_PSR_B2          0x00U
#define DPS_TMP_B2          0x03U
#define DPS_PRS_CFG         0x06U
#define DPS_TMP_CFG         0x07U
#define DPS_MEAS_CFG        0x08U
#define DPS_CFG_REG         0x09U
#define DPS_RESET           0x0CU
#define DPS_PROD_ID         0x0DU
#define DPS_COEF            0x10U
#define DPS_COEF_SRCE       0x28U

#define DPS_MEAS_COEF_RDY   0x80U
#define DPS_MEAS_SENSOR_RDY 0x40U
#define DPS_MEAS_TMP_RDY    0x20U
#define DPS_MEAS_PRS_RDY    0x10U
#define DPS_CMD_TMP         0x02U
#define DPS_CMD_PRS         0x01U

#define DPS_OSR_CODE        0x03U          /* 8x oversampling, no result shift needed */
#define DPS_SCALE           7864320.0f     /* compensation scale factor for 8x */

static struct { int32_t c0, c1, c00, c10, c01, c11, c20, c21, c30; } s_dps;
static uint8_t s_dps_tmp_src;              /* bit 7 of TMP_CFG */

static int32_t sign_extend(uint32_t v, uint32_t bits)
{
    uint32_t m = 1UL << (bits - 1U);
    return (int32_t)((v ^ m) - m);
}

static bool dps_wait(uint8_t mask, uint32_t timeout_ms)
{
    for (uint32_t t = 0U; t < timeout_ms; t += 5U) {
        uint8_t v;
        if (p2180_sbus_read_reg(DPS_ADDR, DPS_MEAS_CFG, &v, 1U) && (v & mask) == mask) return true;
        vTaskDelay(pdMS_TO_TICKS(5));
    }
    return false;
}

static bool dps368_init(void)
{
    uint8_t id;
    if (!p2180_sbus_read_reg(DPS_ADDR, DPS_PROD_ID, &id, 1U)) return false;
    (void)reg_write(DPS_ADDR, DPS_RESET, 0x09U);           /* soft reset + FIFO flush */
    vTaskDelay(pdMS_TO_TICKS(50));
    if (!dps_wait(DPS_MEAS_COEF_RDY | DPS_MEAS_SENSOR_RDY, 200U)) return false;

    uint8_t c[18], src;
    if (!p2180_sbus_read_reg(DPS_ADDR, DPS_COEF, c, sizeof c)) return false;
    if (!p2180_sbus_read_reg(DPS_ADDR, DPS_COEF_SRCE, &src, 1U)) return false;

    s_dps.c0  = sign_extend(((uint32_t)c[0] << 4) | (c[1] >> 4), 12U);
    s_dps.c1  = sign_extend(((uint32_t)(c[1] & 0x0FU) << 8) | c[2], 12U);
    s_dps.c00 = sign_extend(((uint32_t)c[3] << 12) | ((uint32_t)c[4] << 4) | (c[5] >> 4), 20U);
    s_dps.c10 = sign_extend(((uint32_t)(c[5] & 0x0FU) << 16) | ((uint32_t)c[6] << 8) | c[7], 20U);
    s_dps.c01 = sign_extend(((uint32_t)c[8]  << 8) | c[9],  16U);
    s_dps.c11 = sign_extend(((uint32_t)c[10] << 8) | c[11], 16U);
    s_dps.c20 = sign_extend(((uint32_t)c[12] << 8) | c[13], 16U);
    s_dps.c21 = sign_extend(((uint32_t)c[14] << 8) | c[15], 16U);
    s_dps.c30 = sign_extend(((uint32_t)c[16] << 8) | c[17], 16U);
    s_dps_tmp_src = (uint8_t)(src & 0x80U);                /* use the same temp sensor the coefs were made with */

    bool ok = reg_write(DPS_ADDR, DPS_PRS_CFG, DPS_OSR_CODE) &&
              reg_write(DPS_ADDR, DPS_TMP_CFG, (uint8_t)(s_dps_tmp_src | DPS_OSR_CODE)) &&
              reg_write(DPS_ADDR, DPS_CFG_REG, 0x00U);     /* no shifts at 8x */
    printf("[env] DPS368 id 0x%02X %s\r\n", id, ok ? "ready" : "config failed");
    return ok;
}

static bool dps_read_raw(uint8_t reg, int32_t *raw)
{
    uint8_t b[3];
    if (!p2180_sbus_read_reg(DPS_ADDR, reg, b, 3U)) return false;
    *raw = sign_extend(((uint32_t)b[0] << 16) | ((uint32_t)b[1] << 8) | b[2], 24U);
    return true;
}

static bool dps368_read(float *press_hpa)
{
    int32_t traw, praw;
    if (!reg_write(DPS_ADDR, DPS_MEAS_CFG, DPS_CMD_TMP) || !dps_wait(DPS_MEAS_TMP_RDY, 100U) ||
        !dps_read_raw(DPS_TMP_B2, &traw)) return false;
    if (!reg_write(DPS_ADDR, DPS_MEAS_CFG, DPS_CMD_PRS) || !dps_wait(DPS_MEAS_PRS_RDY, 100U) ||
        !dps_read_raw(DPS_PSR_B2, &praw)) return false;

    float t = (float)traw / DPS_SCALE;
    float p = (float)praw / DPS_SCALE;
    float pa = (float)s_dps.c00
             + p * ((float)s_dps.c10 + p * ((float)s_dps.c20 + p * (float)s_dps.c30))
             + t * (float)s_dps.c01
             + t * p * ((float)s_dps.c11 + p * (float)s_dps.c21);
    *press_hpa = pa / 100.0f;
    return (*press_hpa > 300.0f) && (*press_hpa < 1200.0f);
}

/* ========================================================================= */
/* Calibration                                                               */
/* ========================================================================= */
/* e^x for |x| < ~3 without libm: halve 4 times, 6-term series, square back. */
static float exp_small(float x)
{
    float y = x / 16.0f;
    float r = 1.0f + y * (1.0f + y / 2.0f * (1.0f + y / 3.0f * (1.0f + y / 4.0f * (1.0f + y / 5.0f))));
    for (int i = 0; i < 4; i++) r *= r;
    return r;
}

/* Magnus formula exponent: saturation vapour pressure is 6.112 hPa * e^m(T). */
static float magnus(float t) { return 17.62f * t / (243.12f + t); }

static void calibrate(float t_board, float rh_board, float *t_room, float *rh_room)
{
    float t = t_board + P2180_TEMP_OFFSET_C;
    /* same vapour pressure, lower temperature: RH_room = RH_board * es(Tb) / es(Tr) */
    float rh = rh_board * exp_small(magnus(t_board) - magnus(t));
    *t_room  = t;
    *rh_room = (rh < 0.0f) ? 0.0f : ((rh > 100.0f) ? 100.0f : rh);
}

/* ========================================================================= */
/* Task and GUI access                                                       */
/* ========================================================================= */
static p2180_env_t s_last;

static void env_task(void *arg)
{
    (void)arg;
    uint8_t rst = SHT40_SOFT_RESET;
    bool sht_ok = p2180_sbus_write(SHT40_ADDR, &rst, 1U);
    vTaskDelay(pdMS_TO_TICKS(2));
    bool dps_ok = dps368_init();
    printf("[env] SHT40 %s, DPS368 %s\r\n", sht_ok ? "found" : "NOT found", dps_ok ? "found" : "NOT found");

    TickType_t last = xTaskGetTickCount();
    uint32_t n = 0U, sht_miss = 0U, dps_miss = 0U;
    for (;;) {
        p2180_env_t s = s_last;
        float t, h, p;
        if (sht40_read(&t, &h)) { calibrate(t, h, &s.temp_c, &s.hum_pct); s.has_th = true; sht_miss = 0U; }
        else if ((sht_miss++ % 10U) == 2U) printf("[env] SHT40 (temperature, humidity) is not answering\r\n");
        if (!dps_ok) dps_ok = ((n % 10U) == 0U) && dps368_init();     /* retry every ~10 s */
        if (dps_ok) {
            if (dps368_read(&p)) { s.press_hpa = p; s.has_p = true; dps_miss = 0U; }
            else if (++dps_miss >= 3U) {                              /* set it up again */
                printf("[env] DPS368 (pressure) is not answering\r\n");
                dps_miss = 0U; dps_ok = false;
            }
        }

        if (s.has_th || s.has_p) {
            s.seq = s_last.seq + 1U;
            taskENTER_CRITICAL();
            s_last = s;
            taskEXIT_CRITICAL();
        }
        if ((n++ % 30U) == 0U)
            printf("[env] %.2f C  %.1f %%RH  %.2f hPa\r\n", (double)s.temp_c, (double)s.hum_pct, (double)s.press_hpa);
        vTaskDelayUntil(&last, pdMS_TO_TICKS(ENV_PERIOD_MS));
    }
}

bool p2180_env_get(p2180_env_t *out, uint32_t *last_seq)
{
    taskENTER_CRITICAL();
    *out = s_last;
    taskEXIT_CRITICAL();
    if (out->seq == 0U || out->seq == *last_seq) return false;
    *last_seq = out->seq;
    return true;
}

void p2180_env_init(void)
{
    static bool done;
    if (done) return;
    done = true;

    s_bus_ok = sbus_init();
    if (!s_bus_ok) { printf("[env] sensor bus init failed\r\n"); return; }
    if (xTaskCreate(env_task, "P2180 env", ENV_TASK_STACK, NULL, ENV_TASK_PRIO, NULL) != pdPASS)
        printf("[env] could not start climate task\r\n");
}
