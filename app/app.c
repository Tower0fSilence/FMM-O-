/* SPDX-License-Identifier: MPL-2.0
 * Copyright (C) 2026 the FMM-O))) contributors (from the fm1-base template,
 * Copyright (C) 2026 Charles Vestal) */
/* FMM-O))): the app. The keyboard is split in two:
 *  - LEFT keys (0..11): fixed chords — doom metal, doom jazz, gagaku/cluster.
 *    A chord sustains until the next one is pressed.
 *  - RIGHT keys (12..26): solo notes indexed from a floor at least one
 *    octave above the top chord voice. Also sustain until changed; there
 *    are no releases in this instrument.
 * Instruments: FX button = chord timbre (guitar/bass/pad), SEL button =
 * solo timbre (7 voices), ENV button = sub-bass f/2 <-> f/4, LFO button =
 * solo octave up, GLO button = growl vowel (a new solo key also advances
 * it while GROWL is active), EDIT = cabinet (as SELECT).
 * Knobs: K1 GAIN, K2 DETUNE, K3 TREM, K4 AIR, SELECT = cabinet IR,
 * ALGO = solo level, PRESET = chord transpose semitone, OCT± = global
 * octave, HOME = reset transposes + first chord, SAVE = store the panel.
 * Sound lives in engine/drone.c. Part of the unity build (device/unity.c,
 * host/plat_host.c), after the platform: gfx.c and announce.c are in scope. */
#include "fastmath.h"

#define SET_MAGIC 0x464D4F37u            /* "FMO7" */
typedef struct {
    uint32_t magic;
    uint8_t gain, detune, trem, sub_vol, solo_vol;   /* panel values 0..127 (K4 = SUB level) */
    uint8_t cab, chord;
    uint8_t solo_key;                    /* right-key index from the solo floor, 0..28 */
    uint8_t chord_inst, solo_inst;       /* timbre indices (engine tables) */
    uint8_t sub_down;                    /* sub-bass oscillator: 1 = f/2, 2 = f/4 */
    uint8_t solo_oct;                    /* extra octaves above the floor, 0..2 */
    uint8_t growl_vowel;                 /* growl vowel shaper: 0..4 (AH EH EE OH OO) */
    uint8_t rev;                         /* granular reverb level: 0 off, 1 subtle (default), 2 more, 3 big */
    uint8_t fb_idx;                      /* feedback fade time index: 30/60/120/240/480 s (default 30 s) */
    int8_t transpose;                    /* chord root transpose, semitones -12..12 */
    int8_t goct;                         /* global octave -1..1 */
} settings_t;
static settings_t set;
static uint8_t set_dirty;
static volatile uint8_t panicked;

static const char *const ENC_NAME[NE] = {"SELECT", "ALGO", "PRESET", "K1", "K2", "K3", "K4"};
static const char *const PAR_NAME[4] = {"GAIN", "DETUNE", "TREM", "SUB"};
static const char *const REV_NAME[4] = {"OFF", "SUBTLE", "MORE", "BIG"};
static const float REV_WET[4] = {0.0f, 0.12f, 0.24f, 0.40f};
static const char *const FB_NAME[5] = {"30S", "60S", "120S", "240S", "480S"};
static const float FB_TIME[5] = {30.0f, 60.0f, 120.0f, 240.0f, 480.0f};

static int32_t clampi(int32_t v, int32_t lo, int32_t hi) { return v < lo ? lo : v > hi ? hi : v; }

