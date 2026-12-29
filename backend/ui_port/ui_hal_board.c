/**
 * Paradox 2180 - board side of the UI.
 *
 * Real: buttons, status LEDs, flashlight (paradox_hw/p2180_io.c), the USB
 * camera (p2180_camera.c), the climate sensors (p2180_env.c), the IMU
 * anti-theft model (p2180_motion.c) and the speaker (p2180_audio.c).
 * Everything else still prints to the debug UART until its driver exists.
 *
 * board_ui_start() replaces lv_demo_music() in the Infineon GFX task.
 */
#include <stdio.h>
#include "lvgl.h"
#include "ui.h"
#include "ui_hal.h"
#include "p2180_io.h"
#include "p2180_camera.h"
#include "p2180_env.h"
#include "p2180_motion.h"
#include "p2180_audio.h"

/* Bring-up switches: set to 0 to leave a subsystem out while debugging. */
#ifndef P2180_USE_IO
#define P2180_USE_IO      1     /* buttons, LEDs, flashlight */
#endif
#ifndef P2180_USE_CAMERA
#define P2180_USE_CAMERA  1     /* USB camera on J2 */
#endif
#ifndef P2180_USE_ENV
#define P2180_USE_ENV     1     /* SHT40 + DPS368 climate sensors */
#endif
#ifndef P2180_USE_MOTION
#define P2180_USE_MOTION  1     /* BMI270 + DEEPCRAFT anti-theft model (needs ENV: shared bus) */
#endif
#ifndef P2180_USE_AUDIO
#define P2180_USE_AUDIO   1     /* TLV320DAC3100 speaker on J8 (needs ENV: shared bus) */
#endif
#if P2180_USE_AUDIO && !P2180_USE_ENV
#error "P2180_USE_AUDIO needs P2180_USE_ENV: the speaker DAC is on the climate sensors' bus"
#endif
#if P2180_USE_MOTION && !P2180_USE_ENV
#error "P2180_USE_MOTION needs P2180_USE_ENV: the IMU is on the climate sensors' bus"
#endif
#ifndef P2180_CAM_SHOW_VIDEO
#define P2180_CAM_SHOW_VIDEO 1  /* 0: keep streaming but don't draw frames (flicker test) */
#endif

#define LOG(...)  printf("[hal] " __VA_ARGS__), printf("\r\n")

/* ---- light and indicators (real) --------------------------------------- */
void ui_hal_flash_set(uint8_t pct)          { p2180_io_flash_level(pct); }
void ui_hal_flash_mode(ui_flash_mode_t m)   { p2180_io_flash_mode(m); }
void ui_hal_flash_auto(bool en)             { LOG("flash auto %d (needs a light sensor)", en); }
void ui_hal_leds(ui_led_state_t s)          { p2180_io_leds(s); }
void ui_hal_backlight(uint8_t pct)          { LOG("backlight %u%%", pct); }
/* ---- sound -------------------------------------------------------------- */
void ui_hal_volume(uint8_t pct)             { p2180_audio_volume(pct); }
void ui_hal_alarm(bool on)                  { p2180_io_alarm(on); p2180_audio_alarm(on); LOG("alarm %d", on); }
void ui_hal_sound(ui_sound_t s)             { p2180_audio_sfx((syn_sfx_t)s); }
/* ---- camera and AI ------------------------------------------------------ */
void ui_hal_take_photo(void)                { LOG("photo"); }
void ui_hal_scan(bool run)                  { p2180_cam_stream(run); LOG("scan %d", run); }   /* TODO DEEPCRAFT model */
void ui_hal_voice_start(void)               { LOG("voice listen"); }             /* TODO DEEPCRAFT voice */
/* ---- safety --------------------------------------------------------------- */
void ui_hal_guard_arm(bool armed)           { p2180_motion_guard(armed); LOG("guard %d", armed); }
void ui_hal_sos_send(bool active)           { p2180_io_sos(active); p2180_audio_sos(active); LOG("sos %d", active); }   /* TODO phone alert */
/* ---- journal, nav, music, link -------------------------------------- */
void ui_hal_voice_memo(bool rec)            { LOG("memo %d", rec); }
void ui_hal_journal_saved(const char *t, bool v, uint16_t s) { LOG("journal %s voice=%d %us", t, v, s); }
void ui_hal_nav_record(bool rec)            { LOG("nav record %d", rec); }
void ui_hal_music(ui_music_cmd_t c, uint8_t i) { p2180_audio_music((syn_music_cmd_t)c, i); }
void ui_hal_radio(bool wifi, bool bt)       { LOG("radio wifi=%d bt=%d", wifi, bt); }
void ui_hal_sync(void)                      { LOG("sync"); }

