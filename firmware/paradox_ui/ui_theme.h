/* Paradox 2180 - colours, fonts and shared styles */
#ifndef PARADOX_UI_THEME_H
#define PARADOX_UI_THEME_H

#include "lvgl.h"

/* palette: matte black body, glow-green and cyan accents */
#define C_BG        lv_color_hex(0x070B11)
#define C_PANEL     lv_color_hex(0x111821)
#define C_PANEL2    lv_color_hex(0x18212C)
#define C_LINE      lv_color_hex(0x263445)
#define C_FG        lv_color_hex(0xE8EEF6)
#define C_MUTED     lv_color_hex(0x8798AC)
#define C_GLOW      lv_color_hex(0x5CF08A)   /* glow-in-the-dark green */
#define C_CYAN      lv_color_hex(0x4AA8FF)
#define C_AMBER     lv_color_hex(0xFFB347)
#define C_RED       lv_color_hex(0xFF5A5A)
#define C_VIOLET    lv_color_hex(0xA37BFF)
#define C_TEAL      lv_color_hex(0x2EE6C9)   /* music */
#define C_WHITE     lv_color_hex(0xFFFFFF)

/* button colours (match the illuminated buttons) */
#define C_BTN_R     lv_color_hex(0xFF4D4D)
#define C_BTN_G     lv_color_hex(0x3DDC76)
#define C_BTN_B     lv_color_hex(0x3D8BFF)
#define C_BTN_W     lv_color_hex(0xF4F7FF)

/* Physical panel. The UI is designed on an 800x480 grid (UI_W x UI_H) and
 * scaled at run time to the panel: 4.3" Waveshare 800x480 or 7" Waveshare (C)
 * 1024x600 (MTB_DISPLAY_WS7P0DSI_RPI on the board, UI_7INCH in the simulator). */
#if defined(P2180_SPI_LCD) && P2180_SPI_LCD
#define UI_PX_W     480         /* 4.0" ST7796S SPI LCD */
#define UI_PX_H     320
#elif defined(MTB_DISPLAY_WS7P0DSI_RPI) || defined(UI_7INCH)
#define UI_PX_W     1024
#define UI_PX_H     600
#else
#define UI_PX_W     800
#define UI_PX_H     480
#endif

/* fonts (enable these sizes in lv_conf.h) */
#if UI_PX_H == 320
/* Layout shrinks to 0.6 x 0.67 of the 800x480 grid; fonts follow it
 * (slightly larger than strict scale so they stay readable). */
#define F_SMALL     (&lv_font_montserrat_10)
#define F_BODY      (&lv_font_montserrat_12)
#define F_MED       (&lv_font_montserrat_14)
#define F_TITLE     (&lv_font_montserrat_16)
#define F_BIG       (&lv_font_montserrat_22)
#define F_HUGE      (&lv_font_montserrat_30)
#elif UI_PX_H == 600
#define F_SMALL     (&lv_font_montserrat_18)
#define F_BODY      (&lv_font_montserrat_20)
#define F_MED       (&lv_font_montserrat_24)
#define F_TITLE     (&lv_font_montserrat_30)
#define F_BIG       (&lv_font_montserrat_44)
#define F_HUGE      (&lv_font_montserrat_48)    /* largest built-in size */
#else
#define F_SMALL     (&lv_font_montserrat_14)
#define F_BODY      (&lv_font_montserrat_16)
#define F_MED       (&lv_font_montserrat_20)
#define F_TITLE     (&lv_font_montserrat_24)
#define F_BIG       (&lv_font_montserrat_36)
#define F_HUGE      (&lv_font_montserrat_48)
#endif

void ui_theme_init(lv_display_t *disp);

/* shared styles */
extern lv_style_t st_card;      /* dark panel with a thin border */
extern lv_style_t st_btn;       /* standard button               */
extern lv_style_t st_btn_pr;    /* pressed state                 */
extern lv_style_t st_tag;       /* small caps label              */

#endif
