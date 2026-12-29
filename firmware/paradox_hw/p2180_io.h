/**
 * Paradox 2180 - buttons, status LEDs and flashlight on the CM55.
 *
 * Threads:
 *   - GUI task   : calls the setters below (through ui_hal_board.c) and drains
 *                  button events with p2180_io_button_get().
 *   - "P2180 IO" : own task (10 ms tick): scans the buttons, runs the LED
 *                  animations and the flashlight patterns.
 */
#ifndef P2180_IO_H
#define P2180_IO_H

#include <stdbool.h>
#include <stdint.h>
#include "ui.h"
#include "ui_hal.h"

/** Set up pins, SPI, PWM, the button queue and the IO task. Call once from
 *  the GUI task. */
void p2180_io_init(void);

/** Next button press, if any. GUI task only. */
bool p2180_io_button_get(ui_btn_t *out);

/* Flashlight: pct 0 = off. Mode applies while on. */
void p2180_io_flash_level(uint8_t pct);
void p2180_io_flash_mode(ui_flash_mode_t mode);
/** SOS overrides everything: Morse SOS at full power until cleared. */
void p2180_io_sos(bool active);

/* Status ring and button lights */
void p2180_io_leds(ui_led_state_t state);
/** Steady color while nothing else is going on, 0xRRGGBB. */
void p2180_io_ring_color(uint32_t rgb);
void p2180_io_alarm(bool on);

#endif /* P2180_IO_H */
