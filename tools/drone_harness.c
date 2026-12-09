/* SPDX-License-Identifier: MPL-2.0
 * FMM-O))): host harness for the drone engine (no platform). Renders 10 s at the
 * default panel, switching chord, cabinet, solo note/instrument, chord
 * instrument and sub division (f/2 -> f/4) on the way, and prints peak/RMS per
 * 250 ms, so the sound can be regression checked without an FM-1:
 *   emcc -O2 -I ../fm1-base/include -I app/engine app/engine/drone.c tools/drone_harness.c -o /tmp/harness.js && node /tmp/harness.js
 */
#include <stdio.h>
#include <math.h>
#include "drone.h"

static float buf[2 * 256];

int main(void)
{
    drone_params_t p;
    int block, bad = 0;
    double peak_all = 0.0;
    drone_init();
    p.gain = 88.0f / 127.0f; p.detune = 45.0f / 127.0f; p.trem_rate = 38.0f / 127.0f;
    p.trem_depth = 0.55f; p.sub_vol = 64.0f / 127.0f; p.rev_wet = 0.12f; p.fb_time = 30.0f; p.swell = 0.35f; p.solo_vol = 96.0f / 127.0f;
    drone_params(&p);
    drone_set_chord(0);            /* E5, floor = 28+19+12 = 59 */
    drone_set_cab(0);
    drone_set_solo_key(0);
    for (block = 0; block < 10 * 44100 / 256; block++) {
        uint32_t i;
        double pk = 0.0, ss = 0.0;
        double t = block * 256 / 44100.0;
        if (block == 2 * 44100 / 256) drone_set_chord(9);          /* E-Clus1 */
        if (block == 3 * 44100 / 256) drone_set_cab(3);            /* BASS 8x10 */
        if (block == 4 * 44100 / 256) drone_set_solo_key(7);       /* solo up a fifth-ish */
        if (block == 5 * 44100 / 256) drone_set_solo_inst(4);      /* GROWL, vowel AH */
        if (block == 5 * 44100 / 256 + 22050 / 256) drone_set_growl_vowel(2);  /* morph to EE, +0.5 s */
        if (block == 6 * 44100 / 256) { drone_set_chord_inst(2); drone_set_sub_div(2); }  /* PAD + sub f/4 */
        if (block == 7 * 44100 / 256) drone_set_solo_oct(1);       /* solo +1 octave */
        if (block == 8 * 44100 / 256) drone_set_chord(5);          /* Dm13, floor rises */
        drone_render(buf, 256);
        for (i = 0; i < 512u; i++) {
            double a = fabs((double)buf[i]);
            if (!(a >= 0.0) || a > 4.0) bad = 1;
            if (a > pk) pk = a;
            ss += (double)buf[i] * buf[i];
        }
        if (pk > peak_all) peak_all = pk;
        if (block % 44 == 0)
            printf("t=%4.2fs peak=%.3f rms=%.3f level=%.3f chord=%d/%s cab=%d solo=%.0f key=%d oct=%d sub_down=%d vowel=%s\n",
                   t, pk, sqrt(ss / 512.0), drone_level(), drone_chord(),
                   drone_chord_inst_name[drone_chord_inst()], drone_cab(),
                   drone_solo_midi(), drone_solo_key(), drone_solo_oct(), drone_sub_div(),
                   drone_vowel_name[drone_growl_vowel()]);
    }
    printf("peak_all=%.3f finite=%d\n", peak_all, !bad);
    /* preset sweep: every solo preset must stay finite and bounded */
    {
        int s, b;
        double pk_all = 0.0;
        for (s = 0; s < DRONE_NSOLO_INST; s++) {
            drone_set_solo_inst(s);
            drone_set_solo_key(5);
            for (b = 0; b < 4 * 44100 / 256; b++) {
                uint32_t i;
                drone_render(buf, 256);
                for (i = 0; i < 512u; i++) {
                    double a = fabs((double)buf[i]);
                    if (!(a >= 0.0) || a > 4.0) bad = 1;
                    if (a > pk_all) pk_all = a;
                }
            }
            printf("preset %2d %-10s ok\n", s, drone_solo_inst_name[s]);
        }
        printf("sweep peak=%.3f finite=%d\n", pk_all, !bad);
    }
    /* generative hold: one chord, three minutes, no interaction. The air
     * feedback must build with hold time and the voicing must evolve,
     * with everything finite and bounded throughout. */
    {
        int b;
        double pk_all = 0.0;
        drone_set_chord(1);              /* Em: shorter extensions, clear steps */
        for (b = 0; b < 180 * 44100 / 256; b++) {
            uint32_t i;
            double ss = 0.0;
            drone_render(buf, 256);
            for (i = 0; i < 512u; i++) {
                double a = fabs((double)buf[i]);
                if (!(a >= 0.0) || a > 4.0) bad = 1;
                if (a > pk_all) pk_all = a;
                ss += (double)buf[i] * buf[i];
            }
            if (b % (15 * 44100 / 256) == 0)
                printf("hold t=%3.0fs rms=%.3f aireff=%.3f gen3=%+d gen4=%+d\n",
                       drone_hold_sec(), sqrt(ss / 512.0), drone_air_eff(),
                       drone_gen_delta(3), drone_gen_delta(4));
        }
        printf("hold180 peak=%.3f finite=%d aireff=%.3f gen3=%+d gen4=%+d\n",
               pk_all, !bad, drone_air_eff(), drone_gen_delta(3), drone_gen_delta(4));
    }
    return bad ? 1 : 0;
}
