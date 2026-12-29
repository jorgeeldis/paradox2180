/* Paradox 2180 - XPT2046 touch driver (written from the XPT2046 datasheet). */
#include "p2180_touch.h"
#include "p2180_lcd.h"

#include <stdio.h>

#include "cy_pdl.h"
#include "FreeRTOS.h"
#include "task.h"
#include "lvgl.h"

#define CLK_PRT     GPIO_PRT16
#define CLK_PIN     0U
#define DIN_PRT     GPIO_PRT16
#define DIN_PIN     1U
#define DO_PRT      GPIO_PRT16
#define DO_PIN      2U
#define CS_PRT      GPIO_PRT16      /* P16_4 (D7): P17_2 is damaged on this board */
#define CS_PIN      4U

/* XPT2046 control bytes: start, channel, 12-bit, differential, PD=00 */
#define CMD_X       0xD0U
#define CMD_Y       0x90U
#define CMD_Z1      0xB0U
#define CMD_Z2      0xC0U

static uint16_t s_z1, s_z2;                       /* last raw pressure reads (debug) */
static float s_cal[6] = { P2180_TOUCH_XA, P2180_TOUCH_XB, P2180_TOUCH_XC,
                          P2180_TOUCH_YA, P2180_TOUCH_YB, P2180_TOUCH_YC };

/* ------------------------------------------------------------------------ */
/* Bit-banged SPI on the shared pins                                          */
/* ------------------------------------------------------------------------ */
static void pins_to_gpio(void)
{
    Cy_GPIO_Pin_FastInit(CLK_PRT, CLK_PIN, CY_GPIO_DM_STRONG_IN_OFF, 0U, HSIOM_SEL_GPIO);
    Cy_GPIO_Pin_FastInit(DIN_PRT, DIN_PIN, CY_GPIO_DM_STRONG_IN_OFF, 0U, HSIOM_SEL_GPIO);
}

static void pins_to_spi(void)
{
    Cy_GPIO_Pin_FastInit(CLK_PRT, CLK_PIN, CY_GPIO_DM_STRONG_IN_OFF, 0U, P16_0_SCB10_SPI_CLK);
    Cy_GPIO_Pin_FastInit(DIN_PRT, DIN_PIN, CY_GPIO_DM_STRONG_IN_OFF, 0U, P16_1_SCB10_SPI_MOSI);
}

static inline void tick(void) { Cy_SysLib_DelayUs(1U); }

static uint16_t xfer(uint8_t cmd)
{
    for (int32_t b = 7; b >= 0; b--) {
        Cy_GPIO_Write(DIN_PRT, DIN_PIN, (cmd >> b) & 1U);
        tick();
        Cy_GPIO_Write(CLK_PRT, CLK_PIN, 1U);       /* chip samples DIN here */
        tick();
        Cy_GPIO_Write(CLK_PRT, CLK_PIN, 0U);
    }
    Cy_GPIO_Write(DIN_PRT, DIN_PIN, 0U);
    uint16_t v = 0U;
    for (uint32_t i = 0U; i < 16U; i++) {
        tick();
        Cy_GPIO_Write(CLK_PRT, CLK_PIN, 1U);
        tick();
        Cy_GPIO_Write(CLK_PRT, CLK_PIN, 0U);       /* chip shifts DOUT here */
        v = (uint16_t)((v << 1) | (Cy_GPIO_Read(DO_PRT, DO_PIN) & 1U));
    }
    return (uint16_t)((v >> 4) & 0x0FFFU);         /* 1 busy bit + 12 data + 3 pad */
}

static uint16_t median5(uint8_t cmd)
{
    uint16_t s[5];
    for (uint32_t i = 0U; i < 5U; i++) { s[i] = xfer(cmd); }
    for (uint32_t i = 1U; i < 5U; i++) {           /* insertion sort */
        uint16_t k = s[i]; int32_t j = (int32_t) i - 1;
        while ((j >= 0) && (s[j] > k)) { s[j + 1] = s[j]; j--; }
        s[j + 1] = k;
    }
    return s[2];
}

