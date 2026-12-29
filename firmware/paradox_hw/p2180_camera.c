/**
 * Paradox 2180 - USB (UVC) camera on the CM55, using emUSB-Host.
 * See p2180_camera.h.
 */
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#include "cybsp.h"
#include "cy_pdl.h"
#include "FreeRTOS.h"
#include "task.h"
#include "queue.h"

#include "USBH.h"
#include "USBH_VIDEO.h"

#include "p2180_camera.h"

/* ---- configuration ------------------------------------------------------ */
#define CAM_FRAME_BYTES     (P2180_CAM_W * P2180_CAM_H * 2U)          /* YUYV */
#define CAM_TARGET_INTERVAL (333333UL)    /* 100 ns units: 30 fps */
#define CAM_TASK_STACK      (8192U)       /* bytes, emUSB tasks too          */
#define CAM_TASK_PRIO       (configMAX_PRIORITIES - 3)
#define USBH_MAIN_PRIO      (configMAX_PRIORITIES - 2)
#define USBH_ISR_PRIO       (configMAX_PRIORITIES - 1)

/* The RGB565 frame is drawn by the GPU, so it must live in memory the GPU can
 * read: ".cy_gpu_buf", the 3 MB graphics region in SOCMEM (not loaded from
 * flash). The 7" display's two 1024x600 frame buffers leave room for this
 * one 150 KB frame but not for the two raw YUYV buffers, so those come from
 * the C heap, which fills the rest of SOCMEM (~1.3 MB). Only the CPU touches
 * them (the USB callback copies into them), so any RAM works. */
#ifndef P2180_CAM_RGB_SECTION
#define P2180_CAM_RGB_SECTION   CY_SECTION(".cy_gpu_buf")
#endif

/* ---- frame buffers ------------------------------------------------------ */
typedef enum { BUF_FREE = 0, BUF_FILLING, BUF_READY, BUF_READING } buf_state_t;

static uint8_t *s_yuv[2];                       /* CAM_FRAME_BYTES each, heap */
P2180_CAM_RGB_SECTION static uint16_t s_rgb[P2180_CAM_OUT_W * P2180_CAM_OUT_H] __attribute__((aligned(64)));

static volatile uint8_t  s_buf_state[2];
static volatile uint32_t s_buf_seq[2];
static volatile uint32_t s_seq;
static uint32_t          s_taken_seq;

/* ---- state shared with the GUI ------------------------------------------ */
static volatile bool              s_want_stream;
static volatile p2180_cam_state_t s_state = P2180_CAM_NONE;
static volatile uint32_t          s_frames, s_errors, s_short, s_last_bytes;

/* ---- emUSB bookkeeping (camera task) ------------------------------------- */
#define EV_REMOVED   0xFFU
#define EV_ERROR     0xFEU

static QueueHandle_t           s_add_q;      /* device index on attach      */
static QueueHandle_t           s_ev_q;       /* EV_* while a device is open */
static USBH_NOTIFICATION_HOOK  s_hook;
static volatile bool           s_connected;

/* ========================================================================= */
/* Data callback: runs in the emUSB task context                             */
/* ========================================================================= */
/* The callback must keep up with isochronous packets, so it runs from ITCM
 * (code in external flash stalls on cache misses and packets get lost) and
 * copies with its own loop instead of the flash-resident memcpy(). */
CY_SECTION_ITCM_BEGIN
__attribute__((optimize("no-tree-loop-distribute-patterns")))
static void copy_bytes(uint8_t *dst, const uint8_t *src, uint32_t n)
{
    if ((((uintptr_t)dst | (uintptr_t)src) & 3U) == 0U) {
        uint32_t *d = (uint32_t *)dst; const uint32_t *s = (const uint32_t *)src;
        for (; n >= 16U; n -= 16U) { d[0] = s[0]; d[1] = s[1]; d[2] = s[2]; d[3] = s[3]; d += 4; s += 4; }
        for (; n >= 4U; n -= 4U) *d++ = *s++;
        dst = (uint8_t *)d; src = (const uint8_t *)s;
    }
    while (n--) *dst++ = *src++;
}
CY_SECTION_ITCM_END

