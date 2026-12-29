/**
 * Paradox 2180 - sound synthesizer. See p2180_synth.h.
 *
 * 9 voices, float math, no libm:
 *   0 lead  1 arp  2 bass  3 kick  4 snare  5 hat   (music)
 *   6,7 effects (two at a time, oldest is replaced)
 *   8 safety: anti-theft siren or SOS Morse beacon
 * Pulse and saw use polyBLEP so they stay clean on a small speaker at 16 kHz.
 */
#include <stddef.h>
#include <string.h>
#include "p2180_synth.h"
#include "p2180_songs.h"

enum { W_OFF = 0, W_PULSE, W_SAW, W_TRI, W_SINE, W_NOISE };
enum { V_LEAD = 0, V_ARP, V_BASS, V_KICK, V_SNARE, V_HAT, V_FX0, V_FX1, V_SAFE, N_VOICES };
enum { ST_OFF = 0, ST_ATT, ST_DEC, ST_REL };

typedef struct {
    uint8_t  wave, stage;
    float    phase, inc, slide;          /* inc in cycles/sample, *= slide each sample */
    float    duty;
    float    env, att, dec, sus, rel;    /* att: +step, dec/rel: multipliers */
    float    gain;
    uint32_t gate;                       /* samples until release, 0 = held */
    float    noise;
    uint32_t lfsr;
    float    vib_ph, vib_depth;          /* lead vibrato */
    uint32_t age;
} voice_t;

typedef struct { uint8_t wave; uint16_t f0, f1, ms; uint8_t vol; } blip_t;
typedef struct { blip_t b[6]; uint8_t n; } sfx_def_t;

/* ---- tiny math (no libm) -------------------------------------------------- */
static float f_abs(float x) { return x < 0.0f ? -x : x; }

static float f_ln(float x)                     /* x > 0 */
{
    int e = 0;
    while (x > 2.0f)  { x *= 0.5f; e++; }
    while (x < 1.0f)  { x *= 2.0f; e--; }
    float y = (x - 1.0f) / (x + 1.0f), y2 = y * y;
    float s = y * (2.0f + y2 * (0.6666667f + y2 * (0.4f + y2 * 0.2857143f)));
    return s + (float)e * 0.6931472f;
}

static float f_exp(float x)                    /* small |x| typical */
{
    int k = 0;
    while (x > 0.5f)  { x -= 0.6931472f; k++; }
    while (x < -0.5f) { x += 0.6931472f; k--; }
    float r = 1.0f + x * (1.0f + x * (0.5f + x * (0.1666667f + x * (0.0416667f + x * 0.0083333f))));
    while (k > 0) { r *= 2.0f; k--; }
    while (k < 0) { r *= 0.5f; k++; }
    return r;
}

static float f_sin2pi(float t)                 /* sin(2*pi*t), t in [0,1) */
{
    float x = t < 0.5f ? t : t - 1.0f;         /* -0.5..0.5 */
    float y = 8.0f * x - 16.0f * x * f_abs(x); /* parabola */
    return 0.225f * (y * f_abs(y) - y) + y;
}

static float blep(float t, float dt)
{
    if (t < dt)        { t /= dt; return t + t - t * t - 1.0f; }
    if (t > 1.0f - dt) { t = (t - 1.0f) / dt; return t * t + t + t + 1.0f; }
    return 0.0f;
}

/* ---- state ------------------------------------------------------------------ */
static uint32_t s_rate = 16000;
static voice_t  V[N_VOICES];
static float    s_vol = 0.36f;              /* (60 %)^2 */
static float    s_lp;                       /* output low-pass state */
static float    s_duck = 1.0f;              /* music/effects gain while safety sound runs */