bool p2180_touch_raw(uint16_t *rx, uint16_t *ry, uint16_t *z)
{
    pins_to_gpio();
    Cy_GPIO_Write(CS_PRT, CS_PIN, 0U);
    tick();
    uint16_t z1 = xfer(CMD_Z1);
    uint16_t z2 = xfer(CMD_Z2);
    s_z1 = z1; s_z2 = z2;
    int32_t  zz = (int32_t) z1 + 4095 - (int32_t) z2;
    uint16_t x = 0U, y = 0U;
    /* z1 < 20: no press (an unconnected T_DO would otherwise read as one). */
    bool down = (z1 >= 20U) && (zz > P2180_TOUCH_Z_MIN);
    if (down) {
        (void) xfer(CMD_X);                        /* first conversion is noisy: discard */
        x = median5(CMD_X);
        y = median5(CMD_Y);
        (void) xfer(CMD_X & 0xFCU);                /* keep PD=00 so the pen IRQ stays armed */
    }
    Cy_GPIO_Write(CS_PRT, CS_PIN, 1U);
    pins_to_spi();
    if (rx) { *rx = x; }
    if (ry) { *ry = y; }
    if (z)  { *z  = (uint16_t)((zz < 0) ? 0 : zz); }
    return down;
}

/* ------------------------------------------------------------------------ */
/* Calibration (3 points, affine fit)                                         */
/* ------------------------------------------------------------------------ */
#if P2180_TOUCH_CAL
static void cross(int32_t x, int32_t y, uint16_t c)
{
    p2180_lcd_rect(x - 12, y - 1, 25, 3, c);
    p2180_lcd_rect(x - 1, y - 12, 3, 25, c);
}

static void wait_release(void)
{
    uint32_t up = 0U;
    for (uint32_t t = 0U; (up < 5U) && (t < 150U); t++) {   /* give up after 3 s */
        up = p2180_touch_raw(NULL, NULL, NULL) ? 0U : up + 1U;
        vTaskDelay(pdMS_TO_TICKS(20));
    }
    if (up < 5U) {
        printf("[touch] still reads as pressed (z1=%u z2=%u): T_DO looks wrong\r\n",
               (unsigned) s_z1, (unsigned) s_z2);
    }
}

static void sample_point(int32_t sx, int32_t sy, float *rx, float *ry)
{
    p2180_lcd_fill(0x0000U);
    cross(sx, sy, 0xFFFFU);
    wait_release();
    uint32_t n = 0U, t = 0U; float ax = 0.0f, ay = 0.0f;
    while (n < 16U) {
        uint16_t x, y, z;
        bool down = p2180_touch_raw(&x, &y, &z);
        if (down) { ax += x; ay += y; n++; }
        else if (n > 0U) { n = 0U; ax = ay = 0.0f; }     /* lifted early: start over */
        if ((++t % 50U) == 0U) {                          /* every 0.5 s: show what the chip says */
            printf("[touch] z1=%u z2=%u z=%u x=%u y=%u %s\r\n", (unsigned) s_z1, (unsigned) s_z2,
                   (unsigned) z, (unsigned) x, (unsigned) y, down ? "PRESSED" : "-");
        }
        vTaskDelay(pdMS_TO_TICKS(10));
    }
    cross(sx, sy, 0x07E0U);                               /* green = taken */
    *rx = ax / 16.0f; *ry = ay / 16.0f;
    printf("[touch] target (%ld,%ld) raw (%.0f,%.0f)\r\n", (long) sx, (long) sy, (double) *rx, (double) *ry);
    wait_release();
}

/* Solve [r1x r1y 1; r2x r2y 1; r3x r3y 1] * [a b c]' = [s1 s2 s3]' (Cramer). */
static bool solve3(const float rx[3], const float ry[3], const float s[3], float out[3])
{
    float d = rx[0] * (ry[1] - ry[2]) - ry[0] * (rx[1] - rx[2]) + (rx[1] * ry[2] - rx[2] * ry[1]);
    if ((d > -1.0f) && (d < 1.0f)) { return false; }
    out[0] = (s[0] * (ry[1] - ry[2]) - ry[0] * (s[1] - s[2]) + (s[1] * ry[2] - s[2] * ry[1])) / d;
    out[1] = (rx[0] * (s[1] - s[2]) - s[0] * (rx[1] - rx[2]) + (rx[1] * s[2] - rx[2] * s[1])) / d;
    out[2] = (rx[0] * (ry[1] * s[2] - ry[2] * s[1]) - ry[0] * (rx[1] * s[2] - rx[2] * s[1])
              + s[0] * (rx[1] * ry[2] - rx[2] * ry[1])) / d;
    return true;
}

