/**
 * Paradox 2180 - USB (UVC) camera on the CM55, using emUSB-Host.
 *
 * The OV7675 camera module plugs into the MCU's USB-C port (J2) and streams
 * uncompressed YUYV 320x240. Frames are only requested while the Hazard Scan
 * screen is open.
 *
 * Threads:
 *   - camera task + emUSB tasks : receive frames into two YUYV buffers.
 *   - GUI task : p2180_cam_stream() and p2180_cam_take_frame(), which converts
 *                the newest frame to RGB565.
 */
#ifndef P2180_CAMERA_H
#define P2180_CAMERA_H

#include <stdbool.h>
#include <stdint.h>

#define P2180_CAM_W     320U      /* what the camera sends   */
#define P2180_CAM_H     240U
/* Size of the RGB565 frame handed to the UI. Equal to the camera size: the
 * scan view scales it on the GPU, which looks better than scaling on the CPU
 * (tried 480x360 nearest-neighbour: worse quality and more flicker). */
#define P2180_CAM_OUT_W P2180_CAM_W
#define P2180_CAM_OUT_H P2180_CAM_H

typedef enum {
    P2180_CAM_NONE = 0,       /* nothing plugged in               */
    P2180_CAM_UNSUPPORTED,    /* camera has no 320x240 YUYV mode  */
    P2180_CAM_READY,          /* connected, not streaming         */
    P2180_CAM_STREAMING,
} p2180_cam_state_t;

/** Start the USB host stack and the camera task. Call once (GUI task). */
void p2180_cam_init(void);

/** Request or stop the video stream (GUI task). */
void p2180_cam_stream(bool on);

/** If a new frame arrived since the last call, convert it to RGB565 and
 *  return it. The buffer stays valid until the next call (GUI task only). */
bool p2180_cam_take_frame(const uint8_t **rgb565, uint16_t *w, uint16_t *h);

p2180_cam_state_t p2180_cam_state(void);

#endif /* P2180_CAMERA_H */