/* ------------------------------------------------------------------ drone --- */
static void apply_panel(void)
{
    drone_params_t p;
    p.gain = (float)set.gain / 127.0f;
    p.detune = (float)set.detune / 127.0f;
    p.trem_rate = (float)set.trem / 127.0f;
    p.trem_depth = 0.10f;                /* subtle by default: drone first, tremolo is the knob's rate */
    p.sub_vol = (float)set.sub_vol / 127.0f;
    p.rev_wet = REV_WET[set.rev];
    p.fb_time = FB_TIME[set.fb_idx];
    p.swell = 0.55f;                     /* fixed slow bow-like attack (feedback bloom) */
    p.solo_vol = (float)set.solo_vol / 127.0f;
    drone_params(&p);
    drone_set_chord(set.chord);
    drone_set_solo_key(set.solo_key);
    drone_set_solo_oct(set.solo_oct);
    drone_set_chord_inst(set.chord_inst);
    drone_set_solo_inst(set.solo_inst);
    drone_set_growl_vowel(set.growl_vowel);   /* after solo key: restore, don't advance */
    drone_set_sub_div(set.sub_down);
    drone_set_transpose(set.transpose);
    drone_set_octave(set.goct);
    drone_set_cab(set.cab);
}

static void settings_defaults(void)
{
    set.magic = SET_MAGIC;
    set.gain = 88; set.detune = 45; set.trem = 38; set.sub_vol = 64; set.solo_vol = 96;
    set.cab = 0; set.chord = 0;
    set.solo_key = 0;
    set.chord_inst = 0; set.solo_inst = 0;
    set.sub_down = 1; set.solo_oct = 0; set.growl_vowel = 0;
    set.rev = 1;   /* subtle granular reverb by default */
    set.fb_idx = 0;   /* feedback fades in/out over 30 s by default */
    set.transpose = 0; set.goct = 0;
}
static void settings_load(void)
{
    if (plat_store_load(OBJ_SETTINGS, &set, sizeof set) != (int)sizeof set || set.magic != SET_MAGIC
        || set.gain > 127u || set.detune > 127u || set.trem > 127u || set.sub_vol > 127u || set.solo_vol > 127u
        || set.cab >= DRONE_NCAB || set.chord >= DRONE_NCHORD
        || set.solo_key > 28u || set.chord_inst >= DRONE_NCHORD_INST || set.solo_inst >= DRONE_NSOLO_INST
        || set.sub_down < 1u || set.sub_down > 2u || set.solo_oct > 2u || set.growl_vowel >= DRONE_NVOWEL || set.rev > 3u || set.fb_idx > 4u
        || set.transpose < -12 || set.transpose > 12 || set.goct < -1 || set.goct > 1)
        settings_defaults();
}

void app_init(void)
{
    drone_init();
    settings_load();
    apply_panel();
    panicked = 0;
}

/* ------------------------------------------------------------------- MIDI --- */
static volatile uint32_t midi_last, midi_last_port, midi_count;
static void midi_in(void)
{
    uint32_t pkt;
    int port;
    while (plat_midi_in(&pkt, &port)) {
        uint32_t st = (pkt >> 8) & 0xFFu, d1 = (pkt >> 16) & 0x7Fu, d2 = pkt >> 24;
        if (st != 0xF8u && st != 0xFEu) {
            midi_last = pkt;
            midi_last_port = (uint32_t)port;
            midi_count++;
        }
        if ((st & 0xF0u) == 0x90u && d2) {
            /* mirror the split: below C3 (48) picks a chord, above plays solo */
            if (d1 < 48u) {
                set.chord = (uint8_t)clampi((int32_t)d1 - 36, 0, DRONE_NCHORD - 1);
                set_dirty = 1;
                drone_set_chord(set.chord);
            } else {
                drone_set_solo_abs((float)d1);
                set.solo_key = (uint8_t)drone_solo_key();
                set_dirty = 1;
            }
        }
    }
}

void app_render(int32_t *lr, uint32_t n, uint32_t master_q12)
{
    static float buf[2 * 256];
    uint32_t i;
    float gain;
    if (panicked || n > 256u) {
        for (i = 0; i < 2u * n; i++)
            lr[i] = 0;
        return;
    }
    midi_in();
    drone_render(buf, n);
    gain = (float)master_q12 / 4096.0f * 7000000.0f;
    for (i = 0; i < n; i++) {
        lr[2 * i] = (int32_t)(buf[2 * i] * gain);
        lr[2 * i + 1] = (int32_t)(buf[2 * i + 1] * gain);
    }
}