static float midi_hz(int m)
{
    static const float SEMI[12] = { 1.0f, 1.0594631f, 1.1224620f, 1.1892071f, 1.2599210f, 1.3348399f,
                                    1.4142136f, 1.4983071f, 1.5874011f, 1.6817928f, 1.7817974f, 1.8877486f };
    int o = m / 12 - 5;                         /* m=60 -> C4 = 261.63 */
    float f = 261.62557f * SEMI[m % 12];
    while (o > 0) { f *= 2.0f; o--; }
    while (o < 0) { f *= 0.5f; o++; }
    return f;
}

static float ms_samples(float ms) { float n = ms * (float)s_rate * 0.001f; return n < 1.0f ? 1.0f : n; }
static float mul_for(float ms)    { return f_exp(-1.0f / ms_samples(ms)); }      /* 1/e per ms */

static void voice_on(voice_t *v, uint8_t wave, float hz, float a_ms, float d_ms, float sus,
                     float r_ms, float gain, float gate_ms)
{
    v->wave  = wave;
    v->inc   = hz / (float)s_rate;
    v->slide = 1.0f;
    v->att   = 1.0f / ms_samples(a_ms);
    v->dec   = mul_for(d_ms);
    v->sus   = sus;
    v->rel   = mul_for(r_ms);
    v->gain  = gain;
    v->gate  = gate_ms > 0.0f ? (uint32_t)ms_samples(gate_ms) : 0U;
    v->stage = ST_ATT;
    v->age   = 0;
    if (wave == W_NOISE && !v->lfsr) v->lfsr = 0xACE1u;
}

static void voice_slide_to(voice_t *v, float hz, float ms)
{
    float target = hz / (float)s_rate;
    if (v->inc <= 0.0f || target <= 0.0f) return;
    v->slide = f_exp(f_ln(target / v->inc) / ms_samples(ms));
}

static float voice_tick(voice_t *v)
{
    if (v->stage == ST_OFF) return 0.0f;

    switch (v->stage) {                        /* envelope */
    case ST_ATT: v->env += v->att; if (v->env >= 1.0f) { v->env = 1.0f; v->stage = ST_DEC; } break;
    case ST_DEC:
        v->env = v->sus + (v->env - v->sus) * v->dec;
        if (v->sus <= 0.0f && v->env < 0.0003f) { v->stage = ST_OFF; v->env = 0.0f; return 0.0f; }
        break;
    case ST_REL: v->env *= v->rel; if (v->env < 0.0003f) { v->stage = ST_OFF; v->env = 0.0f; return 0.0f; } break;
    }
    if (v->gate && --v->gate == 0U) v->stage = ST_REL;

    float dt = v->inc;
    if (v->vib_depth > 0.0f && v->age > s_rate / 6U) {
        v->vib_ph += 5.5f / (float)s_rate;
        if (v->vib_ph >= 1.0f) v->vib_ph -= 1.0f;
        dt *= 1.0f + v->vib_depth * f_sin2pi(v->vib_ph);
    }
    v->age++;
    float t = v->phase, o;
    switch (v->wave) {
    case W_PULSE: {
        o = t < v->duty ? 1.0f : -1.0f;
        o += blep(t, dt);
        float t2 = t - v->duty; if (t2 < 0.0f) t2 += 1.0f;
        o -= blep(t2, dt);
        break; }
    case W_SAW:   o = 2.0f * t - 1.0f - blep(t, dt); break;
    case W_TRI:   o = 4.0f * f_abs(t - 0.5f) - 1.0f; break;
    case W_SINE:  o = f_sin2pi(t); break;
    case W_NOISE: o = v->noise; break;
    default:      o = 0.0f; break;
    }
    t += dt;
    if (t >= 1.0f) {
        t -= 1.0f;
        if (v->wave == W_NOISE) {               /* new random level each cycle */
            uint32_t l = v->lfsr;
            l ^= l << 13; l ^= l >> 17; l ^= l << 5;
            v->lfsr = l;
            v->noise = (float)(int32_t)(l & 0xFFFFu) / 32768.0f - 1.0f;
        }
    }
    v->phase = t;
    v->inc *= v->slide;
    return o * v->env * v->gain;
}

