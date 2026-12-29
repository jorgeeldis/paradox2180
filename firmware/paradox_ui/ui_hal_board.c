/**
 * Paradox 2180 - board side of the UI.
 *
 * Real: buttons, status LEDs, flashlight (paradox_hw/p2180_io.c), the USB
 * camera (p2180_camera.c), the climate sensors (p2180_env.c), the IMU
 * models (p2180_motion.c), breadcrumb navigation (p2180_nav.c), the speaker
 * (p2180_audio.c) and the Bluetooth link to a phone or PC (p2180_link.c).
 * Everything else still prints to the debug UART until its driver exists.
 *
 * board_ui_start() replaces lv_demo_music() in the Infineon GFX task.
 */
#include <stdio.h>
#include <string.h>
#include "lvgl.h"
#include "ui.h"
#include "ui_hal.h"
#include "p2180_io.h"
#include "p2180_camera.h"
#include "p2180_env.h"
#include "p2180_motion.h"
#include "p2180_audio.h"
#include "p2180_voice.h"
#include "p2180_nav.h"
#include "p2180_link.h"
#include "p2180_photo.h"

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
#ifndef P2180_USE_VOICE
#define P2180_USE_VOICE   1     /* PDM mic + DEEPCRAFT voice command model */
#endif

#ifndef P2180_USE_LINK
#define P2180_USE_LINK    1     /* Bluetooth link to a phone or PC */
#endif

#if P2180_USE_MOTION && !P2180_USE_ENV
#error "P2180_USE_MOTION needs P2180_USE_ENV: the IMU is on the climate sensors' bus"
#endif
#ifndef P2180_CAM_SHOW_VIDEO
#define P2180_CAM_SHOW_VIDEO 1  /* 0: keep streaming but don't draw frames (flicker test) */
#endif

#define LOG(...)  printf("[hal] " __VA_ARGS__), printf("\r\n")

/* ---- light and indicators (real) --------------------------------------- */
static bool s_light_on;
void ui_hal_flash_set(uint8_t pct)          { s_light_on = pct != 0U; p2180_io_flash_level(pct); }
void ui_hal_flash_mode(ui_flash_mode_t m)   { p2180_io_flash_mode(m); }
void ui_hal_flash_auto(bool en)             { LOG("flash auto %d (needs a light sensor)", en); }
void ui_hal_ring_color(uint32_t rgb)        { p2180_io_ring_color(rgb); }
void ui_hal_leds(ui_led_state_t s)
{
    /* The LED state is also the device's state: the phone gets every change. */
    static const char *const NAME[] = { "ok", "listen", "hazard", "warn", "danger", "armed", "alarm", "sos" };
    static ui_led_state_t last = UI_LED_OK;
    p2180_io_leds(s);
    if (s != last && s != UI_LED_LISTEN) { last = s; p2180_link_send("{\"t\":\"state\",\"s\":\"%s\"}", NAME[s]); }
}
void ui_hal_backlight(uint8_t pct)          { LOG("backlight %u%%", pct); }
/* ---- sound -------------------------------------------------------------- */
void ui_hal_volume(uint8_t pct)             { p2180_audio_volume(pct); }
void ui_hal_alarm(bool on)                  { p2180_io_alarm(on); p2180_audio_alarm(on); LOG("alarm %d", on); }
void ui_hal_sound(ui_sound_t s)             { p2180_audio_sfx((syn_sfx_t)s); }
/* ---- camera and AI ------------------------------------------------------ */
void ui_hal_scan(bool run)                  { p2180_cam_stream(run); LOG("camera %d", run); }
static const uint8_t *s_pic;                                       /* the frame on the screen */
static uint16_t s_pic_w, s_pic_h;
int  ui_hal_photo_send(const char *shapes, const char *when)
{
    return s_pic ? p2180_photo_send((const uint16_t *)(const void *)s_pic, s_pic_w, s_pic_h, shapes, when) : -2;
}
void ui_hal_voice_start(void)               { LOG("voice listen"); }             /* TODO DEEPCRAFT voice */
/* ---- safety --------------------------------------------------------------- */
void ui_hal_guard_arm(bool armed)           { p2180_motion_guard(armed); LOG("guard %d", armed); }
void ui_hal_sos_send(bool active)           { p2180_io_sos(active); p2180_audio_sos(active); LOG("sos %d", active);
                                              p2180_link_send("{\"t\":\"sos\",\"on\":%d}", active); }