CY_SECTION_ITCM_BEGIN
static int8_t pick_fill_buffer(void)
{
    int8_t idx = -1;
    taskENTER_CRITICAL();
    for (int8_t i = 0; i < 2 && idx < 0; i++)
        if (s_buf_state[i] == BUF_FREE) idx = i;
    if (idx < 0) {                               /* overwrite the older READY one */
        int8_t best = -1;
        for (int8_t i = 0; i < 2; i++)
            if (s_buf_state[i] == BUF_READY && (best < 0 || s_buf_seq[i] < s_buf_seq[best])) best = i;
        idx = best;
    }
    if (idx >= 0) s_buf_state[idx] = BUF_FILLING;
    taskEXIT_CRITICAL();
    return idx;
}
CY_SECTION_ITCM_END

CY_SECTION_ITCM_BEGIN
static void on_data(USBH_VIDEO_DEVICE_HANDLE h_dev, USBH_VIDEO_STREAM_HANDLE h_stream,
                    USBH_STATUS status, const U8 *p_data, unsigned num_bytes,
                    U32 flags, void *ctx)
{
    (void)h_dev; (void)ctx;
    static uint32_t bytes;
    static int8_t   fill = -1;
    static bool     skip;           /* drop the rest of a broken frame */
    static uint8_t  err_run;

    if (status != USBH_STATUS_SUCCESS) {
        /* No data and no Ack on errors (emUSB contract). */
        s_errors++;
        if (fill >= 0) { s_buf_state[fill] = BUF_FREE; fill = -1; }
        bytes = 0U; skip = false;
        if (status == USBH_STATUS_DEVICE_REMOVED || ++err_run >= 10U) {
            uint8_t ev = (status == USBH_STATUS_DEVICE_REMOVED) ? EV_REMOVED : EV_ERROR;
            err_run = 0U;
            (void)xQueueSend(s_ev_q, &ev, 0);
        } else {
            I8 stopped = 0;
            if (USBH_VIDEO_GetStreamState(h_stream, &stopped) == USBH_STATUS_SUCCESS && stopped)
                (void)USBH_VIDEO_RestartStream(h_stream);
        }
        return;
    }
    err_run = 0U;
    bool eof = (flags & USBH_UVC_END_OF_FRAME) != 0U;

    if (!s_want_stream) skip = true;               /* stream closing: drop data */

    if (!skip && num_bytes) {
        if (fill < 0) { fill = pick_fill_buffer(); bytes = 0U; }
        if (fill < 0 || bytes + num_bytes > CAM_FRAME_BYTES) {
            skip = true;                           /* no buffer, or oversized frame */
        } else {
            copy_bytes(&s_yuv[fill][bytes], p_data, num_bytes);
            bytes += num_bytes;
        }
    }

    if (eof) {
        if (fill >= 0) {
            if (!skip && bytes == CAM_FRAME_BYTES) {
                s_buf_seq[fill] = ++s_seq;
                __DMB();
                s_buf_state[fill] = BUF_READY;
                s_frames++;
            } else {
                s_buf_state[fill] = BUF_FREE;      /* short / broken frame */
                if (!skip) { s_short++; s_last_bytes = bytes; }
            }
        }
        fill = -1; bytes = 0U; skip = false;
    }
    (void)USBH_VIDEO_Ack(h_stream);
}
CY_SECTION_ITCM_END

static void on_device(void *ctx, U8 dev_index, USBH_DEVICE_EVENT event)
{
    (void)ctx;
    if (event == USBH_DEVICE_EVENT_ADD) {
        s_connected = true;
        (void)xQueueSend(s_add_q, &dev_index, 0);
    } else if (event == USBH_DEVICE_EVENT_REMOVE) {
        uint8_t ev = EV_REMOVED;
        s_connected = false;
        (void)xQueueSend(s_ev_q, &ev, 0);
    }
}

/* ========================================================================= */
/* Camera task                                                               */
/* ========================================================================= */
typedef struct { U8 format, frame, interval; bool found; } cam_mode_t;

/* Find uncompressed (YUYV) 320x240, picking the frame interval closest to
 * CAM_TARGET_INTERVAL. Prints every mode, which helps with other cameras. */