/* ---- effects ------------------------------------------------------------------ */
#define B(w, a, b, ms, vol) { w, a, b, ms, vol }
#define GAP(ms)             { W_OFF, 0, 0, ms, 0 }
static const sfx_def_t SFX[SYN_SFX__N] = {
    [SYN_SFX_TAP]     = { { B(W_SINE, 2600, 1700, 14, 45) }, 1 },
    [SYN_SFX_KEY]     = { { B(W_PULSE, 1400, 1400, 22, 40) }, 1 },
    [SYN_SFX_OK]      = { { B(W_PULSE, 1047, 1047, 70, 55), B(W_PULSE, 1568, 1568, 120, 55) }, 2 },
    [SYN_SFX_ERROR]   = { { B(W_PULSE, 196, 185, 120, 70), GAP(50), B(W_PULSE, 196, 165, 200, 70) }, 3 },
    [SYN_SFX_ARM]     = { { B(W_TRI, 659, 659, 80, 80), B(W_TRI, 880, 880, 80, 80), B(W_TRI, 1319, 1319, 160, 80) }, 3 },
    [SYN_SFX_DISARM]  = { { B(W_TRI, 1319, 1319, 80, 80), B(W_TRI, 880, 880, 80, 80), B(W_TRI, 659, 659, 160, 80) }, 3 },
    [SYN_SFX_PICKUP]  = { { B(W_SAW, 900, 1800, 150, 70), GAP(60), B(W_SAW, 900, 1800, 150, 70) }, 3 },
    [SYN_SFX_ALERT]   = { { B(W_PULSE, 2093, 2093, 90, 75), GAP(60), B(W_PULSE, 2093, 2093, 90, 75),
                            GAP(60), B(W_PULSE, 2093, 2093, 160, 75) }, 5 },
    [SYN_SFX_WARN]    = { { B(W_TRI, 880, 880, 160, 80), B(W_TRI, 660, 660, 240, 80) }, 2 },
    [SYN_SFX_COUNT]   = { { B(W_SINE, 1000, 1000, 60, 70) }, 1 },
    [SYN_SFX_LISTEN]  = { { B(W_SINE, 784, 1175, 90, 60), B(W_SINE, 1175, 1175, 80, 60) }, 2 },
    [SYN_SFX_SHUTTER] = { { B(W_NOISE, 6000, 6000, 25, 70), GAP(30), B(W_NOISE, 3000, 3000, 35, 60) }, 3 },
    [SYN_SFX_BOOT]    = { { B(W_TRI, 523, 523, 110, 70), B(W_TRI, 659, 659, 110, 70), B(W_TRI, 784, 784, 110, 70),
                            B(W_TRI, 1047, 1047, 420, 70) }, 4 },
};

typedef struct { const sfx_def_t *def; uint8_t idx; uint32_t left; } fx_t;
static fx_t s_fx[2];
static uint8_t s_fx_next;

static void fx_start_blip(fx_t *f, voice_t *v)
{
    const blip_t *b = &f->def->b[f->idx];
    f->left = (uint32_t)ms_samples((float)b->ms);
    if (b->wave == W_OFF) { v->stage = ST_REL; return; }
    float len = (float)b->ms;
    voice_on(v, b->wave, (float)b->f0, 1.5f, len * 0.6f, 0.75f, 12.0f, (float)b->vol / 100.0f, len);
    v->duty = 0.5f;
    if (b->f1 != b->f0) voice_slide_to(v, (float)b->f1, len);
}

static void fx_tick(void)
{
    for (int i = 0; i < 2; i++) {
        fx_t *f = &s_fx[i];
        if (!f->def) continue;
        if (f->left && --f->left) continue;
        if (++f->idx >= f->def->n) { f->def = NULL; continue; }
        fx_start_blip(f, &V[V_FX0 + i]);
    }
}

