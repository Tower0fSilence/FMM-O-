/* SPDX-License-Identifier: MPL-2.0
 * FMM-O))): the drone engine, v1.
 *
 * Two sections, matching the split keyboard:
 *  - CHORD (left keys): one of 12 fixed chord voicings (doom metal, doom
 *    jazz, gagaku/cluster), rendered by a sub sine + 4 detuned saws. A chord
 *    sustains until another is pressed; changes morph slowly per voice.
 *  - SOLO (right keys): a bowed lead (detuned saw pair + sub octave,
 *    delayed vibrato, fast glide). Also sustains until changed.
 * Both feed one shared amp: drive -> soft clip -> sag -> clip -> cabinet IR
 * (mono FIR convolution, switchable, crossfaded) -> 20 Hz highpass ->
 * stereo tremolo -> room air (modulated feedback delays) -> safety clip.
 * Nothing releases: there is no note-off in this instrument.
 */
#pragma once
#include <stdint.h>

#define DRONE_SR 44100.0f
#define DRONE_NCHORD 12
#define DRONE_LEFT_KEYS 12u        /* keys 0..11 chords, 12..26 solo */
#define DRONE_NCAB 6
#define DRONE_CAB_TAPS 512u

extern const char *const drone_chord_name[DRONE_NCHORD];
extern const char *const drone_chord_cat[DRONE_NCHORD];
extern const char *const drone_cab_name[DRONE_NCAB];

typedef struct {
    float gain;        /* 0..1 amp drive */
    float detune;      /* 0..1 spread of detuned pairs, cents */
    float trem_rate;   /* 0..1 -> 0.05..6 Hz */
    float trem_depth;  /* 0..1 */
    float air;         /* 0..1 room feedback amount (loop gain 0..0.82) */
    float swell;       /* 0..1 chord attack 0.05..6 s */
    float solo_vol;    /* 0..1 solo voice level into the amp */
} drone_params_t;

void drone_init(void);
void drone_params(const drone_params_t *p);
void drone_set_chord(int idx);            /* 0..DRONE_NCHORD-1, wraps */
void drone_set_transpose(int semi);       /* chord roots, -12..+12 */
void drone_set_octave(int oct);           /* both sections, -1..+1 */
void drone_set_solo(float midi);          /* target solo note (base, before octave) */
void drone_set_cab(int idx);              /* 0..DRONE_NCAB-1, crossfaded */
int drone_chord(void);
int drone_cab(void);
float drone_solo_midi(void);              /* current solo target incl. octave */
float drone_chord_root(void);             /* current chord root incl. transpose/octave */
float drone_level(void);                  /* output peak envelope */
/* render n stereo frames into interleaved float lr[2n], nominal range about -1..1 */
void drone_render(float *lr, uint32_t n);