static void calibrate(void)
{
    const float sx[3] = { 48.0f, 432.0f, 240.0f };
    const float sy[3] = { 40.0f, 160.0f, 280.0f };
    float rx[3], ry[3];
    printf("[touch] calibration: tap each cross and hold until it turns green\r\n");
    for (uint32_t i = 0U; i < 3U; i++) { sample_point((int32_t) sx[i], (int32_t) sy[i], &rx[i], &ry[i]); }

    float cx[3], cy[3];
    if (solve3(rx, ry, sx, cx) && solve3(rx, ry, sy, cy)) {
        s_cal[0] = cx[0]; s_cal[1] = cx[1]; s_cal[2] = cx[2];
        s_cal[3] = cy[0]; s_cal[4] = cy[1]; s_cal[5] = cy[2];
        printf("[touch] calibration done. Paste into p2180_touch.h and set P2180_TOUCH_CAL 0:\r\n");
        printf("#define P2180_TOUCH_XA      %.5ff\r\n", (double) s_cal[0]);
        printf("#define P2180_TOUCH_XB      %.5ff\r\n", (double) s_cal[1]);
        printf("#define P2180_TOUCH_XC      %.2ff\r\n", (double) s_cal[2]);
        printf("#define P2180_TOUCH_YA      %.5ff\r\n", (double) s_cal[3]);
        printf("#define P2180_TOUCH_YB      %.5ff\r\n", (double) s_cal[4]);
        printf("#define P2180_TOUCH_YC      %.2ff\r\n", (double) s_cal[5]);
        p2180_lcd_fill(0x07E0U);
    } else {
        printf("[touch] calibration failed (points too close); keeping defaults\r\n");
        p2180_lcd_fill(0xF800U);
    }
    vTaskDelay(pdMS_TO_TICKS(500));
    p2180_lcd_fill(0x0000U);
}
#endif

/* ------------------------------------------------------------------------ */
/* LVGL input                                                                 */
/* ------------------------------------------------------------------------ */
static void indev_read(lv_indev_t *indev, lv_indev_data_t *data)
{
    (void) indev;
    static int32_t last_x, last_y;
    uint16_t rx, ry;
    if (p2180_touch_raw(&rx, &ry, NULL)) {
        float fx = s_cal[0] * rx + s_cal[1] * ry + s_cal[2];
        float fy = s_cal[3] * rx + s_cal[4] * ry + s_cal[5];
        int32_t x = (int32_t) fx, y = (int32_t) fy;
        if (x < 0) { x = 0; }
        if (y < 0) { y = 0; }
        if (x > (int32_t) P2180_LCD_W - 1) { x = (int32_t) P2180_LCD_W - 1; }
        if (y > (int32_t) P2180_LCD_H - 1) { y = (int32_t) P2180_LCD_H - 1; }
        last_x = x; last_y = y;
        data->state = LV_INDEV_STATE_PRESSED;
    } else {
        data->state = LV_INDEV_STATE_RELEASED;
    }
    data->point.x = last_x;
    data->point.y = last_y;
}

