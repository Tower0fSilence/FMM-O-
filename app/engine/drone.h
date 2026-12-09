/* SPDX-License-Identifier: MPL-2.0
 * FMM-O))): the drone engine. Ultra-low detuned oscillator stack -> amp saturation
 * with sag -> speaker -> slow tremolo -> room-feedback "air". Always sounding:
 * there is no note-off; a new root glides, it does not retrigger.
 * Provisional v0 graph, kept in its own unit so the sound design can change
 * without touching the platform-facing app. */
#pragma once
#include <stdint.h>

#define DRONE_SR 44100.0f
#define DRONE_NVOICE 5u          /* sub sine + 4 polyBLEP saws */

enum { DRONE_V_POWER = 0, DRONE_V_MAJOR, DRONE_V_MINOR, DRONE_V_OPEN, DRONE_NVOICING };
extern const char *const drone_voicing_name[DRONE_NVOICING];

typedef struct {
    float gain;        /* 0..1 amp drive */
    float detune;      /* 0..1 spread of the paired root oscillators, cents */
    float trem_rate;   /* 0..1 -> 0.05..6 Hz */
    float trem_depth;  /* 0..1 */
    float air;         /* 0..1 room feedback amount (loop gain 0..0.82) */
    float swell;       /* 0..1 attack time 0.05..6 s */
} drone_params_t;

void drone_init(void);
void drone_params(const drone_params_t *p);   /* smoothed inside the render */
void drone_set_root(float midi);              /* glide target, MIDI note number */
void drone_set_voicing(int v);                /* 0..DRONE_NVOICING-1 */
float drone_root_midi(void);                  /* current (gliding) root */
float drone_level(void);                      /* output peak envelope, 0..~1 */
/* render n stereo frames into interleaved float lr[2n], nominal range about -1..1 */
void drone_render(float *lr, uint32_t n);