void synth_sfx(syn_sfx_t s)
{
    if ((unsigned)s >= SYN_SFX__N || !SFX[s].n) return;
    int i = !s_fx[0].def ? 0 : !s_fx[1].def ? 1 : s_fx_next;
    s_fx_next = (uint8_t)(i ^ 1);
    s_fx[i].def = &SFX[s];
    s_fx[i].idx = 0;
    fx_start_blip(&s_fx[i], &V[V_FX0 + i]);
}

static sfx_def_t s_tone;
void synth_tone(uint16_t hz, uint16_t ms, uint8_t vol)
{
    s_tone.b[0] = (blip_t){ W_SINE, hz, hz, ms, vol > 100 ? 100 : vol };
    s_tone.n = 1;
    int i = !s_fx[0].def ? 0 : !s_fx[1].def ? 1 : s_fx_next;
    s_fx_next = (uint8_t)(i ^ 1);
    s_fx[i].def = &s_tone;
    s_fx[i].idx = 0;
    fx_start_blip(&s_fx[i], &V[V_FX0 + i]);
}

/* ---- safety sounds: siren and SOS ------------------------------------------- */
static bool     s_alarm, s_sos;
static float    s_siren_ph;
static uint32_t s_sos_left;
static uint8_t  s_sos_i;
static const uint8_t MORSE_SOS[] = { 1,1,1,1,1,3, 3,1,3,1,3,3, 1,1,1,1,1,7 };   /* on/off units */
#define SOS_UNIT_MS 200.0f                                                       /* same as flashlight */

static void safety_tick(void)
{
    voice_t *v = &V[V_SAFE];
    if (s_sos) {
        if (s_sos_left == 0U) {
            s_sos_left = (uint32_t)ms_samples(SOS_UNIT_MS * MORSE_SOS[s_sos_i]);
            if ((s_sos_i & 1U) == 0U) {
                voice_on(v, W_PULSE, 880.0f, 2.0f, 400.0f, 0.9f, 8.0f, 0.85f, 0.0f);
                v->duty = 0.5f;
            } else {
                v->stage = ST_REL;
            }
            s_sos_i = (uint8_t)((s_sos_i + 1U) % sizeof MORSE_SOS);
        }
        s_sos_left--;
    } else if (s_alarm) {
        if (v->stage == ST_OFF || v->stage == ST_REL) {
            voice_on(v, W_PULSE, 700.0f, 5.0f, 1000.0f, 1.0f, 30.0f, 0.9f, 0.0f);
            v->duty = 0.5f;
        }
        s_siren_ph += 1.1f / (float)s_rate;                  /* ~1.1 sweeps per second */
        if (s_siren_ph >= 1.0f) s_siren_ph -= 1.0f;
        float tri = 1.0f - 2.0f * f_abs(s_siren_ph - 0.5f) * 2.0f;   /* -1..1 */
        v->inc = (1150.0f + 450.0f * tri) / (float)s_rate;
        v->slide = 1.0f;
    } else if (v->stage != ST_OFF && v->stage != ST_REL) {
        v->stage = ST_REL;
    }
}

void synth_alarm(bool on) { s_alarm = on; s_siren_ph = 0.0f; }
void synth_sos(bool on)   { if (on && !s_sos) { s_sos_i = 0; s_sos_left = 0; } s_sos = on; }

/* ---- music ---------------------------------------------------------------------- */
static const char *DRUMS[3][3] = {     /* kick, snare, hat (16 steps) */
    { "x...x...x...x...", "....x.......x...", "..x...x...x...x." },   /* four-on-floor */
    { "x.....x.x.....x.", "....x.......x...", "x.x.x.x.x.x.x.x." },   /* backbeat      */
    { "x.........x.....", "........x.......", "x...x...x...x..." },   /* half-time     */
};
typedef struct { uint8_t step, kind, len; } bass_hit_t;       /* kind 0 root, 1 fifth, 2 octave */
static const bass_hit_t BASS[4][9] = {
    { {0,0,1},{2,0,1},{4,0,1},{6,0,1},{8,0,1},{10,0,1},{12,0,1},{14,0,1},{255,0,0} },
    { {0,0,3},{4,1,2},{6,0,2},{8,0,3},{12,1,2},{14,2,2},{255,0,0} },
    { {0,0,7},{8,1,6},{255,0,0} },
    { {0,0,2},{3,0,2},{6,0,2},{8,2,2},{11,0,2},{14,1,2},{255,0,0} },
};

