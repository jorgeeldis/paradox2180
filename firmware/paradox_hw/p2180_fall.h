/* Paradox 2180 - fall detection: DEEPCRAFT model (fall.c) fed by the motion
 * task with the same IMU samples as anti-theft (100 Hz, [ax ay az] m/s^2,
 * [gx gy gz] deg/s, X/Y negated). Plain C model on the CM55. */
#ifndef P2180_FALL_H
#define P2180_FALL_H

#include <stdbool.h>

#ifndef P2180_FALL_MIN_SCORE
#define P2180_FALL_MIN_SCORE   0.80f   /* "fall" probability needed ...        */
#endif
#ifndef P2180_FALL_RUN
#define P2180_FALL_RUN         3U      /* ... in this many predictions in a row (~0.3 s) */
#endif
/* The model alone also says "fall" while the device just rests upright or
 * tilted, so a fall must come with a hit: total acceleration above this many g.
 * Every hit above P2180_FALL_LOG_G is printed, which helps to tune the limit. */
#ifndef P2180_FALL_IMPACT_G
#define P2180_FALL_IMPACT_G    2.2f
#endif
#ifndef P2180_FALL_IMPACT_MS
#define P2180_FALL_IMPACT_MS   2500U   /* the model must agree within this time after the hit */
#endif
#ifndef P2180_FALL_LOG_G
#define P2180_FALL_LOG_G       1.6f
#endif
#ifndef P2180_FALL_COOLDOWN_MS
#define P2180_FALL_COOLDOWN_MS 10000U  /* one fall, one SOS countdown          */
#endif
#ifndef P2180_FALL_LOG
#define P2180_FALL_LOG         1       /* print hits and the scores after them  */
#endif

void p2180_fall_init(void);
void p2180_fall_reset(void);
/* Feed one IMU sample (6 floats). Returns true once when a fall is confirmed. */
bool p2180_fall_feed(const float x[6]);

#endif
