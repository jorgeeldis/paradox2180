/**
 * Paradox 2180 - breadcrumb navigation sensors.
 *
 * BMM350 compass (0x15 on the 1.8 V sensor bus, driver written from its
 * datasheet) + the motion task's BMI270 samples + the DPS368 pressure.
 * The maths is in p2180_navcore.c.
 */
#ifndef P2180_NAV_H
#define P2180_NAV_H

#include <stdbool.h>
#include <stdint.h>
#include "p2180_navcore.h"

typedef struct {
    int8_t steps;           /* new steps, all in this direction */
    int8_t floors;          /* +1 up, -1 down                   */
    float  heading;         /* deg clockwise from north         */
} p2180_nav_evt_t;

typedef struct {
    bool            compass;    /* BMM350 answered              */
    nav_cal_state_t cal;
    uint8_t         cal_pct;    /* while calibrating            */
    float           heading;
} p2180_nav_state_t;

/* Motion task only: start the compass, then feed every 100 Hz IMU sample. */
void p2180_nav_start(void);
void p2180_nav_imu(const float x[6]);

/* UI task. */
bool p2180_nav_event_get(p2180_nav_evt_t *e);
void p2180_nav_state(p2180_nav_state_t *s);
void p2180_nav_calibrate(void);     /* 20 s: turn the device in every direction */
void p2180_nav_set_north(void);     /* the top edge points north right now      */
void p2180_nav_begin(void);         /* new recording: this floor is floor 0     */

#endif
