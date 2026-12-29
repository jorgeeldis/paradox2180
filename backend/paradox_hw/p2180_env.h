/**
 * Paradox 2180 - climate sensors on the kit's 1.8 V sensor bus (SCB0, P8_0/P8_1):
 *   - Sensirion SHT40 (0x44): temperature and relative humidity
 *   - Infineon XENSIV DPS368 (0x77): barometric pressure
 *
 * A low-priority task samples both once per second. The GUI picks up the
 * newest sample with p2180_env_get() and feeds ui_env_update().
 *
 * p2180_sbus_* is the shared, mutex-protected access to that bus, so the IMU
 * (anti-theft / fall detection) can use it later from another task.
 */
#ifndef P2180_ENV_H
#define P2180_ENV_H

#include <stdbool.h>
#include <stdint.h>

typedef struct {
    float    temp_c;
    float    hum_pct;
    float    press_hpa;
    bool     has_th;        /* SHT40 answered  */
    bool     has_p;         /* DPS368 answered */
    uint32_t seq;           /* increments with every new sample */
} p2180_env_t;

/** Start the sensor bus and the climate task. Call once (GUI task). */
void p2180_env_init(void);

/** Copy the newest sample. Returns true if it is newer than *last_seq. */
bool p2180_env_get(p2180_env_t *out, uint32_t *last_seq);

/* ---- shared sensor bus ---------------------------------------------------- */
bool p2180_sbus_write(uint8_t addr, const uint8_t *data, uint32_t len);
bool p2180_sbus_read(uint8_t addr, uint8_t *data, uint32_t len);
/** Write one register address, then read len bytes (repeated start). */
bool p2180_sbus_read_reg(uint8_t addr, uint8_t reg, uint8_t *data, uint32_t len);

#endif /* P2180_ENV_H */