void app_panic(void) { panicked = 1; }

/* --------------------------------------------------------------------- UI --- */
static struct {
    char msg[2][24];
    uint32_t msg_until;
    uint32_t keys, btn;
    uint8_t redraw;
    uint32_t boot_until;                 /* opening page until this ms (or first input) */
} ui;

static void text_cat(char *d, const char *s)
{
    while (*d) d++;
    while (*s) *d++ = *s++;
    *d = 0;
}
static void int_text(int32_t v, char *b)
{
    char t[12];
    int n = 0;
    uint32_t u = (uint32_t)(v < 0 ? -v : v);
    do { t[n++] = (char)('0' + u % 10u); } while ((u /= 10u) && n < 11);
    if (v < 0) *b++ = '-';
    while (n) *b++ = t[--n];
    *b = 0;
}

void app_say(const char *a, const char *b)
{
    char t[64];
    uint32_t i;
    for (i = 0; i < 23u && a && a[i]; i++) ui.msg[0][i] = a[i];
    ui.msg[0][i] = 0;
    for (i = 0; i < 23u && b && b[i]; i++) ui.msg[1][i] = b[i];
    ui.msg[1][i] = 0;
    ui.msg_until = plat_ms() + 1300u;
    ui.redraw = 1;
    if (ann_on()) {
        t[0] = 0;
        text_cat(t, ui.msg[0]);
        if (ui.msg[1][0]) { text_cat(t, " "); text_cat(t, ui.msg[1]); }
        ann_say(t, 0, ANN_NOW);
    }
}

static void note_name(int32_t note, char *b)
{
    static const char *const N[] = {"C", "C#", "D", "D#", "E", "F", "F#", "G", "G#", "A", "A#", "B"};
    char o[12];
    b[0] = 0;
    text_cat(b, N[note % 12]);
    int_text(note / 12 - 1, o);
    text_cat(b, o);
}
static void solo_text(char *t) { note_name((int32_t)(drone_solo_midi() + 0.5f), t); }

static void speak(void)
{
    char t[128], n[12];
    if (ann_on() && ann_where()) {
        solo_text(n);
        t[0] = 0;
        text_cat(t, APP_NAME ". CHORD ");
        text_cat(t, drone_chord_name[set.chord]);
        text_cat(t, " ");
        text_cat(t, drone_chord_cat[set.chord]);
        text_cat(t, ". CABINET ");
        text_cat(t, drone_cab_name[set.cab]);
        text_cat(t, ". REVERB ");
        text_cat(t, REV_NAME[set.rev]);
        text_cat(t, ". FEEDBACK FADE ");
        text_cat(t, FB_NAME[set.fb_idx]);
        text_cat(t, ". SOLO ");
        text_cat(t, drone_solo_inst_name[set.solo_inst]);
        if (set.solo_inst == DRONE_GROWL_INST) {
            text_cat(t, " ");
            text_cat(t, drone_vowel_name[set.growl_vowel]);
        }
        text_cat(t, " ");
        text_cat(t, n);
        ann_say(t, 0, ANN_NOW);
    }
    ann_tick(plat_ms());
}