static bool     s_playing;
static uint8_t  s_song, s_bar, s_step;
static float    s_step_len, s_step_acc;
static uint32_t s_song_samples;
static bool     s_changed = true;
static int8_t   s_lead[16];                     /* >0 note, 0 hold, -1 rest */
static int      s_root, s_tones[4], s_ntones;

static int parse_note(const char **p)
{
    static const int8_t L[7] = { 9, 11, 0, 2, 4, 5, 7 };   /* A..G */
    const char *s = *p;
    if (*s < 'A' || *s > 'G') return -1;
    int n = L[*s - 'A']; s++;
    if (*s == '#') { n++; s++; } else if (*s == 'b') { n--; s++; }
    int oct = 4;
    if (*s >= '0' && *s <= '9') { oct = *s - '0'; s++; }
    *p = s;
    return (oct + 1) * 12 + n;                              /* C4 = 60 */
}

static void parse_chord(const char *c)
{
    const char *p = c;
    int m = parse_note(&p);                                  /* no octave digit -> octave 4 */
    s_root = (m < 0 ? 60 : m) % 12;
    static const int8_t MAJ[] = {0,4,7}, MIN[] = {0,3,7}, DOM7[] = {0,4,7,10}, MIN7[] = {0,3,7,10},
                        MAJ7[] = {0,4,7,11}, SUS4[] = {0,5,7}, DIM[] = {0,3,6};
    const int8_t *t = MAJ; int n = 3;
    if      (!strncmp(p, "maj7", 4)) { t = MAJ7; n = 4; }
    else if (!strncmp(p, "m7", 2))   { t = MIN7; n = 4; }
    else if (!strncmp(p, "sus4", 4)) { t = SUS4; n = 3; }
    else if (!strncmp(p, "dim", 3))  { t = DIM;  n = 3; }
    else if (*p == 'm')              { t = MIN;  n = 3; }
    else if (*p == '7')              { t = DOM7; n = 4; }
    for (int i = 0; i < n; i++) s_tones[i] = t[i];
    s_ntones = n;
}

static void parse_lead(const char *l)
{
    for (int i = 0; i < 16; i++) s_lead[i] = -1;
    if (!l) return;
    for (int i = 0; i < 16 && *l; i++) {
        while (*l == ' ') l++;
        if (*l == '-')      { s_lead[i] = 0; l++; }
        else if (*l == '.') { s_lead[i] = -1; l++; }
        else                { int n = parse_note(&l); s_lead[i] = (int8_t)(n < 0 ? -1 : n); }
        while (*l && *l != ' ') l++;
    }
}

static const syn_song_t *song(void) { return &SYN_SONGS[s_song]; }

static void song_start(uint8_t i)
{
    s_song = (uint8_t)(i % SYN_SONG_COUNT);
    s_bar = 0; s_step = 0;
    s_step_len = (float)s_rate * 60.0f / ((float)song()->bpm * 4.0f);
    s_step_acc = 0.0f;
    s_song_samples = 0;
    s_changed = true;
    for (int v = V_LEAD; v <= V_HAT; v++) V[v].stage = ST_OFF;
}