static cam_mode_t find_mode(USBH_VIDEO_DEVICE_HANDLE h)
{
    cam_mode_t m = { 0U, 0U, 0U, false };
    USBH_VIDEO_INPUT_HEADER_INFO hdr;
    uint32_t best_err = 0xFFFFFFFFUL;

    if (USBH_VIDEO_GetInputHeader(h, &hdr) != USBH_STATUS_SUCCESS) return m;
    for (unsigned f = 0U; f < hdr.bNumFormats; f++) {
        USBH_VIDEO_FORMAT_INFO fmt;
        if (USBH_VIDEO_GetFormatInfo(h, f, &fmt) != USBH_STATUS_SUCCESS) continue;
        unsigned nframes;
        switch (fmt.FormatType) {
        case USBH_VIDEO_VS_FORMAT_UNCOMPRESSED: nframes = fmt.u.UncompressedFormat.bNumFrameDescriptors; break;
        case USBH_VIDEO_VS_FORMAT_MJPEG:        nframes = fmt.u.MJPEG_Format.bNumFrameDescriptors;       break;
        default:                                nframes = 0U;                                            break;
        }
        for (unsigned j = 0U; j < nframes; j++) {
            USBH_VIDEO_FRAME_INFO fr;
            if (USBH_VIDEO_GetFrameInfo(h, f, j, &fr) != USBH_STATUS_SUCCESS) continue;
            printf("[cam]   format %u (%s) frame %u: %ux%u\r\n", f,
                   fmt.FormatType == USBH_VIDEO_VS_FORMAT_UNCOMPRESSED ? "YUYV" : "MJPEG",
                   j, fr.wWidth, fr.wHeight);
            if (fmt.FormatType != USBH_VIDEO_VS_FORMAT_UNCOMPRESSED) continue;
            if (fr.wWidth != P2180_CAM_W || fr.wHeight != P2180_CAM_H) continue;
            for (unsigned k = 0U; k < fr.bFrameIntervalType && k < USBH_VIDEO_MAX_FRAME_INTERVALS; k++) {
                uint32_t iv  = fr.u.dwFrameInterval[k];
                uint32_t err = (iv > CAM_TARGET_INTERVAL) ? iv - CAM_TARGET_INTERVAL : CAM_TARGET_INTERVAL - iv;
                if (err < best_err) {
                    best_err = err;
                    m.format = (U8)f; m.frame = (U8)j; m.interval = (U8)(k + 1U);   /* 1-based */
                    m.found = true;
                }
            }
            if (fr.bFrameIntervalType == 0U && !m.found) {          /* continuous: take it */
                m.format = (U8)f; m.frame = (U8)j; m.interval = 0U; m.found = true;
            }
        }
    }
    return m;
}

static void reset_buffers(void)
{
    taskENTER_CRITICAL();
    s_buf_state[0] = s_buf_state[1] = BUF_FREE;
    taskEXIT_CRITICAL();
}

/* Runs while one camera is attached. Returns when it is removed. */
static void run_device(U8 dev_index)
{
    USBH_VIDEO_DEVICE_HANDLE h;
    USBH_VIDEO_INTERFACE_INFO info;

    xQueueReset(s_ev_q);
    if (USBH_VIDEO_Open(dev_index, &h) != USBH_STATUS_SUCCESS) {
        printf("[cam] could not open video device %u\r\n", dev_index);
        return;
    }
    if (USBH_VIDEO_GetInterfaceInfo(h, &info) == USBH_STATUS_SUCCESS)
        printf("[cam] camera attached, VID %04X PID %04X\r\n", info.VendorId, info.ProductId);

    cam_mode_t mode = find_mode(h);
    if (!mode.found) {
        printf("[cam] no uncompressed %ux%u mode on this camera\r\n", P2180_CAM_W, P2180_CAM_H);
        s_state = P2180_CAM_UNSUPPORTED;
        while (s_connected) vTaskDelay(pdMS_TO_TICKS(100));
        USBH_VIDEO_Close(h);
        s_state = P2180_CAM_NONE;
        return;
    }
    printf("[cam] using format %u frame %u interval %u\r\n", mode.format, mode.frame, mode.interval);
    s_state = P2180_CAM_READY;

    /* The stream is opened the first time Hazard Scan asks for it and then
     * left running: closing and reopening a stream crashes emUSB-Host
     * ("_MEM_POOL_Free: Bad pointer"). While the scan screen is closed the
     * data callback just acknowledges packets without copying them. */
    USBH_VIDEO_STREAM_HANDLE stream = 0;
    bool streaming = false;
    TickType_t last_stat = xTaskGetTickCount();
    for (;;) {
        uint8_t ev;
        if (xQueueReceive(s_ev_q, &ev, pdMS_TO_TICKS(50)) == pdPASS) {
            if (ev == EV_REMOVED || !s_connected) break;
            printf("[cam] repeated stream errors (%lu so far)\r\n", (unsigned long)s_errors);
            continue;                              /* on_data already restarts the stream */
        }

        if (s_want_stream && !streaming) {
            USBH_VIDEO_STREAM_CONFIG cfg;
            memset(&cfg, 0, sizeof cfg);
            cfg.FormatIdx        = mode.format;
            cfg.FrameIdx         = mode.frame;
            cfg.FrameIntervalIdx = mode.interval;
            cfg.IntervalValue    = CAM_TARGET_INTERVAL;     /* only used if continuous */
            cfg.pfDataCallback   = on_data;
            reset_buffers();
            USBH_STATUS st = USBH_VIDEO_OpenStream(h, &cfg, &stream);
            if (st == USBH_STATUS_SUCCESS) {
                streaming = true;
                printf("[cam] stream on\r\n");
            } else {
                printf("[cam] OpenStream failed: %s\r\n", USBH_GetStatusStr(st));
                vTaskDelay(pdMS_TO_TICKS(1000));
            }
        }
        if (streaming) s_state = s_want_stream ? P2180_CAM_STREAMING : P2180_CAM_READY;

        if (streaming && s_want_stream && (xTaskGetTickCount() - last_stat) > pdMS_TO_TICKS(3000)) {
            last_stat = xTaskGetTickCount();
            printf("[cam] frames %lu, short %lu (last %lu bytes, want %lu), errors %lu\r\n",
                   (unsigned long)s_frames, (unsigned long)s_short, (unsigned long)s_last_bytes,
                   (unsigned long)CAM_FRAME_BYTES, (unsigned long)s_errors);
        }
    }

    if (streaming) (void)USBH_VIDEO_CloseStream(stream);
    reset_buffers();
    USBH_VIDEO_Close(h);
    s_state = P2180_CAM_NONE;
    printf("[cam] camera removed\r\n");
}

