/**
 * LVGL configuration for the Paradox 2180 PC simulator (LVGL v9.5).
 * Anything not set here uses LVGL's default from lv_conf_internal.h.
 *
 * On the board, Infineon's LVGL example has its own lv_conf.h:
 * enable the same LV_FONT_MONTSERRAT_* sizes there.
 */
#if 1
#ifndef LV_CONF_H
#define LV_CONF_H

#define LV_COLOR_DEPTH 16                 /* the 5" panel runs RGB565 */

/* use the C library for memory and strings (plenty of RAM on a PC) */
#define LV_USE_STDLIB_MALLOC  LV_STDLIB_CLIB
#define LV_USE_STDLIB_STRING  LV_STDLIB_CLIB
#define LV_USE_STDLIB_SPRINTF LV_STDLIB_CLIB

#define LV_DEF_REFR_PERIOD 16
#define LV_DPI_DEF 130

#define LV_USE_LOG 1
#define LV_LOG_LEVEL LV_LOG_LEVEL_WARN
#define LV_LOG_PRINTF 1

/* fonts used by ui_theme.h */
#define LV_FONT_MONTSERRAT_14 1
#define LV_FONT_MONTSERRAT_18 1   /* 7" panel */
#define LV_FONT_MONTSERRAT_16 1
#define LV_FONT_MONTSERRAT_20 1
#define LV_FONT_MONTSERRAT_24 1
#define LV_FONT_MONTSERRAT_30 1   /* 7" panel */
#define LV_FONT_MONTSERRAT_36 1
#define LV_FONT_MONTSERRAT_44 1   /* 7" panel */
#define LV_FONT_MONTSERRAT_48 1
#define LV_FONT_DEFAULT &lv_font_montserrat_16

/* the PC simulator window (CMake defines PARADOX_SIM_SDL for the sim target only) */
#ifdef PARADOX_SIM_SDL
#define LV_USE_SDL 1
#define LV_SDL_RENDER_MODE LV_DISPLAY_RENDER_MODE_DIRECT
#define LV_SDL_BUF_COUNT 1
#define LV_SDL_FULLSCREEN 0
#endif

/* nothing else needed: no demos or examples */
#define LV_BUILD_EXAMPLES 0
#define LV_BUILD_DEMOS 0

#endif /* LV_CONF_H */
#endif
