/* Paradox 2180 - navigation maths. See p2180_navcore.h. */
#include "p2180_navcore.h"
#include <math.h>
#include <string.h>

#define DEG             57.29578f

#define UP_GAIN         1.0f        /* 1/s: accelerometer correction of "up"       */
#define MAG_GAIN        0.02f       /* per 20 Hz sample: compass correction (~2.5 s) */
#define MAG_TOL         0.30f       /* ignore the compass if the field is this far off */
#define FIELD_MIN_UT    15.0f
#define FIELD_MAX_UT    100.0f
#define CAL_SPREAD      0.28f       /* needed spread per axis, fraction of the radius */

#define STEP_HI         0.70f       /* m/s^2 above average = foot strike    */
#define STEP_LO         (-0.20f)    /* must drop below this in between      */
#define STEP_MIN_S      0.28f
#define STEP_MAX_S      1.50f

#define FLOOR_HPA       0.345f      /* 3.0 m of air                          */
#define FLOOR_TRIG      0.27f
#define FLOOR_DRIFT     0.12f       /* below this, follow the weather slowly */

static float dot(const float a[3], const float b[3]) { return a[0]*b[0] + a[1]*b[1] + a[2]*b[2]; }
static void cross(const float a[3], const float b[3], float o[3])
{
    o[0] = a[1]*b[2] - a[2]*b[1];
    o[1] = a[2]*b[0] - a[0]*b[2];
    o[2] = a[0]*b[1] - a[1]*b[0];
}
static float wrap180(float d) { while (d > 180.0f) d -= 360.0f; while (d <= -180.0f) d += 360.0f; return d; }
static float wrap360(float d) { while (d >= 360.0f) d -= 360.0f; while (d < 0.0f) d += 360.0f; return d; }

static void remap(const int8_t map[3], const float in[3], float out[3])
{
    for (int i = 0; i < 3; i++) {
        int a = (map[i] < 0 ? -map[i] : map[i]) - 1;
        out[i] = map[i] < 0 ? -in[a] : in[a];
    }
}

void nav_init(nav_t *n, const nav_cal_t *cal)
{
    memset(n, 0, sizeof *n);
    if (cal && cal->radius > 0.0f) {
        n->cal = *cal;
        n->cal_valid = true;
        n->cal_state = NAV_CAL_OK;
    } else if (cal) {
        n->cal.north_deg = cal->north_deg;
    }
}

float nav_heading(const nav_t *n) { return wrap360(n->psi + n->cal.north_deg); }

void nav_set_north(nav_t *n) { n->cal.north_deg = wrap180(-n->psi); }

/* ---- steps ---------------------------------------------------------------- */
static uint32_t step_feed(nav_t *n, const float a[3], float dt)
{
    float m = sqrtf(dot(a, a));
    if (!n->a_init) { n->a_slow = n->a_fast = m; n->a_init = true; }
    n->a_slow += 0.02f * (m - n->a_slow);
    n->a_fast += 0.25f * (m - n->a_fast);
    float v = n->a_fast - n->a_slow;
    n->t += dt;

    if (v < STEP_LO) n->trough = true;
    float gap = n->t - n->t_last;
    if (n->run && gap > STEP_MAX_S) n->run = 0;              /* stopped walking */
    if (!(n->trough && v > STEP_HI && gap >= STEP_MIN_S)) return 0U;

    n->trough = false;
    n->t_last = n->t;
    n->run++;
    if (n->run < NAV_STEP_CONFIRM) return 0U;                 /* could be a bump */
    return n->run == NAV_STEP_CONFIRM ? NAV_STEP_CONFIRM : 1U;
}

