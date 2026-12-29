/* Paradox 2180 - XPT2046 resistive touch on the 4.0" SPI LCD.
 *
 *   Touch pin      J14 / MCU
 *   T_CLK          P16_0 (D3)  shared with the LCD's SCK
 *   T_DIN          P16_1 (D2)  shared with the LCD's SDI
 *   T_DO           P16_2 (D5)
 *   T_CS           P16_4 (D7)   (P17_2 is damaged on this board)
 *   T_IRQ          not connected (pressure is measured instead)
 *
 * The touch chip is read by bit-banging the shared pins between LCD
 * transfers (XPT2046 runs at <= 2.5 MHz, the LCD much faster). Both run in
 * the GFX task, so they never overlap.
 *
 * Calibration: build once with P2180_TOUCH_CAL=1. Three crosses appear at
 * boot; tap each. The terminal prints six #define lines: paste them below
 * and build with P2180_TOUCH_CAL=0. */
#ifndef P2180_TOUCH_H
#define P2180_TOUCH_H

#include <stdbool.h>
#include <stdint.h>

#ifndef P2180_TOUCH_CAL
#define P2180_TOUCH_CAL     1
#endif

/* screen_x = XA*raw_x + XB*raw_y + XC ; screen_y = YA*raw_x + YB*raw_y + YC
 * Rough defaults until calibrated; replace with the printed values. */
#ifndef P2180_TOUCH_XA
#define P2180_TOUCH_XA      0.0f
#define P2180_TOUCH_XB      0.1297f
#define P2180_TOUCH_XC      -25.9f
#define P2180_TOUCH_YA      0.0865f
#define P2180_TOUCH_YB      0.0f
#define P2180_TOUCH_YC      -17.3f
#endif

/* Pressure needed to count as a touch (higher = firmer press). */
#ifndef P2180_TOUCH_Z_MIN
#define P2180_TOUCH_Z_MIN   350
#endif

/* Set up the pins, run calibration if enabled, and register the LVGL
 * pointer input. Call after lv_port_disp_init(). */
void p2180_touch_init(void);

/* Raw read: true while pressed. */
bool p2180_touch_raw(uint16_t *rx, uint16_t *ry, uint16_t *z);

#endif