static void cam_task(void *arg)
{
    (void)arg;
    TaskHandle_t t;

    USBH_Init();
    if (xTaskCreate((TaskFunction_t)(void *)USBH_Task, "USBH_Task", CAM_TASK_STACK / sizeof(StackType_t),
                    NULL, USBH_MAIN_PRIO, &t) != pdPASS ||
        xTaskCreate((TaskFunction_t)(void *)USBH_ISRTask, "USBH_isr", CAM_TASK_STACK / sizeof(StackType_t),
                    NULL, USBH_ISR_PRIO, &t) != pdPASS) {
        printf("[cam] could not start USB host tasks\r\n");
        vTaskDelete(NULL);
    }
    USBH_VIDEO_Init();
    USBH_VIDEO_AddNotification(&s_hook, on_device, NULL);
    printf("[cam] USB host ready, waiting for the camera on J2\r\n");

    for (;;) {
        U8 dev;
        if (xQueueReceive(s_add_q, &dev, portMAX_DELAY) == pdPASS) run_device(dev);
    }
}

/* ========================================================================= */
/* GUI side                                                                  */
/* ========================================================================= */
#if (P2180_CAM_OUT_W != P2180_CAM_W) || (P2180_CAM_OUT_H != P2180_CAM_H)
static inline uint16_t yuv_to_rgb565(int32_t y, int32_t u, int32_t v)
{
    int32_t c = (y - 16) * 298;
    int32_t r = (c + 409 * v + 128) >> 8;
    int32_t g = (c - 100 * u - 208 * v + 128) >> 8;
    int32_t b = (c + 516 * u + 128) >> 8;
    r = r < 0 ? 0 : (r > 255 ? 255 : r);
    g = g < 0 ? 0 : (g > 255 ? 255 : g);
    b = b < 0 ? 0 : (b > 255 ? 255 : b);
    return (uint16_t)(((uint32_t)(r & 0xF8) << 8) | ((uint32_t)(g & 0xFC) << 3) | ((uint32_t)b >> 3));
}
#endif