/* ---- attitude + heading ----------------------------------------------------- */
uint32_t nav_imu(nav_t *n, const float x[6], float dt)
{
    const float *a = x;
    float w[3];

    /* Learn the gyro bias whenever the device lies still. */
    float am = sqrtf(dot(a, a));
    bool still = fabsf(am - 9.81f) < 0.5f;
    for (int i = 0; i < 3; i++) if (fabsf(x[3 + i] - n->bias[i]) > 1.5f) still = false;
    n->still_t = still ? n->still_t + dt : 0.0f;
    if (n->still_t > 1.0f) for (int i = 0; i < 3; i++) n->bias[i] += 0.01f * (x[3 + i] - n->bias[i]);

    for (int i = 0; i < 3; i++) {
        float wd = x[3 + i] - n->bias[i];
        n->gyr_sum[i] += wd * dt;
        w[i] = wd / DEG;
    }

    if (!n->have_up) { memcpy(n->up, a, sizeof n->up); n->have_up = true; }
    float c[3];
    cross(n->up, w, c);                                       /* a world-fixed vector seen from the body */
    for (int i = 0; i < 3; i++) {
        n->up[i] += c[i] * dt;
        n->up[i] += UP_GAIN * dt * (a[i] - n->up[i]);
    }
    float um = sqrtf(dot(n->up, n->up));
    if (um > 1.0f) n->psi = wrap360(n->psi - dot(w, n->up) / um * dt * DEG);

    return step_feed(n, a, dt);
}

static void cal_solve(nav_t *n);

void nav_mag(nav_t *n, const float m[3])
{
    if (n->cal_state == NAV_CAL_RUNNING) {
        memcpy(n->cm[n->cal_n], m, 3 * sizeof(float));
        memcpy(n->cw[n->cal_n], n->gyr_sum, 3 * sizeof(float));
        if (++n->cal_n >= NAV_CAL_SAMPLES) cal_solve(n);
    }
    memset(n->gyr_sum, 0, sizeof n->gyr_sum);
    if (!n->cal_valid || n->cal_state == NAV_CAL_RUNNING || !n->have_up) return;

    float r[3], b[3];
    for (int i = 0; i < 3; i++) r[i] = m[i] - n->cal.offs[i];
    remap(n->cal.map, r, b);

    float bm = sqrtf(dot(b, b));
    if (fabsf(bm - n->cal.radius) > MAG_TOL * n->cal.radius) return;    /* metal nearby: trust the gyro */

    float um = sqrtf(dot(n->up, n->up));
    if (um < 1.0f) return;
    float u[3] = { n->up[0] / um, n->up[1] / um, n->up[2] / um };
    float k = dot(b, u), north[3], east[3];
    for (int i = 0; i < 3; i++) north[i] = b[i] - k * u[i];
    float nm = sqrtf(dot(north, north));
    if (nm < 0.2f * bm) return;
    for (int i = 0; i < 3; i++) north[i] /= nm;
    cross(north, u, east);                                    /* north x up = east */

    /* Heading of the IMU's X axis; the mounting angle is in cal.north_deg. */
    if (east[0] * east[0] + north[0] * north[0] < 0.09f) return;        /* X axis almost vertical */
    float psi = atan2f(east[0], north[0]) * DEG;
    if (!n->have_mag) { n->psi = wrap360(psi); n->have_mag = true; }
    else n->psi = wrap360(n->psi + MAG_GAIN * wrap180(psi - n->psi));
}

/* ---- compass calibration ------------------------------------------------------
 * 1. Fit a sphere to the samples: its centre is the offset that the speaker,
 *    battery and screws add.
 * 2. The compass chip's axes don't have to match the IMU's. Of the 24 ways to
 *    line them up, keep the one where the compass vector turns exactly as the
 *    gyro says it should. */
void nav_cal_start(nav_t *n)
{
    n->cal_n = 0U;
    memset(n->gyr_sum, 0, sizeof n->gyr_sum);
    n->cal_state = NAV_CAL_RUNNING;
}

static bool solve4(float A[4][5])
{
    for (int c = 0; c < 4; c++) {
        int p = c;
        for (int r = c + 1; r < 4; r++) if (fabsf(A[r][c]) > fabsf(A[p][c])) p = r;
        if (fabsf(A[p][c]) < 1e-6f) return false;
        if (p != c) for (int k = 0; k < 5; k++) { float t = A[c][k]; A[c][k] = A[p][k]; A[p][k] = t; }
        for (int r = 0; r < 4; r++) {
            if (r == c) continue;
            float f = A[r][c] / A[c][c];
            for (int k = c; k < 5; k++) A[r][k] -= f * A[c][k];
        }
    }
    for (int i = 0; i < 4; i++) A[i][4] /= A[i][i];
    return true;
}

