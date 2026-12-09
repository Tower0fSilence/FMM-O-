/* SPDX-License-Identifier: MPL-2.0
 * FMM-O))): drone engine v1. See drone.h for the graph.
 * Cheap throughout: polyBLEP saws, one-pole lowpasses, tanh soft clips from
 * fastmath, and one 512-tap mono cabinet FIR (22.6M MAC/s at 44.1 kHz;
 * doubled only during the ~23 ms crossfade when the cab changes).
 * The cabinet IRs are synthetic: at init, an impulse is run through each
 * cab's resonant transfer network (lowpass + two peaks), early reflections
 * are added, the tail is tapered, and the result is normalised to unity DC
 * gain so low drone level stays consistent across cabs. */
#include "drone.h"
#include "fastmath.h"

const char *const drone_chord_name[DRONE_NCHORD] = {
    "E5", "Em", "Eb5", "Asus4",                  /* doom metal */
    "Em9", "Dm13", "Fmaj9", "BbMaj7#11",         /* doom jazz */
    "D-Yo", "E-Clus1", "A-Clus2", "D-In",         /* gagaku / clusters */
};
const char *const drone_chord_cat[DRONE_NCHORD] = {
    "DOOM METAL", "DOOM METAL", "DOOM METAL", "DOOM METAL",
    "DOOM JAZZ", "DOOM JAZZ", "DOOM JAZZ", "DOOM JAZZ",
    "GAGAKU", "GAGAKU", "GAGAKU", "GAGAKU",
};
const char *const drone_cab_name[DRONE_NCAB] = {
    "MODEL-T 4x12", "V30 4x12", "GREENBACK 4x12",
    "BASS 8x10", "WOOD 2x12", "FLAT",
};

/* chord table: fixed roots (MIDI) and the 4 saw intervals above the root */
static const int8_t CHORD_ROOT[DRONE_NCHORD] = {28, 28, 27, 29, 28, 26, 29, 34, 26, 28, 29, 26};
static const int8_t CHORD_OFF[DRONE_NCHORD][4] = {
    {0, 7, 12, 19},    /* E5: root fifth oct twelfth */
    {0, 3, 7, 12},     /* Em */
    {0, 7, 12, 19},    /* Eb5 */
    {0, 5, 7, 12},     /* Asus4 */
    {0, 3, 10, 14},    /* Em9: b3 b7 9 */
    {0, 3, 10, 21},    /* Dm13: b3 b7 13 */
    {0, 4, 7, 14},     /* Fmaj9 */
    {0, 4, 11, 18},    /* BbMaj7#11 */
    {0, 2, 9, 12},     /* D-Yo (gagaku yo pentatonic colour) */
    {0, 1, 7, 12},     /* E-Clus1: semitone cluster */
    {0, 2, 6, 12},     /* A-Clus2: whole-step + tritone cluster */
    {0, 2, 3, 10},     /* D-In (gagaku in colour) */
};
static const float CHORD_GAIN[5] = {0.75f, 0.55f, 0.55f, 0.42f, 0.34f};   /* sub + 4 saws */
static const float SOLO_GAIN[3] = {0.32f, 0.50f, 0.50f};                  /* sub + 2 saws */

typedef struct {
    float phase;    /* 0..1 */
    float lp;       /* voice lowpass state */
    float semi;     /* current (gliding) semitone position */
} voice_t;

static voice_t chord_v[5], solo_v[3];
static int chord_idx, transpose_semi, global_oct, cab_idx;
static float solo_tgt = 41.0f;          /* F2 base for right key 12 */
static float solo_vib_env;              /* delayed-vibrato ramp 0..1 */
static drone_params_t par, par_tgt;
static float env_well, sag, spk_hp, trem_phase;
static float air_lp_l, air_lp_r, air_lfo, level_env;
#define AIR_N 4096u
static float air_buf[2][AIR_N];
static uint32_t air_w;

/* ------------------------------------------------------------- cabinet IR --- */
static float cab_ir[DRONE_NCAB][DRONE_CAB_TAPS];
static float cab_hist[DRONE_CAB_TAPS];       /* mono input history (ring) */
static uint32_t cab_pos;
static float cab_fade;                        /* 0 = on cab_idx only, else crossfading from cab_prev */
static int cab_prev;

