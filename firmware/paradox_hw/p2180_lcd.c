/* Paradox 2180 - ST7796S 480x320 SPI LCD driver (written from the ST7796S
 * datasheet). Blocking SPI on SCB10; called only from the GFX task. */
#include "p2180_lcd.h"

#include <stdio.h>
#include <string.h>

#include "cy_pdl.h"
#include "FreeRTOS.h"
#include "task.h"

#define LCD_SCB         SCB10
#define SCK_PRT         GPIO_PRT16
#define SCK_PIN         0U
#define MOSI_PRT        GPIO_PRT16
#define MOSI_PIN        1U
#define CS_PRT          GPIO_PRT16
#define CS_PIN          5U
#define DC_PRT          GPIO_PRT16
#define DC_PIN          7U
#define RST_PRT         GPIO_PRT17
#define RST_PIN         5U
#define BL_PRT          GPIO_PRT17
#define BL_PIN          7U

#define DIV_TYPE        CY_SYSCLK_DIV_16_BIT
#define DIV_NUM         3U
#define GRP_OF(pclk)    ((en_clk_dst_t)((uint32_t)(pclk) & PERI_PCLK_GR_NUM_Msk))

static bool     s_ok;
static uint8_t  s_line[P2180_LCD_W * 2U];      /* one row, byte-swapped */

/* ------------------------------------------------------------------------ */
static inline void spi_wait(void)
{
    while (!Cy_SCB_SPI_IsTxComplete(LCD_SCB)) { }
    Cy_SCB_SPI_ClearRxFifo(LCD_SCB);            /* nothing is read back */
}

static void spi_send(const uint8_t *buf, uint32_t n)
{
    Cy_SCB_SPI_WriteArrayBlocking(LCD_SCB, (void *) buf, n);
}

static void cmd(uint8_t c, const uint8_t *data, uint32_t n)
{
    spi_wait();
    Cy_GPIO_Write(DC_PRT, DC_PIN, 0U);          /* command */
    Cy_GPIO_Write(CS_PRT, CS_PIN, 0U);
    spi_send(&c, 1U);
    spi_wait();
    if (n) {
        Cy_GPIO_Write(DC_PRT, DC_PIN, 1U);      /* parameters */
        spi_send(data, n);
        spi_wait();
    }
    Cy_GPIO_Write(CS_PRT, CS_PIN, 1U);
}

#define CMD(c, ...)  do { static const uint8_t d_[] = { __VA_ARGS__ }; \
                          cmd((c), d_, sizeof d_); } while (0)

static void set_window(int32_t x1, int32_t y1, int32_t x2, int32_t y2)
{
    const uint8_t ca[4] = { (uint8_t)(x1 >> 8), (uint8_t) x1, (uint8_t)(x2 >> 8), (uint8_t) x2 };
    const uint8_t ra[4] = { (uint8_t)(y1 >> 8), (uint8_t) y1, (uint8_t)(y2 >> 8), (uint8_t) y2 };
    cmd(0x2AU, ca, 4U);                          /* column address set */
    cmd(0x2BU, ra, 4U);                          /* row address set    */
}

/* Leaves CS low and DC high, ready for pixel data. */
static void begin_pixels(void)
{
    spi_wait();
    Cy_GPIO_Write(DC_PRT, DC_PIN, 0U);
    Cy_GPIO_Write(CS_PRT, CS_PIN, 0U);
    const uint8_t c = 0x2CU;                     /* memory write */
    spi_send(&c, 1U);
    spi_wait();
    Cy_GPIO_Write(DC_PRT, DC_PIN, 1U);
}

static void end_pixels(void)
{
    spi_wait();
    Cy_GPIO_Write(CS_PRT, CS_PIN, 1U);
}