static void music_step(void)
{
    const syn_song_t *sg = song();
    const syn_bar_t  *b  = &sg->bars[s_bar];
    const char *pt = b->parts;
    bool pB = strchr(pt, 'B'), pA = strchr(pt, 'A'), pD = strchr(pt, 'D'), pK = strchr(pt, 'K'),
         pF = strchr(pt, 'F'), pL = strchr(pt, 'L');
    int st = s_step;
    float step_ms = s_step_len * 1000.0f / (float)s_rate;

    if (st == 0) { parse_chord(b->chord); parse_lead(pL ? b->lead : NULL); }

    if (pB) {                                   /* bass */
        for (const bass_hit_t *h = BASS[sg->bass_style]; h->step != 255; h++) {
            if (h->step != st) continue;
            int n = 48 + s_root + (h->kind == 1 ? 7 : h->kind == 2 ? 12 : 0);
            voice_on(&V[V_BASS], W_TRI, midi_hz(n), 3.0f, 180.0f, 0.55f, 40.0f, 0.42f, step_ms * h->len * 0.9f);
        }
    }
    if (pA) {                                   /* arpeggio */
        static const uint8_t UPDN[6] = { 0, 1, 2, 3, 2, 1 }, BROKEN[4] = { 0, 2, 1, 3 };
        int idx = -1;
        if (sg->arp_style == 0) idx = st % 4;
        else if ((st & 1) == 0) idx = sg->arp_style == 1 ? UPDN[(st / 2) % 6] : BROKEN[(st / 2) % 4];
        if (idx >= 0) {
            int semi = idx < s_ntones ? s_tones[idx] : 12;
            voice_on(&V[V_ARP], W_PULSE, midi_hz(60 + s_root + semi), 1.0f, 70.0f, 0.15f, 30.0f, 0.13f, step_ms * 0.8f);
            V[V_ARP].duty = 0.125f;
        }
    }
    if (pD || pK || pF) {                       /* drums */
        const char *const *d = DRUMS[sg->drum_style];
        bool fill = pF && st >= 12;
        if (d[0][st] == 'x' && !fill) {
            voice_on(&V[V_KICK], W_SINE, 170.0f, 0.5f, 90.0f, 0.0f, 40.0f, 0.75f, 0.0f);
            voice_slide_to(&V[V_KICK], 48.0f, 70.0f);
        }
        if ((pD && d[1][st] == 'x' && !fill) || fill) {
            voice_on(&V[V_SNARE], W_NOISE, 5500.0f, 0.5f, fill ? 40.0f : 70.0f, 0.0f, 30.0f, fill ? 0.28f : 0.34f, 0.0f);
        }
        if (d[2][st] == 'x' && !fill) {
            voice_on(&V[V_HAT], W_NOISE, 14000.0f, 0.3f, 18.0f, 0.0f, 10.0f, 0.10f, 0.0f);
        }
    }
    if (pL) {                                   /* lead */
        int n = s_lead[st];
        if (n > 0) {
            int len = 1;
            while (st + len < 16 && s_lead[st + len] == 0) len++;
            voice_t *v = &V[V_LEAD];
            uint8_t w = sg->lead_wave == LW_SAW ? W_SAW : sg->lead_wave == LW_TRI ? W_TRI :
                        sg->lead_wave == LW_SINE ? W_SINE : W_PULSE;
            float g = w == W_TRI || w == W_SINE ? 0.42f : w == W_SAW ? 0.22f : 0.26f;
            voice_on(v, w, midi_hz(n), 4.0f, 260.0f, 0.6f, 70.0f, g, step_ms * (float)len * 0.92f);
            v->duty = (float)sg->lead_duty / 100.0f;
            v->vib_depth = len >= 4 ? 0.006f : 0.0f;
            v->vib_ph = 0.0f;
        } else if (n < 0 && V[V_LEAD].stage != ST_OFF) {
            V[V_LEAD].stage = ST_REL;
        }
    } else if (st == 0 && V[V_LEAD].stage != ST_OFF) {
        V[V_LEAD].stage = ST_REL;
    }
}

