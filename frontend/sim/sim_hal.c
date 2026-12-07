/* Paradox 2180 simulator - ui_hal.h implemented with console logs.
 * On the board, backend/ implements the same functions with real hardware. */
#include <stdio.h>
#include "../ui/ui_hal.h"
#include "sim_data.h"

#define LOG(...) do { printf("[hal] " __VA_ARGS__); printf("\n"); fflush(stdout); } while (0)

static const char *const LED_NAMES[] = { "ok", "listen", "hazard", "warn", "danger", "armed", "alarm", "sos" };
static const char *const FLASH_MODES[] = { "steady", "strobe", "sos" };

void ui_hal_flash_set(uint8_t pct)           { LOG("flashlight PWM %u%%", pct); }
void ui_hal_flash_mode(ui_flash_mode_t m)    { LOG("flashlight mode %s", FLASH_MODES[m]); }
void ui_hal_flash_auto(bool en)              { LOG("flashlight auto-on %s", en ? "on" : "off"); }
void ui_hal_leds(ui_led_state_t s)           { LOG("LEDs -> %s", LED_NAMES[s]); }
void ui_hal_backlight(uint8_t pct)           { LOG("backlight %u%%", pct); }
void ui_hal_volume(uint8_t pct)              { LOG("volume %u%%", pct); sim_audio_volume(pct); }
void ui_hal_alarm(bool on)                   { LOG("alarm siren %s", on ? "ON" : "off"); sim_audio_alarm(on); }
void ui_hal_sound(ui_sound_t s)               { sim_audio_sfx(s); }
void ui_hal_take_photo(void)                 { LOG("camera: photo saved"); }
void ui_hal_scan(bool running)               { LOG("vision model %s", running ? "running" : "stopped"); sim_scan_running(running); }
void ui_hal_voice_start(void)                { LOG("microphones: listening for a command"); sim_voice_listen(); }
void ui_hal_guard_arm(bool armed)            { LOG("anti-theft %s", armed ? "ARMED" : "disarmed"); }
void ui_hal_sos_send(bool active)            { LOG("SOS %s", active ? "ACTIVE: flashing Morse + phone alert" : "cancelled"); sim_audio_sos(active); }
void ui_hal_voice_memo(bool rec)             { LOG("voice memo %s", rec ? "recording" : "stopped"); }
void ui_hal_journal_saved(const char *t, bool voice, uint16_t s)
{
    if (voice) LOG("journal: voice memo %us", s);
    else LOG("journal: \"%s\"", t);
}
void ui_hal_nav_record(bool rec)             { LOG("breadcrumb tracking %s", rec ? "on" : "off"); sim_nav_recording(rec); }
void ui_hal_music(ui_music_cmd_t c, uint8_t i) { sim_music_cmd(c, i); }
void ui_hal_radio(bool wifi, bool bt)        { LOG("radio wifi=%d bt=%d", wifi, bt); }
void ui_hal_sync(void)                       { LOG("sync with phone/PC"); }
