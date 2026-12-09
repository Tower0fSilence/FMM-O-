/* SPDX-License-Identifier: MPL-2.0
 * FMM-O))): drone engine v0. See drone.h.
 * Signal: sub sine + detuned saw stack (voicing offsets) -> per-voice lowpass ->
 * preamp (exp drive) -> soft clip -> sag (envelope follower ducking) -> second
 * soft clip with a touch of even harmonic -> speaker lowpass + 20 Hz highpass ->
 * tremolo (L/R phase offset) -> air: two modulated feedback delays -> safety clip.
 * Everything is one-pole / polyBLEP cheap; no allocations, no divisions by
 * user-controlled values in the render loop. */
#include "drone.h"
#include "fastmath.h"

const char *const drone_voicing_name[DRONE_NVOICING] = {"POWER", "MAJOR", "MINOR", "OPEN"};

/* semitone offsets of the 4 saws per voicing; voice 0 is always the sub sine */
static const int8_t VOICING_OFF[DRONE_NVOICING][4] = {
    {0, 0, 7, 12},    /* POWER: root, root, fifth, octave */
    {0, 4, 7, 12},    /* MAJOR */
    {0, 3, 7, 12},    /* MINOR */
    {0, 7, 12, 19},   /* OPEN: root, fifth, octave, twelfth */
};
static const float VOICE_GAIN[DRONE_NVOICE] = {0.75f, 0.55f, 0.55f, 0.42f, 0.34f};

typedef struct {
    float phase;       /* 0..1 */
    float lp;          /* voice lowpass state */
} voice_t;

static voice_t voice[DRONE_NVOICE];
static float root_cur = 40.0f, root_tgt = 40.0f;      /* MIDI note, gliding */
static int voicing;
static drone_params_t par, par_tgt;
static float env_well;                                 /* swell envelope 0..1 */
static float sag;                                      /* slew follower of |preamp| */
static float spk_lp, spk_hp;                           /* speaker states */
static float trem_phase;
static float air_lp_l, air_lp_r;
#define AIR_N 4096u
static float air_buf[2][AIR_N];
static uint32_t air_w;
static float air_lfo;
static float level_env;

static float lp_coeff(float hz) { return 1.0f - fm_exp2f(-6.2831853f * hz / DRONE_SR * 1.442695f); }

/* polyBLEP band-limited saw, phase 0..1, dt = freq/SR */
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

static float soft_clip(float x)                       /* tanh, the fastmath one */
{
    return fm_tanhf(x);
}

void drone_init(void)
{
    uint32_t i;
    for (i = 0; i < DRONE_NVOICE; i++) {
        voice[i].phase = 0.0f;
        voice[i].lp = 0.0f;
    }
    root_cur = root_tgt = 40.0f;
    voicing = DRONE_V_POWER;
    par.gain = 0.65f; par.detune = 0.35f; par.trem_rate = 0.30f;
    par.trem_depth = 0.55f; par.air = 0.35f; par.swell = 0.35f;
    par_tgt = par;
    env_well = 0.0f; sag = 0.0f; spk_lp = 0.0f; spk_hp = 0.0f;
    trem_phase = 0.0f; air_lp_l = air_lp_r = 0.0f; air_w = 0; air_lfo = 0.0f;
    level_env = 0.0f;
    for (i = 0; i < AIR_N; i++)
        air_buf[0][i] = air_buf[1][i] = 0.0f;
}

void drone_params(const drone_params_t *p) { par_tgt = *p; }
void drone_set_root(float midi)
{
    if (midi < 12.0f) midi = 12.0f;
    if (midi > 72.0f) midi = 72.0f;
    root_tgt = midi;
}
void drone_set_voicing(int v)
{
    voicing = (v < 0) ? (DRONE_NVOICING - 1) : (v >= (int)DRONE_NVOICING) ? 0 : v;
}
float drone_root_midi(void) { return root_cur; }
float drone_level(void) { return level_env; }