typedef struct { float b0, b1, b2, a1, a2; } biquad_t;
static biquad_t bq_peak(float hz, float db, float q)
{
    float a = fm_exp2f(db * 0.0577623f);                    /* 10^(dB/40) */
    float w = 6.2831853f * hz / DRONE_SR;
    float al = fm_sinf(w) / (2.0f * q);
    float c = fm_cosf(w);
    biquad_t b;
    float a0 = 1.0f + al * a;
    b.b0 = (1.0f + al * a) / a0; b.b1 = (-2.0f * c) / a0; b.b2 = (1.0f - al * a) / a0;
    b.a1 = (-2.0f * c) / a0; b.a2 = (1.0f - al * a) / a0;
    return b;
}
static biquad_t bq_lp(float hz, float q)
{
    float w = 6.2831853f * hz / DRONE_SR;
    float al = fm_sinf(w) / (2.0f * q);
    float c = fm_cosf(w);
    biquad_t b;
    float a0 = 1.0f + al;
    b.b0 = ((1.0f - c) * 0.5f) / a0; b.b1 = (1.0f - c) / a0; b.b2 = b.b0;
    b.a1 = (-2.0f * c) / a0; b.a2 = (1.0f - al) / a0;
    return b;
}

static void cab_gen(void)
{
    static const float LP_HZ[DRONE_NCAB] = {3200, 5200, 3600, 2400, 3800, 8000};
    static const float P1[DRONE_NCAB][3] = {   /* freq, dB, Q */
        {180, 4, 1.2}, {2400, 5, 1.4}, {900, 5, 1.6}, {120, 6, 0.9}, {300, 6, 2.2}, {1000, 0, 1.0}};
    static const float P2[DRONE_NCAB][3] = {
        {900, 3, 1.0}, {3200, 3, 1.2}, {250, 2, 1.0}, {700, 2, 1.0}, {1500, -2, 1.0}, {1000, 0, 1.0}};
    uint32_t c, n;
    for (c = 0; c < DRONE_NCAB; c++) {
        biquad_t s1 = bq_peak(P1[c][0], P1[c][1], P1[c][2]);
        biquad_t s2 = bq_peak(P2[c][0], P2[c][1], P2[c][2]);
        biquad_t lp = bq_lp(LP_HZ[c], 0.7071f);
        float x1 = 0, x2 = 0, y1 = 0, y2 = 0;          /* peak 1 state */
        float u1 = 0, u2 = 0, v1 = 0, v2 = 0;          /* peak 2 state */
        float p1 = 0, p2 = 0, q1 = 0, q2 = 0;          /* lp state */
        float *ir = cab_ir[c];
        float sum = 0.0f;
        for (n = 0; n < DRONE_CAB_TAPS; n++) {
            float x = (n == 0) ? 1.0f : 0.0f;
            float y = s1.b0 * x + s1.b1 * x1 + s1.b2 * x2 - s1.a1 * y1 - s1.a2 * y2;
            float u, v;
            x2 = x1; x1 = x; y2 = y1; y1 = y;
            u = s2.b0 * y + s2.b1 * u1 + s2.b2 * u2 - s2.a1 * v1 - s2.a2 * v2;
            u2 = u1; u1 = y; v2 = v1; v1 = u;
            v = lp.b0 * u + lp.b1 * p1 + lp.b2 * p2 - lp.a1 * q1 - lp.a2 * q2;
            p2 = p1; p1 = u; q2 = q1; q1 = v;
            ir[n] = v;
        }
        /* early reflections: a few scaled, delayed copies */
        {
            static const uint16_t DLY[4] = {29, 71, 137, 251};
            static const float G[4] = {0.35f, 0.22f, 0.13f, 0.07f};
            uint32_t k, m;
            for (k = 0; k < 4u; k++)
                for (m = DLY[k]; m < DRONE_CAB_TAPS; m++)
                    ir[m] += G[k] * ir[m - DLY[k]] * (1.0f - (float)m / (float)DRONE_CAB_TAPS);
        }
        /* taper the tail so truncation does not ring, then unity DC gain */
        for (n = 0; n < DRONE_CAB_TAPS; n++) {
            if (n > DRONE_CAB_TAPS - 128u)
                ir[n] *= 1.0f - 0.75f * (float)(n - (DRONE_CAB_TAPS - 128u)) / 128.0f;
            sum += ir[n];
        }
        if (sum > 0.05f || sum < -0.05f) {
            float g = 1.0f / sum;
            for (n = 0; n < DRONE_CAB_TAPS; n++)
                ir[n] *= g;
        }
    }
}