static void pick_chord(int32_t idx)
{
    char n[24];
    set.chord = (uint8_t)(((idx % DRONE_NCHORD) + DRONE_NCHORD) % DRONE_NCHORD);
    set_dirty = 1;
    drone_set_chord(set.chord);
    n[0] = 0;
    text_cat(n, drone_chord_name[set.chord]);
    app_say(n, drone_chord_cat[set.chord]);
}
static void pick_solo(int32_t key_idx)
{
    char n[12];
    set.solo_key = (uint8_t)clampi(key_idx, 0, 28);
    drone_set_solo_key(set.solo_key);
    if (set.solo_inst == DRONE_GROWL_INST) {   /* each new sung note moves the vowel */
        drone_cycle_growl_vowel();
        set.growl_vowel = (uint8_t)drone_growl_vowel();
    }
    set_dirty = 1;
    solo_text(n);
    app_say("SOLO", n);
}
static void cycle_chord_inst(void)
{
    set.chord_inst = (uint8_t)((set.chord_inst + 1) % DRONE_NCHORD_INST);
    set_dirty = 1;
    drone_set_chord_inst(set.chord_inst);
    app_say("CHORD INST", drone_chord_inst_name[set.chord_inst]);
}
static void cycle_solo_inst(void)
{
    set.solo_inst = (uint8_t)((set.solo_inst + 1) % DRONE_NSOLO_INST);
    set_dirty = 1;
    drone_set_solo_inst(set.solo_inst);
    app_say("SOLO INST", drone_solo_inst_name[set.solo_inst]);
}
static void toggle_sub_div(void)
{
    char n[12];
    set.sub_down = (set.sub_down == 1) ? 2 : 1;
    set_dirty = 1;
    drone_set_sub_div(set.sub_down);
    n[0] = 0;
    text_cat(n, set.sub_down == 1 ? "F/2" : "F/4");
    app_say("SUB BASS", n);
}
static void cycle_solo_oct(void)
{
    char n[12];
    set.solo_oct = (uint8_t)((set.solo_oct + 1) % 3);
    set_dirty = 1;
    drone_set_solo_oct(set.solo_oct);
    int_text((int32_t)set.solo_oct, n);
    app_say("SOLO OCT", n);
}
static void cycle_cab(int32_t d)
{
    int32_t c = (int32_t)set.cab + d;
    char n[24];
    set.cab = (uint8_t)(((c % DRONE_NCAB) + DRONE_NCAB) % DRONE_NCAB);
    set_dirty = 1;
    drone_set_cab(set.cab);
    n[0] = 0;
    text_cat(n, drone_cab_name[set.cab]);
    app_say("CAB IR", n);
}
static void set_transpose(int32_t d)
{
    int32_t t = clampi((int32_t)set.transpose + d, -12, 12);
    char n[12];
    if (t == set.transpose)
        return;
    set.transpose = (int8_t)t;
    set_dirty = 1;
    drone_set_transpose((int)t);
    int_text(t, n);
    app_say("KEY", n);
}
static void set_global_oct(int32_t d)
{
    int32_t o = clampi((int32_t)set.goct + d, -1, 1);
    char n[12];
    if (o == set.goct)
        return;
    set.goct = (int8_t)o;
    set_dirty = 1;
    drone_set_octave((int)o);
    int_text(o, n);
    app_say("OCTAVE", n);
}

