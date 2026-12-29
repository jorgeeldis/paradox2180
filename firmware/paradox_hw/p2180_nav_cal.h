/* Paradox 2180 - saved compass calibration.
 *
 * Calibrate once on the Navigation screen (CALIBRATE, then SET NORTH). The
 * terminal prints these lines with your values: paste them here and rebuild,
 * and the compass is ready at every boot. Repeat after changing anything
 * inside the enclosure (speaker, battery and screws all bend the field).
 *
 * RADIUS 0 = not calibrated: the heading is relative to the start direction. */
#ifndef P2180_NAV_CAL_H
#define P2180_NAV_CAL_H

#define P2180_NAV_CAL_OFFS      { 0.0f, 0.0f, 0.0f }
#define P2180_NAV_CAL_RADIUS    0.0f
#define P2180_NAV_CAL_MAP       { 1, 2, 3 }
#define P2180_NAV_CAL_NORTH     0.0f

#endif
