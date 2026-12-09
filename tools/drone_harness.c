/* SPDX-License-Identifier: MPL-2.0
 * FMM-O))): host harness for the drone engine (no platform). Renders 6 s at the
 * default panel and prints peak/RMS per 250 ms, so the sound can be regression
 * checked without an FM-1:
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
    p.trem_depth = 0.55f; p.air = 45.0f / 127.0f; p.swell = 0.35f;
    drone_params(&p);
    drone_set_root(40.0f);
    for (block = 0; block < 6 * 44100 / 256; block++) {
        uint32_t i;
        double pk = 0.0, ss = 0.0;
        drone_render(buf, 256);
        for (i = 0; i < 512u; i++) {
            double a = fabs((double)buf[i]);
            if (!(a >= 0.0) || a > 4.0) bad = 1;
            if (a > pk) pk = a;
            ss += (double)buf[i] * buf[i];
        }
        if (pk > peak_all) peak_all = pk;
        if (block % 44 == 0)
            printf("t=%4.2fs peak=%.3f rms=%.3f level=%.3f\n",
                   block * 256 / 44100.0, pk, sqrt(ss / 512.0), drone_level());
    }
    printf("peak_all=%.3f finite=%d root=%.1f\n", peak_all, !bad, drone_root_midi());
    return bad ? 1 : 0;
}
