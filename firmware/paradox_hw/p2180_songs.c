/**
 * Paradox 2180 - built-in music. Original compositions written for this
 * project; the synth arranges bass, arpeggio and drums from the chords.
 */
#include <stddef.h>
#include "p2180_songs.h"

const char *SYN_ARTIST = "Paradox 2180";

#define R NULL   /* no lead in this bar */

/* ---- 1. Edge City Nights - A minor, 108 bpm --------------------------- */
static const syn_bar_t S1[] = {
    { "Am", R, "BAK" }, { "F", R, "BAK" }, { "C", R, "BAK" }, { "G", R, "BAKF" },
    /* verse */
    { "Am", "E5 - - - D5 - C5 - D5 - E5 - - - A4 -",   "BADL" },
    { "F",  "C5 - - - A4 - C5 - F5 - E5 - C5 - - -",   "BADL" },
    { "C",  "E5 - - - G5 - E5 - D5 - C5 - D5 - E5 -",  "BADL" },
    { "G",  "D5 - - - - - - - B4 - C5 - D5 - - -",     "BADL" },
    { "Am", "E5 - - - D5 - C5 - D5 - E5 - - - A5 -",   "BADL" },
    { "F",  "G5 - F5 - E5 - C5 - A4 - C5 - F5 - - -",  "BADL" },
    { "C",  "E5 - G5 - C6 - - - B5 - G5 - E5 - - -",   "BADL" },
    { "G",  "D5 - - - - - B4 - G4 - - - . . . .",      "BADLF" },
    /* chorus */
    { "Am", "A5 - - - - - G5 - E5 - - - C5 - E5 -",    "BADL" },
    { "F",  "F5 - - - - - E5 - C5 - - - A4 - C5 -",    "BADL" },
    { "C",  "G5 - - - - - E5 - G5 - C6 - - - B5 -",    "BADL" },
    { "G",  "B5 - - - A5 - G5 - D5 - - - . . G5 -",    "BADL" },
    { "Am", "A5 - - - - - B5 - C6 - B5 - A5 - E5 -",   "BADL" },
    { "F",  "F5 - - - A5 - - - C6 - - - A5 - F5 -",    "BADL" },
    { "C",  "G5 - E5 - C5 - E5 - G5 - - - E5 - G5 -",  "BADL" },
    { "G",  "B5 - - - - - - - D6 - - - - - . .",       "BADLF" },
    /* outro */
    { "Am", R, "BAK" }, { "F", R, "BAK" }, { "C", R, "BA" },
    { "Am", "A4 - - - - - - - - - - - - - - -",        "BL" },
};

/* ---- 2. Neon Patrol - E minor, 138 bpm -------------------------------- */
static const syn_bar_t S2[] = {
    { "Em", R, "BD" }, { "C", R, "BD" }, { "D", R, "BD" }, { "Bm", R, "BDF" },
    /* verse */
    { "Em", "E5 . E5 . G5 . E5 . B5 - - - A5 . G5 .",    "BDL" },
    { "C",  "E5 . E5 . G5 . E5 . C6 - - - B5 . G5 .",    "BDL" },
    { "D",  "F#5 . F#5 . A5 . F#5 . D6 - - - C6 . A5 .", "BDL" },
    { "Bm", "B5 - - - A5 - F#5 - D5 - - - . . . .",      "BDL" },
    { "Em", "E5 . E5 . G5 . E5 . B5 - - - A5 . G5 .",    "BDL" },
    { "C",  "C6 . B5 . G5 . E5 . G5 - - - E5 . C5 .",    "BDL" },
    { "D",  "D5 . F#5 . A5 . D6 . C6 - A5 - F#5 - D5 -", "BDL" },
    { "Bm", "F#5 - - - - - - - . . . . . . . .",         "BDLF" },
    /* break */
    { "Em", R, "BAK" }, { "C", R, "BAK" }, { "D", R, "BAK" }, { "Bm", R, "BAKF" },
    /* chorus */
    { "Em", "B5 - - - - - G5 - - - E5 - - - G5 -",       "BADL" },
    { "C",  "C6 - - - - - G5 - - - E5 - - - G5 -",       "BADL" },
    { "D",  "A5 - - - - - F#5 - - - D5 - - - F#5 -",     "BADL" },
    { "Bm", "B5 - - - D6 - - - C#6 - - - A5 - - -",      "BADL" },
    { "Em", "E6 - - - D6 - B5 - - - G5 - A5 - B5 -",     "BADL" },
    { "C",  "C6 - - - B5 - G5 - - - E5 - G5 - C6 -",     "BADL" },
    { "D",  "D6 - - - C6 - A5 - F#5 - A5 - D6 - - -",    "BADL" },
    { "Bm", "B5 - - - - - - - - - - - . . . .",          "BADLF" },
    { "Em", "E5 - - - - - - - - - - - - - - -",          "BL" },
};