static float cab_conv(const float *ir, float x)
{
    /* x is pushed by the caller before calling, once per sample */
    uint32_t t;
    float s = 0.0f;
    for (t = 0; t < DRONE_CAB_TAPS; t++)
        s += ir[t] * cab_hist[(cab_pos + DRONE_CAB_TAPS - t) & (DRONE_CAB_TAPS - 1u)];
    (void)x;
    return s;
}

/* ---------------------------------------------------------------- helpers --- */
static float lp_coeff(float hz) { return 1.0f - fm_exp2f(-6.2831853f * hz / DRONE_SR * 1.442695f); }

static float saw_blep(float phase, float dt)
{
    float y = 2.0f * phase - 1.0f;
    if (phase < dt) {
        float t = phase / dt;
        y += t + t - t * t - 1.0f;
    } else if (phase > 1.0f - dt) {
        float t = (phase - 1.0f) / dt;
        y += t + t + t * t + 1.0f;
    }
    return y;
}

static float soft_clip(float x) { return fm_tanhf(x); }

static float chord_target_semi(int v, float det_cents)
{
    float root = (float)CHORD_ROOT[chord_idx] + (float)(transpose_semi + 12 * global_oct);
    float semi;
    if (v == 0)
        return root - 12.0f;
    semi = root + (float)CHORD_OFF[chord_idx][v - 1];
    if (v == 1) semi -= det_cents / 12.0f;
    if (v == 2) semi += det_cents / 12.0f;
    return semi;
}

/* ------------------------------------------------------------------- API --- */
void drone_init(void)
{
    uint32_t i;
    int v;
    chord_idx = 0; transpose_semi = 0; global_oct = 0; cab_idx = 0; cab_prev = 0;
    solo_tgt = 41.0f;
    for (v = 0; v < 5; v++) {
        chord_v[v].phase = 0.0f; chord_v[v].lp = 0.0f;
        chord_v[v].semi = chord_target_semi(v, 0.0f);
    }
    for (v = 0; v < 3; v++) {
        solo_v[v].phase = 0.0f; solo_v[v].lp = 0.0f;
        solo_v[v].semi = solo_tgt + (v == 0 ? -12.0f : 0.0f);
    }
    cab_fade = 0.0f; cab_pos = 0;
    for (i = 0; i < DRONE_CAB_TAPS; i++)
        cab_hist[i] = 0.0f;
    cab_gen();
    solo_tgt = 41.0f; solo_vib_env = 0.0f;
    par.gain = 0.65f; par.detune = 0.35f; par.trem_rate = 0.30f;
    par.trem_depth = 0.55f; par.air = 0.35f; par.swell = 0.35f; par.solo_vol = 0.75f;
    par_tgt = par;
    env_well = 0.0f; sag = 0.0f; spk_hp = 0.0f;
    trem_phase = 0.0f; air_lp_l = air_lp_r = 0.0f; air_w = 0; air_lfo = 0.0f;
    level_env = 0.0f;
    for (i = 0; i < AIR_N; i++)
        air_buf[0][i] = air_buf[1][i] = 0.0f;
}

void drone_params(const drone_params_t *p) { par_tgt = *p; }
void drone_set_chord(int idx)
{
    chord_idx = ((idx % DRONE_NCHORD) + DRONE_NCHORD) % DRONE_NCHORD;
}
void drone_set_transpose(int semi)
{
    transpose_semi = semi < -12 ? -12 : semi > 12 ? 12 : semi;
}
void drone_set_octave(int oct) { global_oct = oct < -1 ? -1 : oct > 1 ? 1 : oct; }
void drone_set_solo(float midi)
{
    if (midi < 24.0f) midi = 24.0f;
    if (midi > 84.0f) midi = 84.0f;
    solo_tgt = midi;
    solo_vib_env = 0.0f;      /* vibrato blooms again on the new note */
}
void drone_set_cab(int idx)
{
    int c = ((idx % DRONE_NCAB) + DRONE_NCAB) % DRONE_NCAB;
    if (c == cab_idx)
        return;
    cab_prev = cab_idx;
    cab_idx = c;
    cab_fade = 1.0f;          /* crossfaded in the render over ~23 ms */
}
int drone_chord(void) { return chord_idx; }
int drone_cab(void) { return cab_idx; }
float drone_solo_midi(void) { return solo_tgt + 12.0f * (float)global_oct; }
float drone_chord_root(void)
{
    return (float)CHORD_ROOT[chord_idx] + (float)(transpose_semi + 12 * global_oct);
}
float drone_level(void) { return level_env; }