/* ---- glue -------------------------------------------------------------- */
/* Until the RTC is set, the clock starts at the time the firmware was compiled. */
static uint32_t t0_min;

static void clock_cb(lv_timer_t *t)
{
    (void)t;
    uint32_t m = t0_min + lv_tick_get() / 60000u;
    ui_set_time((uint8_t)((m / 60u) % 24u), (uint8_t)(m % 60u));
}

/* Newest camera frame -> Hazard Scan screen (runs only while it is open). */
static void camera_cb(lv_timer_t *t)
{
    (void)t;
    const uint8_t *rgb;
    uint16_t w, h;
    if (p2180_cam_take_frame(&rgb, &w, &h) && P2180_CAM_SHOW_VIDEO) ui_scan_frame(rgb, w, h);
}

/* Newest climate sample -> Climate screen, hub and alerts. */
static void env_cb(lv_timer_t *t)
{
    (void)t;
    static uint32_t seq;
    p2180_env_t e;
    if (p2180_env_get(&e, &seq) && e.has_th) ui_env_update(e.temp_c, e.hum_pct, e.has_p ? e.press_hpa : 0.0f);
}

/* Anti-theft model events from the motion task. */
static void motion_cb(lv_timer_t *t)
{
    (void)t;
    p2180_motion_evt_t e;
    while (p2180_motion_event_get(&e)) {
        if (e == P2180_MOTION_PICKUP) ui_guard_pickup();
        else                          ui_guard_bump();
    }
}

/* Built-in songs: now-playing and progress for the Music screen. */
static void music_cb(lv_timer_t *t)
{
    (void)t;
    uint8_t i; bool pl; uint32_t pos;
    if (p2180_audio_music_status(&i, &pl, &pos))
        ui_music_now_playing(i, synth_song_title(i), synth_song_artist(), synth_song_seconds(i));
    ui_music_state(pl, pos);
}

/* Physical buttons arrive from the IO task through a queue. */
static void buttons_cb(lv_timer_t *t)
{
    (void)t;
    ui_btn_t b;
    while (p2180_io_button_get(&b)) ui_button_pressed(b);
}

void board_ui_start(void)
{
    const char *bt = __TIME__;                       /* "hh:mm:ss" */
    t0_min = (uint32_t)((bt[0] - '0') * 10 + (bt[1] - '0')) * 60u
           + (uint32_t)((bt[3] - '0') * 10 + (bt[4] - '0'));

    printf("[p2180] board_ui_start: io=%d camera=%d env=%d motion=%d audio=%d\r\n",
           P2180_USE_IO, P2180_USE_CAMERA, P2180_USE_ENV, P2180_USE_MOTION, P2180_USE_AUDIO);
#if P2180_USE_IO
    p2180_io_init();
#endif
#if P2180_USE_CAMERA
    p2180_cam_init();
#endif
#if P2180_USE_ENV
    p2180_env_init();
#endif
#if P2180_USE_MOTION
    p2180_motion_init();                             /* after env: shares its bus */
#endif
#if P2180_USE_AUDIO
    p2180_audio_init();                              /* after env: shares its bus */
#endif
    ui_init();                                       /* pushes initial LED/flash state */
    ui_set_battery(100, false);                      /* TODO real gauge */
    ui_set_link(false, false);
    clock_cb(NULL);
    lv_timer_create(clock_cb, 1000, NULL);
    lv_timer_create(buttons_cb, 20, NULL);
    lv_timer_create(camera_cb, 15, NULL);
    lv_timer_create(env_cb, 500, NULL);
    lv_timer_create(motion_cb, 50, NULL);
#if P2180_USE_AUDIO
    static const char *titles[16];
    uint8_t n = synth_song_count();
    for (uint8_t i = 0; i < n && i < 16; i++) titles[i] = synth_song_title(i);
    ui_music_set_playlist(titles, n);
    music_cb(NULL);
    lv_timer_create(music_cb, 500, NULL);
    ui_hal_sound(UI_SND_BOOT);
#endif
}