/* ---- journal, nav, music, link -------------------------------------- */
void ui_hal_voice_memo(bool rec)            { LOG("memo %d", rec); }
static bool send_note(uint8_t i)
{
    static char esc[512];
    uint16_t id, secs; const char *text, *when; bool voice;
    if (!ui_journal_get(i, &id, &text, &when, &voice, &secs)) return true;
    p2180_link_escape(esc, sizeof esc, text);
    return p2180_link_send("{\"t\":\"note\",\"id\":%u,\"when\":\"%s\",\"voice\":%d,\"secs\":%u,\"text\":\"%s\"}",
                           id, when, voice, secs, esc);
}
void ui_hal_journal_saved(const char *t, bool v, uint16_t s)
{
    LOG("journal %s voice=%d %us", t, v, s);
    (void)send_note((uint8_t)(ui_journal_count() - 1U));
}
void ui_hal_nav_record(bool rec)            { if (rec) p2180_nav_begin(); LOG("nav record %d", rec); }
void ui_hal_nav_calibrate(void)             { p2180_nav_calibrate(); }
void ui_hal_nav_set_north(void)             { p2180_nav_set_north(); }
void ui_hal_nav_position(float x, float y, float h, uint32_t st, int16_t fl, ui_nav_mode_t m)
{
    p2180_link_send("{\"t\":\"nav\",\"x\":%.1f,\"y\":%.1f,\"h\":%d,\"steps\":%lu,\"fl\":%d,\"m\":%d}",
                    (double)x, (double)y, (int)h, (unsigned long)st, fl, (int)m);
}
void ui_hal_music(ui_music_cmd_t c, uint8_t i) { p2180_audio_music((syn_music_cmd_t)c, i); }
void ui_hal_radio(bool wifi, bool bt)       { (void)wifi; p2180_link_enable(bt); LOG("bluetooth %d", bt); }
static uint8_t s_sync_i = 0xFFU;                                     /* next journal entry to send */
void ui_hal_sync(void)                      { s_sync_i = 0U; }

/* ---- glue -------------------------------------------------------------- */
/* Until the RTC is set, the clock starts at the time the firmware was compiled. */
static uint32_t t0_min;

static void clock_cb(lv_timer_t *t)
{
    (void)t;
    uint32_t m = t0_min + lv_tick_get() / 60000u;
    ui_set_time((uint8_t)((m / 60u) % 24u), (uint8_t)(m % 60u));
}

/* Newest camera frame -> Camera screen. No new frame is taken while a picture
 * is on the screen, because the driver would overwrite it. */
static void camera_cb(lv_timer_t *t)
{
    (void)t;
    if (!ui_scan_live()) return;
    if (p2180_cam_take_frame(&s_pic, &s_pic_w, &s_pic_h) && P2180_CAM_SHOW_VIDEO) ui_scan_frame(s_pic, s_pic_w, s_pic_h);
}

/* Newest climate sample -> Climate screen, hub and alerts. */
static void env_cb(lv_timer_t *t)
{
    (void)t;
    static uint32_t seq;
    p2180_env_t e;
    if (!p2180_env_get(&e, &seq) || !e.has_th) return;
    ui_env_update(e.temp_c, e.hum_pct, e.has_p ? e.press_hpa : 0.0f);
    if (seq % 2U == 0U)
        p2180_link_send("{\"t\":\"env\",\"c\":%.1f,\"rh\":%.0f,\"hpa\":%.1f}",
                        (double)e.temp_c, (double)e.hum_pct, e.has_p ? (double)e.press_hpa : 0.0);
}

/* Anti-theft model events from the motion task. */
static void motion_cb(lv_timer_t *t)
{
    (void)t;
    p2180_motion_evt_t e;
    while (p2180_motion_event_get(&e)) {
        if (e == P2180_MOTION_FALL)        ui_fall_detected();
        else if (e == P2180_MOTION_PICKUP) ui_guard_pickup();
        else                               ui_guard_bump();
    }
}

