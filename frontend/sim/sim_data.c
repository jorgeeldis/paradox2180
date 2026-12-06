/* Paradox 2180 simulator - fake data so every screen can be tried on a PC */
#include <math.h>
#include <time.h>
#include "lvgl.h"
#include "../ui/ui.h"
#include "sim_data.h"

/* ---------------- clock and battery ---------------- */
static void clock_tick(lv_timer_t *t)
{
    (void)t;
    time_t now = time(NULL);
    struct tm *lt = localtime(&now);
    ui_set_time((uint8_t)lt->tm_hour, (uint8_t)lt->tm_min);
}

static uint8_t batt = 87;
static void battery_tick(lv_timer_t *t)
{
    (void)t;
    if (batt > 5) batt--;
    ui_set_battery(batt, false);
}

/* ---------------- climate ---------------- */
static float env_t = 27.4f, env_h = 71.0f, env_p = 1009.6f, spike;

static float rnd(float a) { return ((float)lv_rand(0, 2000) / 1000.0f - 1.0f) * a; }

static void env_tick(lv_timer_t *t)
{
    (void)t;
    env_t += rnd(0.08f);
    env_h += rnd(0.4f);
    env_p += rnd(0.05f);
    if (spike > 0) spike -= 0.5f;
    /* heat spike: ramps up to +12 °C, holds, then fades back over ~36 s */
    float k = spike <= 0 ? 0 : (spike > 14 ? (18 - spike) / 4 : (spike > 6 ? 1.0f : spike / 6));
    ui_env_update(env_t + 12.0f * k, env_h - 18.0f * k, env_p);
}

void sim_heat_spike(void) { spike = 18.0f; }

/* ---------------- hazard scan ---------------- */
static bool scanning;
static uint32_t frame;

void sim_scan_running(bool on) { scanning = on; }

static void scan_tick(lv_timer_t *t)
{
    (void)t;
    if (!scanning) return;
    frame++;
    ui_det_t d[3];
    uint8_t n = 0;
    float k = (float)frame * 0.05f;
    if ((frame / 40) % 3 != 2)
        d[n++] = (ui_det_t){ UI_DET_TRASH, (uint8_t)(82 + (frame % 9)), (int16_t)(30 + 14 * sinf(k)), 150, 70, 62 };
    if ((frame / 60) % 2 == 0)
        d[n++] = (ui_det_t){ UI_DET_CONTAMINANT, (uint8_t)(71 + (frame % 13)), (int16_t)(130 + 10 * sinf(k * 0.7f)), 182, 96, 34 };
    if ((frame / 90) % 3 == 1)
        d[n++] = (ui_det_t){ UI_DET_HAZARD, (uint8_t)(76 + (frame % 17)), (int16_t)(236 + 8 * sinf(k * 1.3f)), 96, 58, 92 };
    ui_scan_detections(d, n, (uint16_t)(17 + frame % 5));
}

void sim_hazard_burst(void)
{
    ui_det_t d = { UI_DET_HAZARD, 94, 120, 80, 90, 110 };
    ui_scan_detections(&d, 1, 18);
}

/* ---------------- voice ---------------- */
static const char *const COMMANDS[] = {
    "flashlight on", "take a picture", "flashlight off", "start scan", "go home", "open journal",
};
static uint8_t cmd_i;

static void voice_answer(lv_timer_t *t)
{
    (void)t;
    ui_voice_command(COMMANDS[cmd_i]);
    cmd_i = (uint8_t)((cmd_i + 1) % (sizeof COMMANDS / sizeof *COMMANDS));
}

void sim_voice_listen(void)
{
    lv_timer_t *t = lv_timer_create(voice_answer, 1700, NULL);
    lv_timer_set_repeat_count(t, 1);
}

/* ---------------- breadcrumb steps ---------------- */
static bool walking;
static float heading = 20, sx, sy;
static uint32_t nsteps;

void sim_nav_recording(bool on)
{
    if (on && !walking && nsteps == 0) sx = sy = 0;
    walking = on;
}

static void step_tick(lv_timer_t *t)
{
    (void)t;
    if (!walking) return;
    float to_start = atan2f(-sx, -sy) * 57.2958f;
    if (to_start < 0) to_start += 360;
    /* wander while far from start, head back otherwise (good enough for a demo) */
    if (nsteps % 200 < 120) heading += rnd(18.0f);
    else heading = to_start + rnd(10.0f);
    while (heading < 0) heading += 360;
    while (heading >= 360) heading -= 360;
    sx += 0.7f * sinf(heading / 57.2958f);
    sy += 0.7f * cosf(heading / 57.2958f);
    nsteps++;
    ui_nav_step(heading, (int8_t)(nsteps % 60 == 30 ? 1 : 0));
}

/* ---------------- music ---------------- */
static const char *const TRACKS[] = { "Neon Rain", "Edge City Nights", "Static Bloom", "Low Orbit Lullaby", "Circuit Garden", "Midnight Relay" };
static const uint32_t LENS[] = { 214, 187, 243, 199, 228, 176 };
#define N_TRACKS (sizeof TRACKS / sizeof *TRACKS)
static uint8_t track;
static bool playing;
static uint32_t pos;

static void now_playing(void) { ui_music_now_playing(track, TRACKS[track], "Paradox Radio", LENS[track]); }

void sim_music_cmd(ui_music_cmd_t c, uint8_t idx)
{
    switch (c) {
    case UI_MUSIC_PLAY:  playing = true; break;
    case UI_MUSIC_PAUSE: playing = false; break;
    case UI_MUSIC_NEXT:  track = (uint8_t)((track + 1) % N_TRACKS); pos = 0; now_playing(); break;
    case UI_MUSIC_PREV:  track = (uint8_t)((track + N_TRACKS - 1) % N_TRACKS); pos = 0; now_playing(); break;
    case UI_MUSIC_SELECT: track = (uint8_t)(idx % N_TRACKS); pos = 0; playing = true; now_playing(); break;
    }
    ui_music_state(playing, pos);
}

static void music_tick(lv_timer_t *t)
{
    (void)t;
    if (!playing) return;
    if (++pos >= LENS[track]) sim_music_cmd(UI_MUSIC_NEXT, 0);
    ui_music_state(playing, pos);
}

/* ---------------- start ---------------- */
void sim_data_init(void)
{
    clock_tick(NULL);
    ui_set_battery(batt, false);
    ui_set_link(true, true);
    ui_music_set_playlist(TRACKS, N_TRACKS);
    now_playing();
    env_tick(NULL);

    lv_timer_create(clock_tick, 1000, NULL);
    lv_timer_create(battery_tick, 30000, NULL);
    lv_timer_create(env_tick, 1000, NULL);
    lv_timer_create(scan_tick, 120, NULL);
    lv_timer_create(step_tick, 450, NULL);
    lv_timer_create(music_tick, 1000, NULL);
}
