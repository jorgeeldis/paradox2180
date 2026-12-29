/* Paradox 2180 - fall detection (see p2180_fall.h). Own file because the
 * generated fall.h and antitheft.h define the same IMAI_* macros. */
#include "p2180_fall.h"

#include <math.h>
#include <stdio.h>
#include "FreeRTOS.h"
#include "task.h"
#include "fall.h"

enum { C_UNLABELED = 0, C_NORMAL = 1, C_FALL = 2 };   /* IMAI_SYMBOL_MAP order */

static uint32_t   s_run;
static bool       s_hit;                        /* a hit less than P2180_FALL_IMPACT_MS ago */
static TickType_t s_hit_t;
static float      s_peak;                       /* highest g of the hit being measured */
static TickType_t s_block;
static uint32_t   s_preds;
static TickType_t s_t0;

void p2180_fall_init(void)
{
    FALL_init();
    s_run = 0U;
    s_t0 = xTaskGetTickCount();
    printf("[fall] model ready (normal / fall), threshold %.2f x%u\r\n",
           (double) P2180_FALL_MIN_SCORE, (unsigned) P2180_FALL_RUN);
}

void p2180_fall_reset(void)
{
    FALL_init();                                   /* empty the 2 s window */
    s_run = 0U;
    s_hit = false;
    s_peak = 0.0f;
}

/* Watch the total acceleration: 1 g at rest, in any position. */
static void impact_feed(const float x[6])
{
    const TickType_t now = xTaskGetTickCount();
    const float g = sqrtf(x[0] * x[0] + x[1] * x[1] + x[2] * x[2]) / 9.80665f;

    if (g >= P2180_FALL_IMPACT_G) {
        if (!s_hit) { s_run = 0U; }                /* only predictions made after the hit count */
        s_hit = true;
        s_hit_t = now;
    } else if (s_hit && ((now - s_hit_t) > pdMS_TO_TICKS(P2180_FALL_IMPACT_MS))) {
        s_hit = false;
    }
    if (g >= P2180_FALL_LOG_G) {
        if (g > s_peak) { s_peak = g; }
    } else if (s_peak > 0.0f) {
#if P2180_FALL_LOG
        printf("[fall] hit %.1f g (a fall needs %.1f)\r\n", (double) s_peak, (double) P2180_FALL_IMPACT_G);
#endif
        s_peak = 0.0f;
    }
}

bool p2180_fall_feed(const float x[6])
{
    float p[IMAI_DATA_OUT_COUNT];
    bool  fell = false;

    impact_feed(x);
    if (FALL_enqueue(x) != IMAI_RET_SUCCESS) { return false; }
    while (FALL_dequeue(p) == IMAI_RET_SUCCESS) {
        const TickType_t now = xTaskGetTickCount();
        s_preds++;

        const bool top_fall = (p[C_FALL] >= p[C_NORMAL]) && (p[C_FALL] >= p[C_UNLABELED]);
        s_run = (top_fall && (p[C_FALL] >= P2180_FALL_MIN_SCORE)) ? s_run + 1U : 0U;

#if P2180_FALL_LOG
        if (s_hit) {
            printf("[fall] fall %.2f normal %.2f (run %lu)\r\n",
                   (double) p[C_FALL], (double) p[C_NORMAL], (unsigned long) s_run);
        }
        if ((now - s_t0) >= pdMS_TO_TICKS(30000U)) {     /* health line every 30 s */
            printf("[fall] %lu predictions in 30 s\r\n", (unsigned long) s_preds);
            s_preds = 0U; s_t0 = now;
        }
#endif
        if (s_hit && (s_run >= P2180_FALL_RUN) && ((int32_t)(now - s_block) >= 0)) {
            printf("[fall] >>> FALL (%.2f)\r\n", (double) p[C_FALL]);
            s_block = now + pdMS_TO_TICKS(P2180_FALL_COOLDOWN_MS);
            s_run = 0U;
            s_hit = false;
            fell = true;
        }
    }
    return fell;
}