static void input(void)
{
    uint32_t keys = plat_keys(), btn = plat_buttons(), k;
    if (ui.boot_until && (keys || btn))
        ui.boot_until = 0;               /* any touch skips the opening page */
    int32_t e;
    for (k = 0; k < NKEYS; k++) {
        uint32_t bit = 1u << k;
        int32_t note;
        if ((keys & bit) && !(ui.keys & bit)) {
            if (k < DRONE_LEFT_KEYS) {          /* left: chords only */
                pick_chord((int32_t)k);
                note = (int32_t)(drone_chord_root() + 0.5f);
            } else {                            /* right: solo notes, indexed from the floor */
                pick_solo((int32_t)k - (int32_t)DRONE_LEFT_KEYS);
                note = (int32_t)(drone_solo_midi() + 0.5f);
            }
            plat_midi_send(0x09u | 0x90u << 8 | (uint32_t)clampi(note, 0, 127) << 16 | 100u << 24, TO_USB);
        } else if (!(keys & bit) && (ui.keys & bit)) {
            note = (k < DRONE_LEFT_KEYS) ? (int32_t)(drone_chord_root() + 0.5f)
                                         : (int32_t)(drone_solo_midi() + 0.5f);
            plat_midi_send(0x08u | 0x80u << 8 | (uint32_t)clampi(note, 0, 127) << 16, TO_USB);
            /* both sections sustain: a release changes nothing */
        }
    }
    for (k = 0; k < NB; k++) {
        uint32_t bit = 1u << k;
        if (!(btn & bit) || (ui.btn & bit))
            continue;
        if (k == B_FX)
            cycle_chord_inst();
        else if (k == B_SEL)
            cycle_solo_inst();
        else if (k == B_ENV)
            toggle_sub_div();
        else if (k == B_LFO)
            cycle_solo_oct();
        else if (k == B_GLO) {
            set.growl_vowel = (uint8_t)((set.growl_vowel + 1) % DRONE_NVOWEL);
            set_dirty = 1;
            drone_set_growl_vowel(set.growl_vowel);
            app_say("VOWEL", drone_vowel_name[set.growl_vowel]);
        }
        else if (k == B_EDIT)
            cycle_cab(1);
        else if (k == B_SEQ) {
            set.fb_idx = (uint8_t)((set.fb_idx + 1) % 5);
            set_dirty = 1;
            apply_panel();
            app_say("FB FADE", FB_NAME[set.fb_idx]);
        }
        else if (k == B_ARP) {
            set.rev = (uint8_t)((set.rev + 1) % 4);
            set_dirty = 1;
            apply_panel();
            app_say("REVERB", REV_NAME[set.rev]);
        }
        else if (k == B_OCTDN)
            set_global_oct(-1);
        else if (k == B_OCTUP)
            set_global_oct(1);
        else if (k == B_SAVE) {
            if (plat_store_save(OBJ_SETTINGS, &set, sizeof set) == 0) {
                set_dirty = 0;
                app_say("SAVED", "");
            } else {
                app_say("SAVE", "FAILED");
            }
        } else if (k == B_HOME) {
            set.transpose = 0;
            set.goct = 0;
            set_dirty = 1;
            drone_set_transpose(0);
            drone_set_octave(0);
            pick_chord(0);
            app_say("RESET", "");
        }
    }
    for (k = 0; k < NE; k++) {
        char t[12];
        uint8_t *parp;
        if ((e = plat_enc((int)k)) == 0)
            continue;
        ui.redraw = 1;
        if (k == EN_SELECT) {
            cycle_cab(e > 0 ? 1 : -1);
            continue;
        }
        if (k == EN_PRESET) {
            set_transpose(e > 0 ? 1 : -1);
            continue;
        }
        if (k == EN_ALGO) {
            set.solo_vol = (uint8_t)clampi((int32_t)set.solo_vol + 2 * (e > 0 ? 1 : -1), 0, 127);
            set_dirty = 1;
            apply_panel();
            int_text(set.solo_vol, t);
            app_say("SOLO VOL", t);
            continue;
        }
        parp = (k == EN_K1) ? &set.gain : (k == EN_K2) ? &set.detune
             : (k == EN_K3) ? &set.trem : &set.sub_vol;
        *parp = (uint8_t)clampi((int32_t)*parp + 2 * (e > 0 ? 1 : -1), 0, 127);
        set_dirty = 1;
        apply_panel();
        int_text(*parp, t);
        app_say(PAR_NAME[k - EN_K1], t);
    }
    if (keys != ui.keys || btn != ui.btn)
        ui.redraw = 1;
    ui.keys = keys;
    ui.btn = btn;
    plat_glow(1);
    plat_leds(btn | (set_dirty ? 1u << B_SAVE : 0u), keys);
}

void app_input_only(void) { input(); }

/* ------------------------------------------------------------- figures --- */
/* Cloaked guitarist silhouettes for the bottom corners (band 3, local coords,
 * origin at the figure's top-left, 46x64). Dark robe, slightly lighter
 * guitar, thin rim light. flip mirrors for the right corner. */