/* ------------------------------------------------------------------------ */
static uint32_t clock_init(uint32_t *ovs_out)
{
    Cy_SysClk_PeriGroupSlaveInit(CY_MMIO_SCB10_PERI_NR, CY_MMIO_SCB10_GROUP_NR,
                                 CY_MMIO_SCB10_SLAVE_NR, CY_MMIO_SCB10_CLK_HF_NR);

    const en_clk_dst_t grp = GRP_OF(PCLK_SCB10_CLOCK_SCB_EN);
    Cy_SysClk_PeriPclkDisableDivider(grp, DIV_TYPE, DIV_NUM);
    Cy_SysClk_PeriPclkSetDivider(grp, DIV_TYPE, DIV_NUM, 0U);
    Cy_SysClk_PeriPclkEnableDivider(grp, DIV_TYPE, DIV_NUM);
    Cy_SysClk_PeriPclkAssignDivider(PCLK_SCB10_CLOCK_SCB_EN, DIV_TYPE, DIV_NUM);
    const uint32_t src = Cy_SysClk_PeriPclkGetFrequency(PCLK_SCB10_CLOCK_SCB_EN, DIV_TYPE, DIV_NUM);

    /* Fastest SCLK not above the target: SCLK = src / div / ovs. */
    uint32_t best = 0U, best_div = 1U, best_ovs = 16U;
    for (uint32_t ovs = 4U; ovs <= 16U; ovs++) {
        uint32_t div = (src + (P2180_LCD_SPI_HZ * ovs) - 1U) / (P2180_LCD_SPI_HZ * ovs);
        if (div < 1U) { div = 1U; }
        uint32_t hz = src / div / ovs;
        if ((hz <= P2180_LCD_SPI_HZ) && (hz > best)) { best = hz; best_div = div; best_ovs = ovs; }
    }
    Cy_SysClk_PeriPclkDisableDivider(grp, DIV_TYPE, DIV_NUM);
    Cy_SysClk_PeriPclkSetDivider(grp, DIV_TYPE, DIV_NUM, best_div - 1U);
    Cy_SysClk_PeriPclkEnableDivider(grp, DIV_TYPE, DIV_NUM);

    printf("[lcd] SCB10 clock %lu Hz / %lu, oversample %lu -> SPI %lu Hz\r\n",
           (unsigned long) src, (unsigned long) best_div, (unsigned long) best_ovs,
           (unsigned long) best);
    *ovs_out = best_ovs;
    return best;
}

