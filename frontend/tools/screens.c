/**
 * Paradox 2180 - headless screenshot tool
 *
 * Renders every screen and overlay of the UI to .bmp files (800x480) without
 * a window, using the simulator's fake data. Handy for the Hackster write-up.
 *
 *   paradox_screens [output_folder]      (default: ./screenshots)
 */
#include <stdio.h>
#include <string.h>
#include <sys/stat.h>
#include "lvgl.h"
#include "../ui/ui_internal.h"
#include "../sim/sim_data.h"

#ifdef _WIN32
#include <direct.h>
#define MKDIR(p) _mkdir(p)
#else
#define MKDIR(p) mkdir(p, 0755)
#endif

#define W 800
#define H 480

static uint16_t fb[W * H];
static uint16_t draw_buf[W * H];
static uint32_t now_ms;
static const char *out_dir = "screenshots";

/* ---------- virtual display, clock and touch ---------- */
static uint32_t tick_cb(void) { return now_ms; }

static void flush_cb(lv_display_t *d, const lv_area_t *a, uint8_t *px)
{
    int32_t w = lv_area_get_width(a);
    for (int32_t y = a->y1; y <= a->y2; y++)
        memcpy(&fb[y * W + a->x1], px + (size_t)(y - a->y1) * w * 2, (size_t)w * 2);
    lv_display_flush_ready(d);
}

static lv_point_t touch_pt;
static bool touch_down;

static void touch_cb(lv_indev_t *i, lv_indev_data_t *data)
{
    (void)i;
    data->point = touch_pt;
    data->state = touch_down ? LV_INDEV_STATE_PRESSED : LV_INDEV_STATE_RELEASED;
}

static void run(uint32_t ms)
{
    for (uint32_t t = 0; t < ms; t += 10) {
        now_ms += 10;
        lv_timer_handler();
    }
}

static void tap(int32_t x, int32_t y)
{
    touch_pt.x = x; touch_pt.y = y;
    touch_down = true;  run(80);
    touch_down = false; run(150);
}

/* ---------- BMP writer (24-bit) ---------- */
static void put32(FILE *f, uint32_t v) { fputc(v & 255, f); fputc((v >> 8) & 255, f); fputc((v >> 16) & 255, f); fputc(v >> 24, f); }
static void put16(FILE *f, uint16_t v) { fputc(v & 255, f); fputc(v >> 8, f); }

static void shot(const char *name)
{
    lv_refr_now(NULL);
    char path[256];
    snprintf(path, sizeof path, "%s/%s.bmp", out_dir, name);
    FILE *f = fopen(path, "wb");
    if (!f) { perror(path); return; }
    uint32_t row = W * 3, size = 54 + row * H;
    fputc('B', f); fputc('M', f); put32(f, size); put32(f, 0); put32(f, 54);
    put32(f, 40); put32(f, W); put32(f, H); put16(f, 1); put16(f, 24);
    put32(f, 0); put32(f, row * H); put32(f, 2835); put32(f, 2835); put32(f, 0); put32(f, 0);
    for (int y = H - 1; y >= 0; y--)
        for (int x = 0; x < W; x++) {
            uint16_t c = fb[y * W + x];
            uint8_t r = (uint8_t)(((c >> 11) & 31) * 255 / 31), g = (uint8_t)(((c >> 5) & 63) * 255 / 63), b = (uint8_t)((c & 31) * 255 / 31);
            fputc(b, f); fputc(g, f); fputc(r, f);
        }
    fclose(f);
    printf("saved %s\n", path);
}