static void fig_rect(int32_t x, int32_t y, int32_t w, int32_t h, uint16_t c, int32_t ox, int32_t flip)
{
    cv_rect(flip ? ox + (46 - x - w) : ox + x, y, w, h, c);
}
static void fig_line(int32_t x0, int32_t y0, int32_t x1, int32_t y1, uint16_t c, int32_t ox, int32_t flip)
{
    cv_line(flip ? ox + 46 - x0 : ox + x0, y0, flip ? ox + 46 - x1 : ox + x1, y1, c);
}
static void draw_figure(int32_t ox, int32_t flip)
{
    const uint16_t robe = RGB(54, 54, 64), guit = RGB(92, 76, 58), edge = RGB(122, 122, 134);
    /* hood, bowed head */
    fig_rect(18, 0, 8, 3, robe, ox, flip);
    fig_rect(15, 3, 14, 4, robe, ox, flip);
    fig_rect(13, 7, 18, 6, robe, ox, flip);
    fig_rect(17, 10, 10, 5, C_BLACK, ox, flip);
    fig_rect(14, 13, 16, 5, robe, ox, flip);
    /* robe widening to the floor */
    fig_rect(12, 18, 20, 5, robe, ox, flip);
    fig_rect(10, 23, 24, 5, robe, ox, flip);
    fig_rect(8, 28, 28, 5, robe, ox, flip);
    fig_rect(6, 33, 32, 6, robe, ox, flip);
    fig_rect(5, 39, 34, 6, robe, ox, flip);
    fig_rect(3, 45, 38, 6, robe, ox, flip);
    fig_rect(2, 51, 40, 6, robe, ox, flip);
    fig_rect(1, 57, 42, 6, robe, ox, flip);
    /* rim light down the outer robe edge */
    fig_rect(2, 20, 2, 40, edge, ox, flip);
    /* guitar: body low on the outer side, neck up and out */
    fig_rect(25, 32, 13, 9, guit, ox, flip);
    fig_rect(23, 40, 16, 10, guit, ox, flip);
    fig_rect(25, 49, 12, 9, guit, ox, flip);
    fig_rect(29, 42, 5, 5, C_BLACK, ox, flip);
    fig_line(36, 34, 45, 22, guit, ox, flip);
    fig_rect(43, 19, 4, 4, guit, ox, flip);
    /* arm reaching to the guitar */
    fig_line(24, 24, 33, 38, edge, ox, flip);
}

static void draw_opening(void)
{
    /* boot splash, extended in-app: black ground, logo-style name, figures */
    cv_begin(240, 48, C_BLACK);
    cv_text((240 - text_w(&FONT_L, APP_NAME)) / 2, 6, &FONT_L, APP_NAME, RGB(238, 231, 214));
    cv_blit(0, 0);
    cv_begin(240, 120, C_BLACK);
    cv_rect(40, 34, 160, 1, C_LINE);
    cv_text((240 - text_w(&FONT_XS, "D R O N E")) / 2, 44, &FONT_XS, "D R O N E", C_AMB);
    cv_rect(40, 62, 160, 1, C_LINE);
    cv_blit(0, 48);
    cv_begin(240, 72, C_BLACK);
    draw_figure(2, 0);
    draw_figure(192, 1);
    cv_text((240 - text_w(&FONT_XS, "D O O M")) / 2, 30, &FONT_XS, "D O O M", C_DIM);
    cv_blit(0, 168);
}

/* the platform's opening page (APP_SPLASH): the same drawing, black ground */
void app_splash(void) { draw_opening(); }