/* ---- 3. Rust & Rain - D dorian, 86 bpm -------------------------------- */
static const syn_bar_t S3[] = {
    { "Dm7", R, "BA" }, { "G7", R, "BA" }, { "Dm7", R, "BA" }, { "G7", R, "BA" },
    /* A */
    { "Dm7",   "A4 - - - - - - - C5 - - - D5 - - -",     "BAL" },
    { "G7",    "B4 - - - - - - - . . G4 - A4 - B4 -",    "BAL" },
    { "Dm7",   "C5 - - - - - A4 - - - F4 - - - A4 -",    "BAL" },
    { "G7",    "G4 - - - - - - - - - - - . . . .",       "BAL" },
    { "Fmaj7", "A4 - - - C5 - - - E5 - - - - - D5 -",    "BADL" },
    { "Em7",   "E5 - - - - - D5 - B4 - - - G4 - - -",    "BADL" },
    { "Dm7",   "F5 - - - E5 - - - D5 - - - C5 - A4 -",   "BADL" },
    { "G7",    "B4 - - - - - - - - - - - - - - -",       "BADLF" },
    /* B */
    { "Dm7",   "D5 - F5 - A5 - - - G5 - F5 - E5 - - -",  "BADL" },
    { "G7",    "D5 - - - B4 - - - G4 - - - B4 - D5 -",   "BADL" },
    { "Dm7",   "F5 - - - E5 - D5 - C5 - - - A4 - - -",   "BADL" },
    { "G7",    "B4 - - - D5 - - - F5 - - - E5 - D5 -",   "BADL" },
    { "Fmaj7", "C5 - - - E5 - - - A5 - - - G5 - E5 -",   "BADL" },
    { "Em7",   "G5 - - - E5 - - - D5 - - - B4 - - -",    "BADL" },
    { "Dm7",   "A4 - - - C5 - D5 - F5 - - - E5 - C5 -",  "BADL" },
    { "G7",    "D5 - - - - - - - - - - - - - - -",       "BADLF" },
    /* outro */
    { "Dm7", R, "BA" }, { "G7", R, "BA" },
    { "Dm7", "D5 - - - - - - - - - - - - - - -",         "BAL" },
};

/* ---- 4. Last Signal - C major, 124 bpm -------------------------------- */
static const syn_bar_t S4[] = {
    { "C", R, "BAK" }, { "G", R, "BAK" }, { "Am", R, "BAK" }, { "F", R, "BAKF" },
    /* verse */
    { "C",  "G4 - C5 - E5 - G5 - - - E5 - C5 - - -",    "BADL" },
    { "G",  "D5 - - - B4 - D5 - G5 - - - F5 - D5 -",    "BADL" },
    { "Am", "E5 - - - C5 - E5 - A5 - - - G5 - E5 -",    "BADL" },
    { "F",  "F5 - - - E5 - D5 - C5 - - - A4 - - -",     "BADL" },
    { "C",  "G4 - C5 - E5 - G5 - C6 - - - B5 - G5 -",   "BADL" },
    { "G",  "B5 - - - A5 - G5 - D5 - - - G5 - - -",     "BADL" },
    { "Am", "A5 - G5 - E5 - C5 - E5 - G5 - A5 - - -",   "BADL" },
    { "F",  "F5 - - - - - - - E5 - D5 - C5 - - -",      "BADLF" },
    /* chorus */
    { "C",  "C6 - - - - - B5 - C6 - - - G5 - - -",      "BADL" },
    { "G",  "B5 - - - - - A5 - B5 - - - G5 - - -",      "BADL" },
    { "Am", "A5 - - - - - G5 - A5 - - - E5 - - -",      "BADL" },
    { "F",  "F5 - - - A5 - - - C6 - - - A5 - - -",      "BADL" },
    { "C",  "E6 - - - D6 - C6 - - - G5 - C6 - - -",     "BADL" },
    { "G",  "D6 - - - C6 - B5 - - - G5 - D6 - - -",     "BADL" },
    { "Am", "C6 - - - B5 - A5 - E5 - A5 - C6 - - -",    "BADL" },
    { "F",  "A5 - - - G5 - F5 - - - - - G5 - - -",      "BADLF" },
    { "C",  "C6 - - - - - - - - - - - - - - -",         "BAL" },
};

const syn_song_t SYN_SONGS[] = {
    { "Edge City Nights", 108, LW_PULSE, 25, 3, 0, 0, S1, sizeof S1 / sizeof *S1 },
    { "Neon Patrol",      138, LW_SAW,   50, 0, 2, 1, S2, sizeof S2 / sizeof *S2 },
    { "Rust & Rain",       86, LW_TRI,   50, 2, 1, 2, S3, sizeof S3 / sizeof *S3 },
    { "Last Signal",      124, LW_PULSE, 50, 1, 0, 0, S4, sizeof S4 / sizeof *S4 },
};
const uint8_t SYN_SONG_COUNT = sizeof SYN_SONGS / sizeof *SYN_SONGS;
