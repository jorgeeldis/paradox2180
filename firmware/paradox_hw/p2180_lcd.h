/* Paradox 2180 - 4.0" 480x320 SPI LCD (ST7796S) on J14.
 *
 *   LCD pin        J14 / MCU
 *   SCK            P16_0 (D3)   SCB10 SPI clock
 *   SDI (MOSI)     P16_1 (D2)   SCB10 SPI MOSI
 *   CS             P16_5 (D6)   GPIO
 *   DC/RS          P16_7 (D8)   GPIO
 *   RESET          P17_5 (D0)   GPIO
 *   LED            P17_7 (D1)   GPIO, high = on
 *   SDO, touch     not connected yet
 *
 * Enabled with DEFINES+=P2180_SPI_LCD=1 (common.mk). */
#ifndef P2180_LCD_DRV_H
#define P2180_LCD_DRV_H

#include <stdbool.h>
#include <stdint.h>

#ifndef P2180_SPI_LCD
#define P2180_SPI_LCD       0
#endif

#define P2180_LCD_W         480U
#define P2180_LCD_H         320U

/* SPI clock target. The ST7796S datasheet asks for <= 15 MHz on writes but
 * most modules run far faster; raise it once the picture is stable. */
#ifndef P2180_LCD_SPI_HZ
#define P2180_LCD_SPI_HZ    20000000UL
#endif

/* Memory access control (rotation). 0x28 = landscape, BGR panel.
 * Mirrored or upside down: try 0xE8. Red and blue swapped: toggle 0x08. */
#ifndef P2180_LCD_MADCTL
#define P2180_LCD_MADCTL    0x28U
#endif

/* 1 if the colours look like a photo negative (some IPS modules). */
#ifndef P2180_LCD_INVERT
#define P2180_LCD_INVERT    0
#endif

bool p2180_lcd_init(void);
void p2180_lcd_backlight(bool on);
/* Send a rectangle (inclusive coords) of RGB565 pixels stored little-endian,
 * as LVGL renders them. stride = bytes per row in the source buffer. */
void p2180_lcd_flush(int32_t x1, int32_t y1, int32_t x2, int32_t y2,
                     const uint8_t *px, uint32_t stride);
/* Fill the whole panel with one RGB565 colour (boot test). */
void p2180_lcd_fill(uint16_t rgb565);
/* Fill a rectangle with one RGB565 colour (calibration targets). */
void p2180_lcd_rect(int32_t x, int32_t y, int32_t w, int32_t h, uint16_t rgb565);

#endif