static void draw(void)
{
    char t[24], n[12];
    uint32_t now = plat_ms(), i;
    static const uint8_t WK[16] = PLAT_WHITE_KEYS, BK[11] = PLAT_BLACK_KEYS;
    (void)WK; (void)BK;

    if (now < ui.boot_until) {
        draw_opening();
        return;
    }

    /* band 1: name (or transient message), category at right, thin rule */
    cv_begin(240, 48, C_BLACK);
    if (now < ui.msg_until) {
        int32_t x = cv_text(10, 8, &FONT_B, ui.msg[0], C_WHITE);
        cv_text(x + 8, 8, &FONT_B, ui.msg[1], C_HI);
    } else {
        cv_text(10, 8, &FONT_B, APP_NAME, RGB(238, 231, 214));
        cv_text(230 - text_w(&FONT_XS, drone_chord_cat[set.chord]), 12, &FONT_XS,
                drone_chord_cat[set.chord], C_DIM);
    }
    cv_rect(10, 36, 220, 1, C_LINE);
    cv_blit(0, 0);

    /* band 2: vertical chord line (left), centred names, vertical solo line (right) */
    cv_begin(240, 120, C_BLACK);
    {
        int32_t sy = 110 - ((drone_solo_key() + 12 * drone_solo_oct()) * 100) / 52;
        if (sy < 10) sy = 10;
        cv_text(30 - text_w(&FONT_XS, "CHORD") / 2, 0, &FONT_XS, "CHORD", C_GRAY);
        cv_rect(30, 10, 2, 100, C_LINE);
        for (i = 0; i < 12u; i++) {
            int32_t y = 10 + (int32_t)i * 9;
            cv_rect(25, y, 12, 1, C_DIM);
        }
        cv_rect(24, 10 + (int32_t)set.chord * 9 - 2, 14, 5, C_HI);
        cv_text(208 - text_w(&FONT_XS, "SOLO") / 2, 0, &FONT_XS, "SOLO", C_GRAY);
        cv_rect(208, 10, 2, 100, C_LINE);
        for (i = 0; i < 5u; i++) {
            int32_t y = 110 - (int32_t)i * 12 * 100 / 52;
            cv_rect(203, y, 12, 1, C_DIM);
        }
        cv_rect(202, sy - 2, 14, 5, C_WHITE);
    }
    cv_text((240 - text_w(&FONT_B, drone_chord_name[set.chord])) / 2, 26, &FONT_B,
            drone_chord_name[set.chord], C_WHITE);
    cv_text((240 - text_w(&FONT_XS, drone_chord_cat[set.chord])) / 2, 48, &FONT_XS,
            drone_chord_cat[set.chord], C_AMB);
    cv_rect(100, 64, 40, 1, C_LINE);
    cv_text((240 - text_w(&FONT_XS, "SOLO")) / 2, 72, &FONT_XS, "SOLO", C_GRAY);
    solo_text(n);
    cv_text((240 - text_w(&FONT_B, n)) / 2, 84, &FONT_B, n, C_HI);
    cv_text((240 - text_w(&FONT_XS, drone_cab_name[set.cab])) / 2, 104, &FONT_XS,
            drone_cab_name[set.cab], C_DIM);
    cv_blit(0, 48);

    /* band 3: cloaked guitarists in both bottom corners, quiet info between */
    cv_begin(240, 72, C_BLACK);
    draw_figure(2, 0);
    draw_figure(192, 1);
    {
        int32_t hs = (int32_t)drone_hold_sec();
        int32_t w = (int32_t)(drone_level() * 120.0f);
        char hb[20];
        hb[0] = 0;
        text_cat(hb, "HOLD ");
        if (hs / 60 < 10) text_cat(hb, "0");
        int_text(hs / 60, t); text_cat(hb, t);
        text_cat(hb, ":");
        if (hs % 60 < 10) text_cat(hb, "0");
        int_text(hs % 60, t); text_cat(hb, t);
        cv_text((240 - text_w(&FONT_XS, hb)) / 2, 6, &FONT_XS, hb, C_GRAY);
        if (w > 120) w = 120;
        cv_rect(60, 24, 120, 8, C_LINE);
        if (w > 0)
            cv_rect(60, 24, w, 8, C_HI);
        {
            char ib[40];
            ib[0] = 0;
            text_cat(ib, "G"); int_text((int32_t)set.gain * 100 / 127, t); text_cat(ib, t);
            text_cat(ib, " D"); int_text((int32_t)set.detune * 100 / 127, t); text_cat(ib, t);
            text_cat(ib, " T"); int_text((int32_t)set.trem * 100 / 127, t); text_cat(ib, t);
            text_cat(ib, " S"); int_text((int32_t)set.sub_vol * 100 / 127, t); text_cat(ib, t);
            cv_text((240 - text_w(&FONT_XS, ib)) / 2, 40, &FONT_XS, ib, C_DIM);
        }
        {
            char fb[24];
            fb[0] = 0;
            text_cat(fb, "FB ");
            text_cat(fb, FB_NAME[set.fb_idx]);
            text_cat(fb, " REV ");
            text_cat(fb, REV_NAME[set.rev]);
            if (set_dirty)
                text_cat(fb, " SAVE?");
            cv_text((240 - text_w(&FONT_XS, fb)) / 2, 54, &FONT_XS, fb, set_dirty ? C_HI : C_DIM);
        }
    }
    (void)now;
    cv_blit(0, 168);
}

