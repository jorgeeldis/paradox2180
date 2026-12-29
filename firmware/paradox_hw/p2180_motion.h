/**
 * Paradox 2180 - motion: BMI270 IMU + DEEPCRAFT anti-theft and fall models.
 *
 * The IMU (BMI270, 0x68) shares the 1.8 V sensor bus with the climate sensors,
 * so p2180_env_init() must run first (it owns the bus and its mutex).
 *
 * Samples are produced exactly like the DEEPCRAFT data-collection firmware
 * that recorded the training data: 100 Hz, accel +-8 g in m/s^2, gyro
 * +-1000 dps in deg/s, X and Y negated (kit orientation remap), order
 * [ax ay az gx gy gz]. Change one of these and the model sees different data.
 */
#ifndef P2180_MOTION_H
#define P2180_MOTION_H

#include <stdbool.h>
#include <stdint.h>

typedef enum {
    P2180_MOTION_PICKUP = 1,    /* anti-theft: device is being taken     */
    P2180_MOTION_BUMP,          /* anti-theft: knock, device stays put   */
    P2180_MOTION_FALL,          /* fall model: hard fall, start SOS countdown */
} p2180_motion_evt_t;

/* Creates the motion task. IMU and model start inside it (the BMI270 config
 * upload takes ~1 s on the 100 kHz bus, so it must not block the GFX task). */
void p2180_motion_init(void);

/* Arm/disarm the anti-theft model. Arming restarts the model window and
 * ignores the first P2180_GUARD_GRACE_MS so setting the device down doesn't
 * count as a theft. */
void p2180_motion_guard(bool armed);

/* Next event for the UI thread; false when none. */
bool p2180_motion_event_get(p2180_motion_evt_t *e);

#endif