bool p2180_cam_take_frame(const uint8_t **rgb565, uint16_t *w, uint16_t *h)
{
    int8_t idx = -1;
    taskENTER_CRITICAL();
    for (int8_t i = 0; i < 2; i++)
        if (s_buf_state[i] == BUF_READY && s_buf_seq[i] != s_taken_seq &&
            (idx < 0 || s_buf_seq[i] > s_buf_seq[idx])) idx = i;
    if (idx >= 0) s_buf_state[idx] = BUF_READING;
    taskEXIT_CRITICAL();
    if (idx < 0) return false;

    /* YUYV -> RGB565, turned upright if P2180_CAM_TURN is set. */
    const uint8_t *frame = s_yuv[idx];
    uint16_t *dst = s_rgb;
#if (P2180_CAM_OUT_W == P2180_CAM_W) && (P2180_CAM_OUT_H == P2180_CAM_H)
    /* Same size: convert pixel pairs straight through (shares U/V terms). */
    for (uint32_t i = 0U; i < CAM_FRAME_BYTES; i += 4U) {
        int32_t u  = (int32_t)frame[i + 1U] - 128;
        int32_t v  = (int32_t)frame[i + 3U] - 128;
        int32_t rv = 409 * v + 128, gu = -100 * u - 208 * v + 128, bu = 516 * u + 128;
        for (uint32_t k = 0U; k < 2U; k++) {
            int32_t c = ((int32_t)frame[i + 2U * k] - 16) * 298;
            int32_t r = (c + rv) >> 8, g = (c + gu) >> 8, b = (c + bu) >> 8;
            r = r < 0 ? 0 : (r > 255 ? 255 : r);
            g = g < 0 ? 0 : (g > 255 ? 255 : g);
            b = b < 0 ? 0 : (b > 255 ? 255 : b);
            *dst++ = (uint16_t)(((uint32_t)(r & 0xF8) << 8) | ((uint32_t)(g & 0xFC) << 3) | ((uint32_t)b >> 3));
        }
    }
#else
    /* Quarter turn. An output row is a source column, so work in bands of 16
     * rows: that keeps both sides in the cache. */
    const uint32_t off = (P2180_CAM_W - P2180_CAM_OUT_H) / 2U;      /* keep the middle */
    for (uint32_t band = 0U; band < P2180_CAM_OUT_H; band += 16U) {
        for (uint32_t x = 0U; x < P2180_CAM_OUT_W; x++) {
#if P2180_CAM_TURN == 90
            const uint8_t *row = frame + x * (P2180_CAM_W * 2U);
#else
            const uint8_t *row = frame + (P2180_CAM_H - 1U - x) * (P2180_CAM_W * 2U);
#endif
            for (uint32_t y = band; y < band + 16U && y < P2180_CAM_OUT_H; y++) {
#if P2180_CAM_TURN == 90
                uint32_t sx = P2180_CAM_W - 1U - off - y;
#else
                uint32_t sx = off + y;
#endif
                const uint8_t *px = row + ((sx & ~1U) * 2U);          /* Y0 U Y1 V of the pair */
                dst[y * P2180_CAM_OUT_W + x] = yuv_to_rgb565(px[(sx & 1U) ? 2U : 0U],
                                                             (int32_t)px[1] - 128, (int32_t)px[3] - 128);
            }
        }
    }
#endif
    s_taken_seq = s_buf_seq[idx];

    taskENTER_CRITICAL();
    s_buf_state[idx] = BUF_FREE;
    taskEXIT_CRITICAL();

    SCB_CleanDCache_by_Addr((void *)s_rgb, (int32_t)sizeof s_rgb);  /* the GPU reads it */
    *rgb565 = (const uint8_t *)s_rgb;
    *w = (uint16_t)P2180_CAM_OUT_W;
    *h = (uint16_t)P2180_CAM_OUT_H;
    return true;
}

void p2180_cam_stream(bool on)          { s_want_stream = on; }
p2180_cam_state_t p2180_cam_state(void) { return s_state; }

void p2180_cam_init(void)
{
    static bool done;
    if (done) return;
    done = true;

    for (int i = 0; i < 2; i++) {
        uint8_t *m = malloc(CAM_FRAME_BYTES + 64U);
        if (!m) { printf("[cam] no memory for frame buffers\r\n"); return; }
        s_yuv[i] = (uint8_t *)(((uintptr_t)m + 63U) & ~(uintptr_t)63U);
    }

    s_add_q = xQueueCreate(4, sizeof(U8));
    s_ev_q  = xQueueCreate(4, sizeof(uint8_t));
    if (!s_add_q || !s_ev_q ||
        xTaskCreate(cam_task, "P2180 cam", CAM_TASK_STACK / sizeof(StackType_t),
                    NULL, CAM_TASK_PRIO, NULL) != pdPASS)
        printf("[cam] could not start camera task\r\n");
}
