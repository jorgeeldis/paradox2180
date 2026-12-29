/**
 * Paradox 2180 - navigation maths: heading, steps and floors.
 *
 * Plain C with no hardware access, so it also runs on a PC for testing.
 * Input frame is the motion task's: accel m/s^2, gyro deg/s, right-handed.
 *
 *   heading: gyro integration, pulled slowly towards the tilt-compensated
 *            compass. Works before calibration too, but then 0 deg is simply
 *            the direction the device faced at start-up.
 *   steps:   peaks in the accelerometer magnitude at a walking rhythm.
 *   floors:  changes in air pressure (about 0.35 hPa per floor).
 */
#ifndef P2180_NAVCORE_H
#define P2180_NAVCORE_H

#include <stdbool.h>
#include <stdint.h>

#define NAV_CAL_SAMPLES     400U        /* 20 s at 20 Hz */
#define NAV_STEP_CONFIRM    4U          /* steps in rhythm before any count */

typedef enum {
    NAV_CAL_NONE = 0,       /* no compass calibration: heading is relative */
    NAV_CAL_RUNNING,
    NAV_CAL_FAIL_MOVE,      /* device was not turned enough                */
    NAV_CAL_FAIL_FIELD,     /* field makes no sense: magnet or metal near  */
    NAV_CAL_OK,
} nav_cal_state_t;

typedef struct {
    float  offs[3];         /* hard-iron offset, uT, compass axes          */
    float  radius;          /* field strength after correction, uT         */
    int8_t map[3];          /* IMU axis i = sign * compass axis (|map|-1)  */
    float  north_deg;       /* mounting angle: added to the raw heading    */
} nav_cal_t;

typedef struct {
    /* attitude and heading */
    float up[3];            /* gravity reaction, points up */
    float bias[3];          /* gyro bias, deg/s            */
    float psi;              /* raw heading, deg clockwise  */
    bool  have_up, have_mag;
    float still_t;
    /* compass */
    nav_cal_t       cal;
    nav_cal_state_t cal_state;
    bool            cal_valid;
    uint32_t        cal_n;
    float gyr_sum[3];       /* gyro * time between two compass samples, deg */
    float cm[NAV_CAL_SAMPLES][3], cw[NAV_CAL_SAMPLES][3];
    /* steps */
    float a_slow, a_fast;
    bool  a_init, trough;
    float t, t_last;
    uint32_t run;
    /* floors */
    float p_f, p_ref;
    bool  p_init;
} nav_t;

void nav_init(nav_t *n, const nav_cal_t *cal);              /* cal may be NULL */
/* One IMU sample. Returns the number of new steps (0, 1, or the first few at once). */
uint32_t nav_imu(nav_t *n, const float x[6], float dt);
/* One compass sample, uT, compass axes. */
void nav_mag(nav_t *n, const float m[3]);
/* One pressure sample at 1 Hz. Returns +1 / -1 when a floor was climbed / descended. */
int  nav_press(nav_t *n, float hpa);
void nav_floor_reset(nav_t *n);

void nav_cal_start(nav_t *n);       /* then turn the device in every direction for 20 s */
void nav_set_north(nav_t *n);       /* the device's top edge faces north right now      */
float nav_heading(const nav_t *n);  /* 0..360, clockwise */

#endif