void app_ui_init(void)
{
    lcd_fill(0, 0, 240, 240, C_BLACK);
    ui.boot_until = plat_ms() + 1800u;   /* opening page (also the platform splash): logo + figures, then home */
    ui.redraw = 1;
}

void app_frame(void)
{
    static uint32_t last_pct, last_lvl;
    uint32_t now = plat_ms(), pct = plat_master() * 100u / 4096u;
    uint32_t lvl = (uint32_t)(drone_level() * 100.0f);
    input();
    speak();
    if (lvl / 4u != last_lvl / 4u) {
        last_lvl = lvl;
        ui.redraw = 1;
    }
    if (ui.boot_until && now >= ui.boot_until) {
        ui.boot_until = 0;
        ui.redraw = 1;
    }
    {
        static uint32_t last_hold;
        uint32_t hs = (uint32_t)drone_hold_sec();
        if (hs != last_hold) {          /* the HOLD clock ticks once a second */
            last_hold = hs;
            ui.redraw = 1;
        }
    }
    if (pct != last_pct || (ui.msg_until && now >= ui.msg_until)) {
        last_pct = pct;
        if (now >= ui.msg_until)
            ui.msg_until = 0;
        ui.redraw = 1;
    }
    if (ui.redraw) {
        ui.redraw = 0;
        draw();
    }
}

/* ------------------------------------------------------------ companion --- */
int app_file_busy(void) { return 0; }
void app_file_changed(uint32_t obj)
{
    if (obj != OBJ_SETTINGS)
        return;
    settings_load();
    apply_panel();
    set_dirty = 0;
    ui.redraw = 1;
}

#ifdef PLAT_HOST
int app_expect(const char *what, int *got)
{
    if (!strcmp(what, "chord"))
        *got = set.chord;
    else if (!strcmp(what, "cab"))
        *got = set.cab;
    else if (!strcmp(what, "solo"))
        *got = (int32_t)(drone_solo_midi() + 0.5f);
    else if (!strcmp(what, "gain"))
        *got = set.gain;
    else if (!strcmp(what, "detune"))
        *got = set.detune;
    else if (!strcmp(what, "trem"))
        *got = set.trem;
    else if (!strcmp(what, "subvol"))
        *got = set.sub_vol;
    else if (!strcmp(what, "rev"))
        *got = set.rev;
    else if (!strcmp(what, "fb"))
        *got = set.fb_idx;
    else if (!strcmp(what, "solovol"))
        *got = set.solo_vol;
    else if (!strcmp(what, "chordinst"))
        *got = set.chord_inst;
    else if (!strcmp(what, "soloinst"))
        *got = set.solo_inst;
    else if (!strcmp(what, "subdiv"))
        *got = set.sub_down;
    else if (!strcmp(what, "soloct"))
        *got = set.solo_oct;
    else if (!strcmp(what, "solokey"))
        *got = set.solo_key;
    else if (!strcmp(what, "vowel"))
        *got = set.growl_vowel;
    else if (!strcmp(what, "transpose"))
        *got = set.transpose;
    else if (!strcmp(what, "goct"))
        *got = set.goct;
    else if (!strcmp(what, "dirty"))
        *got = set_dirty;
    else if (!strcmp(what, "level"))
        *got = (int32_t)(drone_level() * 1000.0f);
    else if (!strcmp(what, "hold"))
        *got = (int32_t)drone_hold_sec();
    else if (!strcmp(what, "aireff"))
        *got = (int32_t)(drone_air_eff() * 100.0f);
    else
        return 0;
    return 1;
}
#endif