/* ---------- tour ---------- */
int main(int argc, char **argv)
{
    if (argc > 1) out_dir = argv[1];
    MKDIR(out_dir);

    lv_init();
    lv_tick_set_cb(tick_cb);
    lv_display_t *d = lv_display_create(W, H);
    lv_display_set_color_format(d, LV_COLOR_FORMAT_RGB565);
    lv_display_set_buffers(d, draw_buf, NULL, sizeof draw_buf, LV_DISPLAY_RENDER_MODE_FULL);
    lv_display_set_flush_cb(d, flush_cb);
    lv_indev_t *in = lv_indev_create();
    lv_indev_set_type(in, LV_INDEV_TYPE_POINTER);
    lv_indev_set_read_cb(in, touch_cb);

    ui_init();
    sim_data_init();
    run(3000);
    shot("01_hub");

    ui_go(SCR_SCAN);         run(4000);  shot("02_scan");
    sim_hazard_burst();      run(300);   shot("03_scan_hazard");
    ui_button_pressed(UI_BTN_W); run(3000);

    ui_go(SCR_LIGHT); ui_button_pressed(UI_BTN_G); run(500); shot("04_flashlight");
    ui_button_pressed(UI_BTN_G);

    ui_go(SCR_GUARD);        run(300);   shot("05_guard");
    ui_guard_set(true); ui_ov_armed(); run(800); shot("06_guard_armed");
    ui_guard_bump();
    ui_guard_pickup();       run(6000);  shot("07_guard_pickup");
    run(10000);                          shot("08_guard_alarm");
    ui_overlay_close(); ui_guard_set(false); run(300);

    ui_go(SCR_JOURNAL);
    scr_journal_add_text("Toxic runoff near the 7th street tunnel. Avoid after dark.");
    scr_journal_add_voice(14);
    scr_journal_add_text("Power is back on in the market district.");
    run(2500);                           shot("09_journal");
    ui_ov_editor();          run(300);   shot("10_journal_note");
    ui_overlay_close();
    ui_ov_recorder();        run(7000);  shot("11_journal_memo");
    ui_overlay_close();

    ui_go(SCR_CLIMATE);      run(20000); shot("12_climate");
    sim_heat_spike();        run(5000);  shot("13_climate_alert");
    run(3000);                           shot("14_climate_danger");
    ui_overlay_close();      run(30000); ui_overlay_close();

    ui_go(SCR_MUSIC); sim_music_cmd(UI_MUSIC_PLAY, 0); run(47000); shot("15_music");
    sim_music_cmd(UI_MUSIC_PAUSE, 0);

    ui_go(SCR_NAV); run(300);
    tap(472 + 16 + 68, UI_BODY_Y + 16 + 360 - 14 - 29);   /* RECORD */
    run(60000);                          shot("16_nav_record");
    tap(472 + 16 + 312 - 28 - 68, UI_BODY_Y + 16 + 360 - 14 - 29);  /* GUIDE BACK */
    run(8000);                           shot("17_nav_guide");

    ui_go(SCR_CHESS); run(300);
    {   /* a few opening moves by tapping the board: e4 e5 Nf3 Nc6 Bc4, then select a piece */
        static const char *moves[] = { "e2", "e4", "e7", "e5", "g1", "f3", "b8", "c6", "f1", "c4", "g8", "f6", "f3" };
        for (size_t i = 0; i < sizeof moves / sizeof *moves; i++) {
            int c = moves[i][0] - 'a', r = '8' - moves[i][1];
            tap(16 + c * 46 + 23, UI_BODY_Y + 10 + r * 46 + 23);
        }
    }
    run(300);                            shot("18_chess");
    /* new game against the AI (normal): play e4 and let Paradox answer */
    tap(686, 423);                       /* NEW GAME */
    tap(593, 349); tap(593, 349);        /* MODE -> VS AI (NORMAL) */
    tap(16 + 4 * 46 + 23, UI_BODY_Y + 10 + 6 * 46 + 23);   /* e2 */
    tap(16 + 4 * 46 + 23, UI_BODY_Y + 10 + 4 * 46 + 23);   /* e4 */
    run(40);                             shot("18b_chess_ai_thinking");
    run(1000);                           shot("18c_chess_ai_moved");

    ui_go(SCR_SETTINGS);     run(300);   shot("19_settings");

    ui_go(SCR_HUB); run(300);
    ui_button_pressed(UI_BTN_B); run(800);  shot("20_voice_listening");
    run(1200);                           shot("21_voice_result");
    run(2000);

    ui_fall_detected();      run(4000);  shot("22_fall_countdown");
    run(7000);                           shot("23_sos_active");
    return 0;
}