void drone_render(float *lr, uint32_t n)
{
    uint32_t i, v;
    float det_cents, trem_hz, swell_attack, air_fb;
    float c_voice, c_spk, c_hp, c_sag_a, c_sag_r, c_env, c_glide;
    float c_airlp;

    /* parameters are read once per block and smoothed in-loop (zipper-free) */
    det_cents = 28.0f * par_tgt.detune;                       /* up to +-28 cents */
    trem_hz = 0.05f * fm_exp2f(par_tgt.trem_rate * 6.9069f);  /* 0.05..6 Hz */
    swell_attack = lp_coeff(1.0f / (0.05f + 5.95f * par_tgt.swell * par_tgt.swell));
    air_fb = 0.82f * par_tgt.air;
    c_voice = lp_coeff(2400.0f);
    c_spk = lp_coeff(2800.0f);
    c_hp = lp_coeff(20.0f);
    c_sag_a = lp_coeff(900.0f);
    c_sag_r = lp_coeff(6.0f);
    c_env = swell_attack;
    c_glide = lp_coeff(0.9f);                                 /* ~1.1 s root glide */
    c_airlp = lp_coeff(1800.0f);

    for (i = 0; i < n; i++) {
        float sum = 0.0f, x, y, wet_l, wet_r, idx_l, idx_r;
        uint32_t il, ir;
        int32_t k;

        par.gain += (par_tgt.gain - par.gain) * 0.002f;
        par.detune += (par_tgt.detune - par.detune) * 0.002f;
        par.trem_rate += (par_tgt.trem_rate - par.trem_rate) * 0.002f;
        par.trem_depth += (par_tgt.trem_depth - par.trem_depth) * 0.002f;
        par.air += (par_tgt.air - par.air) * 0.002f;
        par.swell += (par_tgt.swell - par.swell) * 0.002f;

        root_cur += (root_tgt - root_cur) * c_glide;
        env_well += (1.0f - env_well) * c_env;

        /* the stack: sub sine + voicing saws, detune pair on the two roots */
        for (v = 0; v < DRONE_NVOICE; v++) {
            float semi, freq, dt, s;
            if (v == 0) {
                semi = root_cur - 12.0f;
            } else {
                semi = root_cur + (float)VOICING_OFF[voicing][v - 1];
                if (v == 1) semi -= det_cents / 12.0f;
                if (v == 2) semi += det_cents / 12.0f;
            }
            freq = 440.0f * fm_exp2f((semi - 69.0f) / 12.0f);
            dt = freq / DRONE_SR;
            voice[v].phase += dt;
            if (voice[v].phase >= 1.0f) voice[v].phase -= 1.0f;
            s = (v == 0) ? fm_sinf(voice[v].phase * 6.2831853f) : saw_blep(voice[v].phase, dt);
            voice[v].lp += (s - voice[v].lp) * c_voice;
            sum += VOICE_GAIN[v] * voice[v].lp;
        }

        /* amp: drive -> clip -> sag -> clip with a breath of even harmonic */
        x = sum * (1.0f + 39.0f * par.gain * par.gain) * env_well;
        y = soft_clip(x * 0.85f);
        {
            float a = y < 0.0f ? -y : y;
            float c = (a > sag) ? c_sag_a : c_sag_r;
            sag += (a - sag) * c;
        }
        y *= 1.0f / (1.0f + 0.55f * sag);
        y = soft_clip(y * 1.6f + 0.045f * y * y) * 0.92f;

        /* speaker: dark lowpass, then a 20 Hz highpass kills DC/rumble only */
        spk_lp += (y - spk_lp) * c_spk;
        spk_hp += (spk_lp - spk_hp) * c_hp;
        y = spk_lp - spk_hp;

        /* tremolo: slow, L/R a quarter cycle apart for width */
        {
            float ph_l, g_l, g_r, depth;
            trem_phase += trem_hz / DRONE_SR;
            if (trem_phase >= 1.0f) trem_phase -= 1.0f;
            ph_l = trem_phase + 0.25f;
            if (ph_l >= 1.0f) ph_l -= 1.0f;
            depth = par.trem_depth;
            g_l = 1.0f - depth * (0.5f - 0.5f * fm_cosf(ph_l * 6.2831853f));
            g_r = 1.0f - depth * (0.5f - 0.5f * fm_cosf(trem_phase * 6.2831853f));

            /* air: modulated feedback delay, ~55/61 ms, lowpassed in the loop */
            air_lfo += 0.07f / DRONE_SR;
            if (air_lfo >= 1.0f) air_lfo -= 1.0f;
            {
                float mod = fm_sinf(air_lfo * 6.2831853f);
                idx_l = 2430.0f + 340.0f * mod;              /* ~55 ms at 44.1k */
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
            /* safety: a blown-up loop resets itself instead of latching DC */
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