bool p2180_lcd_init(void)
{
    /* Control pins first so the panel sees a clean reset. */
    Cy_GPIO_Pin_FastInit(CS_PRT,  CS_PIN,  CY_GPIO_DM_STRONG_IN_OFF, 1U, HSIOM_SEL_GPIO);
    Cy_GPIO_Pin_FastInit(DC_PRT,  DC_PIN,  CY_GPIO_DM_STRONG_IN_OFF, 1U, HSIOM_SEL_GPIO);
    Cy_GPIO_Pin_FastInit(RST_PRT, RST_PIN, CY_GPIO_DM_STRONG_IN_OFF, 1U, HSIOM_SEL_GPIO);
    Cy_GPIO_Pin_FastInit(BL_PRT,  BL_PIN,  CY_GPIO_DM_STRONG_IN_OFF, 0U, HSIOM_SEL_GPIO);
    /* Touch controller (XPT2046) chip select held high so it stays off the
     * shared SPI lines until the touch driver takes over. */
    Cy_GPIO_Pin_FastInit(GPIO_PRT16, 4U, CY_GPIO_DM_STRONG_IN_OFF, 1U, HSIOM_SEL_GPIO);

    uint32_t ovs = 16U;
    (void) clock_init(&ovs);

    cy_stc_scb_spi_config_t cfg;
    memset(&cfg, 0, sizeof cfg);
    cfg.spiMode              = CY_SCB_SPI_MASTER;
    cfg.subMode              = CY_SCB_SPI_MOTOROLA;
    cfg.sclkMode             = CY_SCB_SPI_CPHA0_CPOL0;
    cfg.parity               = CY_SCB_SPI_PARITY_NONE;
    cfg.oversample           = ovs;
    cfg.rxDataWidth          = 8UL;
    cfg.txDataWidth          = 8UL;
    cfg.enableMsbFirst       = true;
    cfg.enableMisoLateSample = true;
    cfg.ssPolarity           = CY_SCB_SPI_ACTIVE_LOW;
    cfg.rxFifoTriggerLevel   = 0UL;
    cfg.txFifoTriggerLevel   = 0UL;
    if (CY_SCB_SPI_SUCCESS != Cy_SCB_SPI_Init(LCD_SCB, &cfg, NULL)) {
        printf("[lcd] SPI init failed\r\n");
        return false;
    }
    Cy_SCB_SPI_Enable(LCD_SCB);
    Cy_GPIO_Pin_FastInit(SCK_PRT,  SCK_PIN,  CY_GPIO_DM_STRONG_IN_OFF, 0U, P16_0_SCB10_SPI_CLK);
    Cy_GPIO_Pin_FastInit(MOSI_PRT, MOSI_PIN, CY_GPIO_DM_STRONG_IN_OFF, 0U, P16_1_SCB10_SPI_MOSI);

    /* Hardware reset. */
    Cy_GPIO_Write(RST_PRT, RST_PIN, 0U);
    vTaskDelay(pdMS_TO_TICKS(20));
    Cy_GPIO_Write(RST_PRT, RST_PIN, 1U);
    vTaskDelay(pdMS_TO_TICKS(150));

    cmd(0x01U, NULL, 0U);                        /* software reset */
    vTaskDelay(pdMS_TO_TICKS(150));
    cmd(0x11U, NULL, 0U);                        /* sleep out      */
    vTaskDelay(pdMS_TO_TICKS(150));

    CMD(0xF0U, 0xC3U);                           /* unlock command set, part 1 */
    CMD(0xF0U, 0x96U);                           /* unlock command set, part 2 */
    CMD(0x36U, P2180_LCD_MADCTL);                /* rotation / colour order    */
    CMD(0x3AU, 0x55U);                           /* 16 bit per pixel (RGB565)  */
    CMD(0xB4U, 0x01U);                           /* 1-dot inversion            */
    CMD(0xB6U, 0x80U, 0x02U, 0x3BU);             /* display function control   */
    CMD(0xE8U, 0x40U, 0x8AU, 0x00U, 0x00U, 0x29U, 0x19U, 0xA5U, 0x33U); /* output timing */
    CMD(0xC1U, 0x06U);                           /* power control 2            */
    CMD(0xC2U, 0xA7U);                           /* power control 3            */
    CMD(0xC5U, 0x18U);                           /* VCOM                       */
    CMD(0xE0U, 0xF0U, 0x09U, 0x0BU, 0x06U, 0x04U, 0x15U, 0x2FU,
               0x54U, 0x42U, 0x3CU, 0x17U, 0x14U, 0x18U, 0x1BU);  /* gamma + */
    CMD(0xE1U, 0xE0U, 0x09U, 0x0BU, 0x06U, 0x04U, 0x03U, 0x2BU,
               0x43U, 0x42U, 0x3BU, 0x16U, 0x14U, 0x17U, 0x1BU);  /* gamma - */
    CMD(0xF0U, 0x3CU);                           /* lock command set, part 1   */
    CMD(0xF0U, 0x69U);                           /* lock command set, part 2   */
#if P2180_LCD_INVERT
    cmd(0x21U, NULL, 0U);                        /* inversion on  */
#else
    cmd(0x20U, NULL, 0U);                        /* inversion off */
#endif
    cmd(0x13U, NULL, 0U);                        /* normal display mode */
    cmd(0x29U, NULL, 0U);                        /* display on  */
    vTaskDelay(pdMS_TO_TICKS(20));

    s_ok = true;
    p2180_lcd_backlight(true);
    /* Colour check: red, green, blue, then black. If red and blue come out
     * swapped, toggle bit 0x08 in P2180_LCD_MADCTL. */
    static const uint16_t k_test[3] = { 0xF800U, 0x07E0U, 0x001FU };
    for (uint32_t i = 0U; i < 3U; i++) {
        p2180_lcd_fill(k_test[i]);
        vTaskDelay(pdMS_TO_TICKS(400));
    }
    p2180_lcd_fill(0x0000U);
    printf("[lcd] ST7796S ready, %ux%u, MADCTL 0x%02X\r\n",
           (unsigned) P2180_LCD_W, (unsigned) P2180_LCD_H, (unsigned) P2180_LCD_MADCTL);
    return true;
}