/* ----------------------------------------------------------------- render --- */
void drone_render(float *lr, uint32_t n)
{
    uint32_t i;
    int v;
    float det_cents, trem_hz, air_fb;
    float c_voice, c_solo_lp, c_hp, c_sag_a, c_sag_r, c_env, c_morph, c_solo_glide, c_airlp;

    det_cents = 28.0f * par_tgt.detune;
    trem_hz = 0.05f * fm_exp2f(par_tgt.trem_rate * 6.9069f);   /* 0.05..6 Hz */
    air_fb = 0.82f * par_tgt.air;
    c_voice = lp_coeff(2400.0f);
    c_solo_lp = lp_coeff(3200.0f);
    c_hp = lp_coeff(20.0f);
    c_sag_a = lp_coeff(900.0f);
    c_sag_r = lp_coeff(6.0f);
    c_env = lp_coeff(1.0f / (6.2831853f * (0.05f + 5.95f * par_tgt.swell * par_tgt.swell)));
    c_morph = lp_coeff(0.35f);        /* chord morph ~0.45 s per voice */
    c_solo_glide = lp_coeff(1.8f);    /* solo glide ~0.09 s */
    c_airlp = lp_coeff(1800.0f);

    for (i = 0; i < n; i++) {
        float sum = 0.0f, x, y, ssum = 0.0f;
        int32_t k;

        par.gain += (par_tgt.gain - par.gain) * 0.002f;
        par.detune += (par_tgt.detune - par.detune) * 0.002f;
        par.trem_rate += (par_tgt.trem_rate - par.trem_rate) * 0.002f;
        par.trem_depth += (par_tgt.trem_depth - par.trem_depth) * 0.002f;
        par.air += (par_tgt.air - par.air) * 0.002f;
        par.swell += (par_tgt.swell - par.swell) * 0.002f;
        par.solo_vol += (par_tgt.solo_vol - par.solo_vol) * 0.002f;

        env_well += (1.0f - env_well) * c_env;
        if (solo_vib_env < 1.0f)
            solo_vib_env += (1.0f - solo_vib_env) * lp_coeff(0.25f);

        /* chord stack */
        for (v = 0; v < 5; v++) {
            float tgt = chord_target_semi(v, 28.0f * par.detune);
            float freq, dt, s;
            chord_v[v].semi += (tgt - chord_v[v].semi) * c_morph;
            freq = 440.0f * fm_exp2f((chord_v[v].semi - 69.0f) / 12.0f);
            dt = freq / DRONE_SR;
            chord_v[v].phase += dt;
            if (chord_v[v].phase >= 1.0f) chord_v[v].phase -= 1.0f;
            s = (v == 0) ? fm_sinf(chord_v[v].phase * 6.2831853f) : saw_blep(chord_v[v].phase, dt);
            chord_v[v].lp += (s - chord_v[v].lp) * c_voice;
            sum += CHORD_GAIN[v] * chord_v[v].lp;
        }

        /* solo voice: sub octave + detuned saw pair, with blooming vibrato */
        {
            static float vib_phase;
            float vib_semi;
            vib_phase += 5.2f / DRONE_SR;
            if (vib_phase >= 1.0f) vib_phase -= 1.0f;
            vib_semi = solo_vib_env * 0.22f * fm_sinf(vib_phase * 6.2831853f) / 12.0f;  /* +-22 cents */
            for (v = 0; v < 3; v++) {
                float base = solo_tgt + 12.0f * (float)global_oct + (v == 0 ? -12.0f : 0.0f);
                float tgt = base
                    + (v == 1 ? -det_cents / 12.0f : 0.0f)
                    + (v == 2 ? det_cents / 12.0f : 0.0f);
                float freq, dt, s;
                if (v > 0)
                    tgt += vib_semi;
                solo_v[v].semi += (tgt - solo_v[v].semi) * c_solo_glide;
                freq = 440.0f * fm_exp2f((solo_v[v].semi - 69.0f) / 12.0f);
                dt = freq / DRONE_SR;
                solo_v[v].phase += dt;
                if (solo_v[v].phase >= 1.0f) solo_v[v].phase -= 1.0f;
                s = (v == 0) ? fm_sinf(solo_v[v].phase * 6.2831853f) : saw_blep(solo_v[v].phase, dt);
                solo_v[v].lp += (s - solo_v[v].lp) * c_solo_lp;
                ssum += SOLO_GAIN[v] * solo_v[v].lp;
            }
        }

        /* shared amp: chord + solo -> drive -> clip -> sag -> clip */
        x = (sum + par.solo_vol * ssum) * (1.0f + 39.0f * par.gain * par.gain) * env_well;
        y = soft_clip(x * 0.85f);
        {
            float a = y < 0.0f ? -y : y;
            float c = (a > sag) ? c_sag_a : c_sag_r;
            sag += (a - sag) * c;
        }
        y *= 1.0f / (1.0f + 0.55f * sag);
        y = soft_clip(y * 1.6f + 0.045f * y * y) * 0.92f;

        /* cabinet IR (mono), pushed into the shared history ring */
        cab_hist[cab_pos] = y;
        if (cab_fade > 0.0f) {
            float a = cab_conv(cab_ir[cab_prev], y);
            float b = cab_conv(cab_ir[cab_idx], y);
            float w = 1.0f - cab_fade;
            y = a * cab_fade + b * w;
            cab_fade -= 1.0f / 1024.0f;
            if (cab_fade < 0.0f) cab_fade = 0.0f;
        } else {
            y = cab_conv(cab_ir[cab_idx], y);
        }
        cab_pos = (cab_pos + 1u) & (DRONE_CAB_TAPS - 1u);

        /* 20 Hz highpass: kills DC, keeps the physical bottom */
        spk_hp += (y - spk_hp) * c_hp;
        y -= spk_hp;

        /* tremolo (stereo offset) + air, as before */
        {
            float ph_l, g_l, g_r, depth, wet_l, wet_r, idx_l, idx_r;
            uint32_t il, ir;
            trem_phase += trem_hz / DRONE_SR;
            if (trem_phase >= 1.0f) trem_phase -= 1.0f;
            ph_l = trem_phase + 0.25f;
            if (ph_l >= 1.0f) ph_l -= 1.0f;
            depth = par.trem_depth;
            g_l = 1.0f - depth * (0.5f - 0.5f * fm_cosf(ph_l * 6.2831853f));
            g_r = 1.0f - depth * (0.5f - 0.5f * fm_cosf(trem_phase * 6.2831853f));

            air_lfo += 0.07f / DRONE_SR;
            if (air_lfo >= 1.0f) air_lfo -= 1.0f;
            {
                float mod = fm_sinf(air_lfo * 6.2831853f);
                idx_l = 2430.0f + 340.0f * mod;
                idx_r = 2690.0f - 300.0f * mod;
            }
            il = (uint32_t)idx_l; ir = (uint32_t)idx_r;
            wet_l = air_buf[0][(air_w + AIR_N - il) & (AIR_N - 1u)];
            wet_r = air_buf[1][(air_w + AIR_N - ir) & (AIR_N - 1u)];
            air_lp_l += (wet_l - air_lp_l) * c_airlp;
            air_lp_r += (wet_r - air_lp_r) * c_airlp;
            air_buf[0][air_w] = y * g_l + air_fb * air_lp_l;
            air_buf[1][air_w] = y * g_r + air_fb * air_lp_r;
            air_w = (air_w + 1u) & (AIR_N - 1u);
            for (k = 0; k < 2; k++) {
                float s = air_buf[k][air_w];
                if (!(s > -4.0f && s < 4.0f)) {
                    uint32_t j;
                    for (j = 0; j < AIR_N; j++) air_buf[k][j] = 0.0f;
                    air_lp_l = air_lp_r = 0.0f;
                }
            }
            lr[2 * i] = soft_clip((y * g_l + 0.55f * par.air * air_lp_l) * 1.05f) * 0.9f;
            lr[2 * i + 1] = soft_clip((y * g_r + 0.55f * par.air * air_lp_r) * 1.05f) * 0.9f;
        }

        {
            float a = lr[2 * i] < 0.0f ? -lr[2 * i] : lr[2 * i];
            float b = lr[2 * i + 1] < 0.0f ? -lr[2 * i + 1] : lr[2 * i + 1];
            float m = a > b ? a : b;
            if (m > level_env) level_env = m;
            else level_env += (m - level_env) * 0.0004f;
            if (!(lr[2 * i] == lr[2 * i] && lr[2 * i + 1] == lr[2 * i + 1])) {
                drone_init();
                lr[2 * i] = lr[2 * i + 1] = 0.0f;
            }
        }
    }
}