static void music_tick(void)
{
    if (!s_playing) return;
    if (s_step_acc <= 0.0f) {
        music_step();
        s_step_acc += s_step_len;
        if (++s_step >= 16) {
            s_step = 0;
            if (++s_bar >= song()->n_bars) song_start((uint8_t)(s_song + 1));   /* next track */
        }
    }
    s_step_acc -= 1.0f;
    s_song_samples++;
}

void synth_music(syn_music_cmd_t cmd, uint8_t index)
{
    switch (cmd) {
    case SYN_PLAY:   if (!s_playing) { s_playing = true; s_changed = true; } break;
    case SYN_PAUSE:
        s_playing = false; s_changed = true;
        for (int v = V_LEAD; v <= V_HAT; v++) if (V[v].stage != ST_OFF) V[v].stage = ST_REL;
        break;
    case SYN_NEXT:   song_start((uint8_t)(s_song + 1)); s_playing = true; break;
    case SYN_PREV:
        if (s_song_samples > 3U * s_rate) song_start(s_song);              /* restart first */
        else song_start((uint8_t)(s_song + SYN_SONG_COUNT - 1));
        s_playing = true;
        break;
    case SYN_SELECT: song_start(index); s_playing = true; break;
    }
}

uint8_t     synth_song_count(void)        { return SYN_SONG_COUNT; }
const char *synth_song_title(uint8_t i)   { return i < SYN_SONG_COUNT ? SYN_SONGS[i].title : ""; }
const char *synth_song_artist(void)       { return SYN_ARTIST; }
uint32_t    synth_song_seconds(uint8_t i)
{
    if (i >= SYN_SONG_COUNT) return 0;
    return (uint32_t)((float)SYN_SONGS[i].n_bars * 16.0f * 60.0f / ((float)SYN_SONGS[i].bpm * 4.0f) + 0.5f);
}

bool synth_music_status(uint8_t *index, bool *playing, uint32_t *pos_s)
{
    bool c = s_changed;
    s_changed = false;
    if (index)   *index = s_song;
    if (playing) *playing = s_playing;
    if (pos_s)   *pos_s = s_song_samples / s_rate;
    return c;
}

/* ---- engine ----------------------------------------------------------------------- */
void synth_init(uint32_t sample_rate)
{
    memset(V, 0, sizeof V);
    memset(s_fx, 0, sizeof s_fx);
    for (int i = 0; i < N_VOICES; i++) { V[i].duty = 0.5f; V[i].lfsr = 0x1234567u + (uint32_t)i * 7919u; }
    s_rate = sample_rate ? sample_rate : 16000U;
    s_alarm = s_sos = false;
    s_playing = false;
    s_lp = 0.0f;
    song_start(0);
}

void synth_volume(uint8_t pct)
{
    float v = (float)(pct > 100 ? 100 : pct) / 100.0f;
    s_vol = v * v;
}

void synth_render(int16_t *out, uint32_t n)
{
    const float lp_a = 0.80f;                   /* ~6 kHz one-pole at 16 kHz: tames the edges */
    for (uint32_t i = 0; i < n; i++) {
        music_tick();
        fx_tick();
        safety_tick();

        float duck_target = (s_alarm || s_sos) ? 0.0f : 1.0f;
        s_duck += (duck_target - s_duck) * 0.002f;

        float mus = 0.0f, fx = 0.0f;
        for (int v = V_LEAD; v <= V_HAT; v++) mus += voice_tick(&V[v]);
        fx = voice_tick(&V[V_FX0]) + voice_tick(&V[V_FX1]);
        float safe = voice_tick(&V[V_SAFE]);

        float x = (mus * 0.85f + fx) * s_vol * s_duck + safe * 0.95f;
        if (x > 1.5f) x = 1.5f; else if (x < -1.5f) x = -1.5f;               /* soft clip */
        x = x - 0.148148f * x * x * x;
        s_lp += lp_a * (x - s_lp);
        int32_t y = (int32_t)(s_lp * 32000.0f);
        out[i] = (int16_t)(y > 32767 ? 32767 : y < -32768 ? -32768 : y);
    }
}
