/**
 * Paradox 2180 - built-in music data (original compositions, see p2180_songs.c).
 *
 * A song is a list of bars. Each bar has a chord, an optional lead line and
 * the parts that play in it; bass, arpeggio and drums are generated from the
 * chord by the synth, so only the melody is written note by note.
 *
 *   chord: "Am", "F", "C", "G7", "Dm7", "Fmaj7", "Bm", "Esus4", "Bdim" ...
 *   lead : 16 tokens (16th notes): "A4" "C#5" "Bb4" note on, "-" hold, "." rest
 *   parts: B bass, A arpeggio, D drums, K kick+hats only, F drum fill, L lead
 */
#ifndef P2180_SONGS_H
#define P2180_SONGS_H

#include <stdint.h>

typedef struct { const char *chord; const char *lead; const char *parts; } syn_bar_t;

typedef enum { LW_PULSE = 0, LW_SAW, LW_TRI, LW_SINE } syn_lead_wave_t;

typedef struct {
    const char      *title;
    uint16_t         bpm;
    uint8_t          lead_wave;     /* syn_lead_wave_t */
    uint8_t          lead_duty;     /* % for pulse     */
    uint8_t          bass_style;    /* 0 eighths, 1 root-fifth, 2 long, 3 syncopated */
    uint8_t          arp_style;     /* 0 up 16ths, 1 up-down 8ths, 2 broken 8ths     */
    uint8_t          drum_style;    /* 0 four-on-floor, 1 backbeat, 2 half-time      */
    const syn_bar_t *bars;
    uint8_t          n_bars;
} syn_song_t;

extern const syn_song_t SYN_SONGS[];
extern const uint8_t    SYN_SONG_COUNT;
extern const char      *SYN_ARTIST;

#endif