void p2180_touch_init(void)
{
    Cy_GPIO_Pin_FastInit(CS_PRT, CS_PIN, CY_GPIO_DM_STRONG_IN_OFF, 1U, HSIOM_SEL_GPIO);
    Cy_GPIO_Pin_FastInit(DO_PRT, DO_PIN, CY_GPIO_DM_HIGHZ, 0U, HSIOM_SEL_GPIO);

    /* Can the chip drive its own touch pins? (T_DO is high-Z while T_CS is
     * high, so briefly driving it here is safe.) */
    {
        uint32_t c0, c1, d0, d1;
        Cy_GPIO_SetDrivemode(CS_PRT, CS_PIN, CY_GPIO_DM_STRONG);
        Cy_GPIO_Write(CS_PRT, CS_PIN, 0U); Cy_SysLib_DelayUs(20U); c0 = Cy_GPIO_Read(CS_PRT, CS_PIN);
        Cy_GPIO_Write(CS_PRT, CS_PIN, 1U); Cy_SysLib_DelayUs(20U); c1 = Cy_GPIO_Read(CS_PRT, CS_PIN);
        Cy_GPIO_SetDrivemode(DO_PRT, DO_PIN, CY_GPIO_DM_STRONG);
        Cy_GPIO_Write(DO_PRT, DO_PIN, 0U); Cy_SysLib_DelayUs(20U); d0 = Cy_GPIO_Read(DO_PRT, DO_PIN);
        Cy_GPIO_Write(DO_PRT, DO_PIN, 1U); Cy_SysLib_DelayUs(20U); d1 = Cy_GPIO_Read(DO_PRT, DO_PIN);
        Cy_GPIO_SetDrivemode(DO_PRT, DO_PIN, CY_GPIO_DM_HIGHZ);
        Cy_GPIO_SetDrivemode(CS_PRT, CS_PIN, CY_GPIO_DM_STRONG_IN_OFF);
        printf("[touch] pin self-test: P16_4 (T_CS) 0->%lu 1->%lu %s | P16_2 (T_DO) 0->%lu 1->%lu %s\r\n",
               (unsigned long) c0, (unsigned long) c1, (c0 == 0U && c1 == 1U) ? "PASS" : "FAIL",
               (unsigned long) d0, (unsigned long) d1, (d0 == 0U && d1 == 1U) ? "PASS" : "FAIL");
    }

    /* Is anything driving T_DO? Read it with a pull-up and a pull-down:
     * a floating wire follows the pull, a driven one doesn't. */
    uint32_t r[4];
    for (uint32_t sel = 0U; sel < 2U; sel++) {
        Cy_GPIO_Write(CS_PRT, CS_PIN, sel ? 0U : 1U);
        Cy_GPIO_SetDrivemode(DO_PRT, DO_PIN, CY_GPIO_DM_PULLUP);
        Cy_GPIO_Write(DO_PRT, DO_PIN, 1U);
        Cy_SysLib_DelayUs(50U);
        r[sel * 2U] = Cy_GPIO_Read(DO_PRT, DO_PIN);
        Cy_GPIO_SetDrivemode(DO_PRT, DO_PIN, CY_GPIO_DM_PULLDOWN);
        Cy_GPIO_Write(DO_PRT, DO_PIN, 0U);
        Cy_SysLib_DelayUs(50U);
        r[sel * 2U + 1U] = Cy_GPIO_Read(DO_PRT, DO_PIN);
    }
    Cy_GPIO_Write(CS_PRT, CS_PIN, 1U);
    Cy_GPIO_SetDrivemode(DO_PRT, DO_PIN, CY_GPIO_DM_HIGHZ);
    printf("[touch] T_DO with T_CS high: pull-up->%lu pull-down->%lu | T_CS low: pull-up->%lu pull-down->%lu\r\n",
           (unsigned long) r[0], (unsigned long) r[1], (unsigned long) r[2], (unsigned long) r[3]);

    /* 5 s of raw reads: leave it untouched first, then press anywhere. */
    printf("[touch] raw test for 5 s: don't touch for 2 s, then press and hold\r\n");
    for (uint32_t i = 0U; i < 10U; i++) {
        uint16_t x, y, z;
        bool d = p2180_touch_raw(&x, &y, &z);
        printf("[touch] z1=%4u z2=%4u z=%4u x=%4u y=%4u %s\r\n", (unsigned) s_z1, (unsigned) s_z2,
               (unsigned) z, (unsigned) x, (unsigned) y, d ? "PRESSED" : "-");
        vTaskDelay(pdMS_TO_TICKS(500));
    }

#if P2180_TOUCH_CAL
    calibrate();
#endif

    lv_indev_t *indev = lv_indev_create();
    lv_indev_set_type(indev, LV_INDEV_TYPE_POINTER);
    lv_indev_set_read_cb(indev, indev_read);
}
