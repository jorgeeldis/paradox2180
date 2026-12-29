/**
 * Paradox 2180 - send a photo to the phone over the Bluetooth link.
 *
 * The picture goes as JPEG in base64 pieces, one JSON line each:
 *   {"t":"pic","id":7,"n":14210,"w":320,"h":240,"when":"13:05","sh":[[kind,color,x0,y0,x1,y1],...]}
 *   {"t":"pc","i":0,"d":"/9j/4AAQ..."}   ...   {"t":"pe","id":7}
 * The phone answers "got 7" once the picture is complete. The drawn shapes
 * travel as numbers, so the phone draws them sharp at any size.
 * All functions are for the UI task.
 */
#ifndef P2180_PHOTO_H
#define P2180_PHOTO_H
#include <stdbool.h>
#include <stdint.h>

/* 0 = started, -1 = no phone connected, -2 = could not make the JPEG */
int  p2180_photo_send(const uint16_t *rgb565, uint32_t w, uint32_t h, const char *shapes, const char *when);
/* Call often. Returns true when *pct changed: 0..99 sending, 100 arrived, -1 failed. */
bool p2180_photo_poll(bool trusted, uint32_t now_ms, int *pct);
void p2180_photo_got(unsigned id);                  /* the phone's answer */
#endif
