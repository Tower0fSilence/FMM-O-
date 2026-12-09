/* SPDX-License-Identifier: MPL-2.0
 * FMM-O))): the drone engine, v2.
 *
 * Split keyboard, two sections, separate instrument palettes:
 *  - CHORD (left keys): 12 fixed voicings (doom metal / doom jazz / gagaku)
 *    in one of 9 profile timbres from 3 families (electric guitar,
 *    electric bass guitar, pad), plus a permanent sine sub-bass oscillator
 *    tracking the chord fundamental at f/2 or f/4 (switchable). Sustains
 *    until changed; changes morph slowly per voice.
 *  - SOLO (right keys): a sustaining lead in one of 20 preset timbres
 *    (see docs/SOUND_PROFILES.md for the research behind each). Its pitch
 *    is indexed from a floor that is
 *    always at least one octave above the top chord voice:
 *        solo = chord_root + top_interval + 12 + key_index + 12*solo_oct
 *    (solo_oct 0..2), so the octave space between sections cannot collapse
 *    when the chord or its transpose changes.
 * Both feed one shared amp: drive -> soft clip -> sag -> clip -> cabinet IR
 * (mono FIR, switchable) -> 20 Hz highpass -> stereo tremolo -> room air.
 *
 * Generative chord evolution: a held chord is never static. Over minutes,
 * three incommensurate long LFOs (47/83/131 s) and slow random-walk drifts
 * move detune, brightness, drive and per-voice tuning; every ~18-50 s an
 * extension voice steps a semitone or two and glides there; and the room-air
 * feedback gain fades slowly in and out over the hold (triangle cycle of
 * fb_time seconds up, fb_time down; fb_time adjustable, 30 s minimum) —
 * feedback after some time, ebbing and swelling as in a real amp/room.
 * The chord identity never changes on its own: root and palette stay put
 * until the next key.
 */
#pragma once
#include <stdint.h>

#define DRONE_SR 44100.0f
#define DRONE_NCHORD 12
#define DRONE_LEFT_KEYS 12u        /* keys 0..11 chords, 12..26 solo */
#define DRONE_NCAB 6
#define DRONE_CAB_TAPS 1024u
#define DRONE_NCHORD_INST 9
#define DRONE_NSOLO_INST 20
#define DRONE_NVOWEL 5
#define DRONE_GROWL_INST 4         /* index of GROWL in drone_solo_inst_name */

extern const char *const drone_chord_name[DRONE_NCHORD];
extern const char *const drone_chord_cat[DRONE_NCHORD];
extern const char *const drone_cab_name[DRONE_NCAB];
extern const char *const drone_chord_inst_name[DRONE_NCHORD_INST];
extern const char *const drone_solo_inst_name[DRONE_NSOLO_INST];
extern const char *const drone_vowel_name[DRONE_NVOWEL];

typedef struct {
    float gain;        /* 0..1 amp drive */
    float detune;      /* 0..1 spread of detuned pairs, cents */
    float trem_rate;   /* 0..1 -> 0.02..0.8 Hz (very slow swell only) */
    float trem_depth;  /* 0..1 */
    float sub_vol;     /* 0..1 sub-bass oscillator level (0.5 = half, the default) */
    float rev_wet;     /* 0..0.4 granular reverb wet gain (0.12 = subtle, the default) */
    float fb_time;     /* seconds for room feedback to fade fully in (and out), >= 30 */
    float swell;       /* 0..1 chord attack 0.05..6 s */
    float solo_vol;    /* 0..1 solo voice level into the amp */
} drone_params_t;

void drone_init(void);
void drone_params(const drone_params_t *p);
void drone_set_chord(int idx);            /* 0..DRONE_NCHORD-1, wraps */
void drone_set_transpose(int semi);       /* chord roots, -12..+12 */
void drone_set_octave(int oct);           /* both sections, -1..+1 */
void drone_set_solo_key(int idx);         /* right-key index 0..28 from the floor */
void drone_set_solo_oct(int oct);         /* 0..2, extra octaves above the floor */
void drone_set_solo_abs(float midi);      /* MIDI: converted to a key index */
void drone_set_cab(int idx);              /* 0..DRONE_NCAB-1, crossfaded */
void drone_set_chord_inst(int idx);       /* 0..DRONE_NCHORD_INST-1 */
void drone_set_solo_inst(int idx);        /* 0..DRONE_NSOLO_INST-1 */
void drone_set_sub_div(int down_oct);     /* 1 = f/2, 2 = f/4 */
int drone_chord(void);
int drone_cab(void);
int drone_chord_inst(void);
int drone_solo_inst(void);
int drone_sub_div(void);
int drone_solo_oct(void);
int drone_solo_key(void);
void drone_set_growl_vowel(int idx);      /* 0..DRONE_NVOWEL-1, morphs */
void drone_cycle_growl_vowel(void);       /* next vowel, morphs */
int drone_growl_vowel(void);
float drone_solo_floor(void);             /* lowest allowed solo pitch (no solo_oct) */
float drone_solo_midi(void);              /* current solo target */
float drone_chord_root(void);             /* current chord root incl. transpose/octave */
float drone_hold_sec(void);               /* seconds the current chord has been held */
float drone_air_eff(void);                /* current effective air feedback gain 0..0.82 */
int drone_gen_delta(int voice);           /* generative semitone offset of chord voice 3/4 */
float drone_level(void);
/* render n stereo frames into interleaved float lr[2n], nominal range about -1..1 */
void drone_render(float *lr, uint32_t n);