void p2180_lcd_backlight(bool on)
{
    Cy_GPIO_Write(BL_PRT, BL_PIN, on ? 1U : 0U);
}

void p2180_lcd_fill(uint16_t rgb565)
{
    if (!s_ok) { return; }
    for (uint32_t i = 0U; i < P2180_LCD_W; i++) {
        s_line[2U * i]      = (uint8_t)(rgb565 >> 8);
        s_line[2U * i + 1U] = (uint8_t) rgb565;
    }
    set_window(0, 0, (int32_t) P2180_LCD_W - 1, (int32_t) P2180_LCD_H - 1);
    begin_pixels();
    for (uint32_t y = 0U; y < P2180_LCD_H; y++) {
        spi_send(s_line, sizeof s_line);
    }
    end_pixels();
}

void p2180_lcd_rect(int32_t x, int32_t y, int32_t w, int32_t h, uint16_t rgb565)
{
    if (!s_ok || (w <= 0) || (h <= 0)) { return; }
    if (x < 0) { w += x; x = 0; }
    if (y < 0) { h += y; y = 0; }
    if (x + w > (int32_t) P2180_LCD_W) { w = (int32_t) P2180_LCD_W - x; }
    if (y + h > (int32_t) P2180_LCD_H) { h = (int32_t) P2180_LCD_H - y; }
    if ((w <= 0) || (h <= 0)) { return; }
    for (int32_t i = 0; i < w; i++) {
        s_line[2 * i]     = (uint8_t)(rgb565 >> 8);
        s_line[2 * i + 1] = (uint8_t) rgb565;
    }
    set_window(x, y, x + w - 1, y + h - 1);
    begin_pixels();
    for (int32_t r = 0; r < h; r++) {
        spi_send(s_line, (uint32_t) w * 2U);
    }
    end_pixels();
}

void p2180_lcd_flush(int32_t x1, int32_t y1, int32_t x2, int32_t y2,
                     const uint8_t *px, uint32_t stride)
{
    if (!s_ok) { return; }
    if (x1 < 0) { x1 = 0; }
    if (y1 < 0) { y1 = 0; }
    if (x2 > (int32_t) P2180_LCD_W - 1) { x2 = (int32_t) P2180_LCD_W - 1; }
    if (y2 > (int32_t) P2180_LCD_H - 1) { y2 = (int32_t) P2180_LCD_H - 1; }
    if ((x2 < x1) || (y2 < y1)) { return; }

    const uint32_t w = (uint32_t)(x2 - x1 + 1);
    set_window(x1, y1, x2, y2);
    begin_pixels();
    for (int32_t y = y1; y <= y2; y++) {
        const uint8_t *src = px + ((uint32_t) y * stride) + ((uint32_t) x1 * 2U);
        /* LVGL keeps RGB565 little-endian; the panel wants the high byte
         * first. Swap into the line buffer (the frame buffer stays intact).
         * spi_send returns once the previous row is in the FIFO, so the
         * line buffer is free to reuse. */
        for (uint32_t i = 0U; i < w; i++) {
            s_line[2U * i]      = src[2U * i + 1U];
            s_line[2U * i + 1U] = src[2U * i];
        }
        spi_send(s_line, w * 2U);
    }
    end_pixels();
}