/* Steps, floors and compass from the motion task. */
static void nav_cb(lv_timer_t *t)
{
    (void)t;
    p2180_nav_evt_t e;
    while (p2180_nav_event_get(&e)) {
        for (int8_t i = 0; i < e.steps; i++) ui_nav_step(e.heading, 0);
        if (e.floors) ui_nav_floor(e.floors);
    }
    p2180_nav_state_t s;
    p2180_nav_state(&s);
    ui_compass_t c = !s.compass ? UI_CMP_NONE
                   : s.cal == NAV_CAL_RUNNING ? UI_CMP_RUNNING
                   : s.cal == NAV_CAL_OK ? UI_CMP_OK
                   : s.cal == NAV_CAL_NONE ? UI_CMP_UNCAL : UI_CMP_FAIL;
    ui_nav_compass(c, s.cal_pct, s.heading);
}

/* Bluetooth link: connection state, journal sync and commands from the phone. */
static void link_cb(lv_timer_t *t)
{
    (void)t;
    static bool was;
    p2180_link_state_t s;
    p2180_link_state(&s);
    ui_set_phone(s.connected, s.trusted, s.code);
    if (s.trusted && !was) s_sync_i = 0U;                           /* new phone: send the journal */
    was = s.trusted;
    if (!s.trusted) s_sync_i = 0xFFU;
    if (s_sync_i != 0xFFU) {
        if (s_sync_i >= ui_journal_count()) { s_sync_i = 0xFFU; p2180_link_send("{\"t\":\"synced\"}"); }
        else if (p2180_link_free() > 700U && send_note(s_sync_i)) s_sync_i++;
    }

    int pct;
    if (p2180_photo_poll(s.trusted, lv_tick_get(), &pct)) ui_photo_progress(pct);

    char c[200];
    unsigned h, m;
    while (p2180_link_cmd_get(c, sizeof c)) {
        if (sscanf(c, "time %u %u", &h, &m) == 2 && h < 24U && m < 60U) {
            t0_min = (h * 60u + m + 1440u - (lv_tick_get() / 60000u) % 1440u) % 1440u;
            clock_cb(NULL);
        } else if (strcmp(c, "sync") == 0) s_sync_i = 0U;
        else if (sscanf(c, "got %u", &h) == 1) p2180_photo_got(h);
        else if (strncmp(c, "note ", 5) == 0 && c[5]) ui_journal_add(c + 5);
    }
}

/* Voice commands from the keyword model task. */
static void voice_cb(lv_timer_t *t)
{
    (void)t;
#if P2180_USE_VOICE
    p2180_vc_t c;
    while (p2180_voice_event_get(&c)) {
        switch (c) {
        case P2180_VC_PARADOX:       ui_voice_wake();                    break;
        case P2180_VC_SOS:           ui_voice_sos();                     break;
        /* The model has no "off" word: the same command switches the light on and off. */
        case P2180_VC_FLASHLIGHT_ON: ui_voice_command(s_light_on ? "flashlight off" : "flashlight on"); break;
        case P2180_VC_TAKE_PICTURE:  ui_voice_command("take a picture"); break;
        case P2180_VC_SCAN:          ui_voice_command("scan");           break;
        case P2180_VC_LOCK_DEVICE:   ui_voice_command("lock device");    break;
        case P2180_VC_MUSIC:         ui_voice_command("music");          break;
        case P2180_VC_WEATHER:       ui_voice_command("weather");        break;
        default:                                                          break;
        }
    }
#endif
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

    printf("[p2180] board_ui_start: io=%d camera=%d env=%d motion=%d audio=%d voice=%d link=%d\r\n",
           P2180_USE_IO, P2180_USE_CAMERA, P2180_USE_ENV, P2180_USE_MOTION, P2180_USE_AUDIO, P2180_USE_VOICE, P2180_USE_LINK);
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
#if P2180_USE_VOICE
    p2180_voice_init();
#endif
#if P2180_USE_LINK
    p2180_link_init();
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
#if P2180_USE_MOTION
    lv_timer_create(nav_cb, 100, NULL);
#endif
#if P2180_USE_LINK
    lv_timer_create(link_cb, 100, NULL);
#endif
    lv_timer_create(voice_cb, 50, NULL);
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