static void cal_solve(nav_t *n)
{
    const uint32_t N = n->cal_n;
    float mean[3] = { 0 }, var[3] = { 0 };
    for (uint32_t i = 0; i < N; i++) for (int k = 0; k < 3; k++) mean[k] += n->cm[i][k] / (float)N;

    float A[4][5];
    memset(A, 0, sizeof A);
    for (uint32_t i = 0; i < N; i++) {
        float q[4], s = 0.0f;                                 /* scaled by 1/50 uT to stay near 1 */
        for (int k = 0; k < 3; k++) { q[k] = (n->cm[i][k] - mean[k]) / 50.0f; s += q[k] * q[k]; var[k] += q[k] * q[k] / (float)N; }
        q[3] = 1.0f;
        for (int r = 0; r < 4; r++) {
            for (int c = 0; c < 4; c++) A[r][c] += q[r] * q[c] / (float)N;
            A[r][4] += q[r] * s / (float)N;
        }
    }
    if (!solve4(A)) { n->cal_state = NAV_CAL_FAIL_MOVE; return; }

    nav_cal_t cal;
    float c2 = 0.0f;
    for (int k = 0; k < 3; k++) { float c = A[k][4] * 0.5f; c2 += c * c; cal.offs[k] = mean[k] + c * 50.0f; }
    float r2 = A[3][4] + c2;
    cal.radius = r2 > 0.0f ? sqrtf(r2) * 50.0f : 0.0f;
    for (int k = 0; k < 3; k++)
        if (sqrtf(var[k]) * 50.0f < CAL_SPREAD * cal.radius) { n->cal_state = NAV_CAL_FAIL_MOVE; return; }
    if (cal.radius < FIELD_MIN_UT || cal.radius > FIELD_MAX_UT) { n->cal_state = NAV_CAL_FAIL_FIELD; return; }

    static const int8_t PERM[6][3] = { {1,2,3}, {2,3,1}, {3,1,2}, {1,3,2}, {3,2,1}, {2,1,3} };  /* first 3 even */
    float best = 1e30f, second = 1e30f;
    for (int p = 0; p < 6; p++) {
        for (int sg = 0; sg < 8; sg++) {
            int neg = (sg & 1) + ((sg >> 1) & 1) + ((sg >> 2) & 1);
            if (((neg & 1) != 0) != (p >= 3)) continue;       /* rotations only, no mirror images */
            int8_t map[3];
            for (int k = 0; k < 3; k++) map[k] = (int8_t)(((sg >> k) & 1) ? -PERM[p][k] : PERM[p][k]);
            float cost = 0.0f;
            for (uint32_t i = 1; i < N; i++) {
                float mid[3], d[3], rm[3], rd[3], w[3], e[3];
                for (int k = 0; k < 3; k++) {
                    mid[k] = 0.5f * (n->cm[i][k] + n->cm[i - 1][k]) - cal.offs[k];
                    d[k]   = n->cm[i][k] - n->cm[i - 1][k];
                    w[k]   = n->cw[i][k] / DEG;
                }
                remap(map, mid, rm);
                remap(map, d, rd);
                cross(rm, w, e);                              /* expected change = m x (w dt) */
                for (int k = 0; k < 3; k++) cost += (rd[k] - e[k]) * (rd[k] - e[k]);
            }
            if (cost < best) { second = best; best = cost; memcpy(cal.map, map, sizeof cal.map); }
            else if (cost < second) second = cost;
        }
    }
    if (best > 0.5f * second) { n->cal_state = NAV_CAL_FAIL_FIELD; return; }

    cal.north_deg = n->cal.north_deg;
    n->cal = cal;
    n->cal_valid = true;
    n->have_mag = false;                                      /* jump straight to the new heading */
    n->cal_state = NAV_CAL_OK;
}

/* ---- floors --------------------------------------------------------------------- */
void nav_floor_reset(nav_t *n) { n->p_ref = n->p_f; }

int nav_press(nav_t *n, float hpa)
{
    if (!n->p_init) { n->p_f = n->p_ref = hpa; n->p_init = true; return 0; }
    n->p_f += 0.35f * (hpa - n->p_f);
    float d = n->p_f - n->p_ref;
    if (d < -FLOOR_TRIG) { n->p_ref -= FLOOR_HPA; return 1; }
    if (d >  FLOOR_TRIG) { n->p_ref += FLOOR_HPA; return -1; }
    if (fabsf(d) < FLOOR_DRIFT) n->p_ref += 0.004f * d;
    return 0;
}
