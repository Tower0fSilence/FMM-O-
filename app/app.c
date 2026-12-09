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

/* ------------------------------------------------------------ big text --- */
/* 5x7 pixel font, drawn integer-scaled with filled cells. Used where the
 * built-in fonts are too small: the opening name and short chord/note
 * names. Glyphs cover the characters those strings use. */
typedef struct { char ch; uint8_t r[7]; } big_glyph_t;
static const big_glyph_t BIG_FONT[] = {
    {'A', {0x0E, 0x11, 0x11, 0x1F, 0x11, 0x11, 0x11}},
    {'B', {0x1E, 0x11, 0x11, 0x1E, 0x11, 0x11, 0x1E}},
    {'C', {0x0E, 0x11, 0x10, 0x10, 0x10, 0x11, 0x0E}},
    {'D', {0x1C, 0x12, 0x11, 0x11, 0x11, 0x12, 0x1C}},
    {'E', {0x1F, 0x10, 0x10, 0x1E, 0x10, 0x10, 0x1F}},
    {'F', {0x1F, 0x10, 0x10, 0x1E, 0x10, 0x10, 0x10}},
    {'G', {0x0E, 0x11, 0x10, 0x17, 0x11, 0x11, 0x0F}},
    {'M', {0x11, 0x1B, 0x15, 0x15, 0x11, 0x11, 0x11}},
    {'O', {0x0E, 0x11, 0x11, 0x11, 0x11, 0x11, 0x0E}},
    {'a', {0x00, 0x00, 0x0E, 0x01, 0x0F, 0x11, 0x0F}},
    {'b', {0x10, 0x10, 0x1E, 0x11, 0x11, 0x11, 0x1E}},
    {'e', {0x0E, 0x11, 0x1F, 0x10, 0x10, 0x11, 0x0E}},
    {'m', {0x00, 0x00, 0x1A, 0x15, 0x15, 0x15, 0x15}},
    {'s', {0x00, 0x00, 0x0F, 0x10, 0x0E, 0x01, 0x1E}},
    {'u', {0x00, 0x00, 0x11, 0x11, 0x11, 0x13, 0x0D}},
    {'0', {0x0E, 0x11, 0x13, 0x15, 0x19, 0x11, 0x0E}},
    {'1', {0x04, 0x0C, 0x04, 0x04, 0x04, 0x04, 0x0E}},
    {'2', {0x0E, 0x11, 0x01, 0x02, 0x04, 0x08, 0x1F}},
    {'3', {0x0E, 0x11, 0x01, 0x06, 0x01, 0x11, 0x0E}},
    {'4', {0x02, 0x06, 0x0A, 0x12, 0x1F, 0x02, 0x02}},
    {'5', {0x1F, 0x10, 0x1E, 0x01, 0x01, 0x11, 0x0E}},
    {'6', {0x0E, 0x10, 0x10, 0x1E, 0x11, 0x11, 0x0E}},
    {'7', {0x1F, 0x01, 0x02, 0x04, 0x08, 0x08, 0x08}},
    {'8', {0x0E, 0x11, 0x11, 0x0E, 0x11, 0x11, 0x0E}},
    {'9', {0x0E, 0x11, 0x11, 0x0F, 0x01, 0x01, 0x0E}},
    {'#', {0x0A, 0x0A, 0x1F, 0x0A, 0x1F, 0x0A, 0x0A}},
    {'-', {0x00, 0x00, 0x00, 0x0E, 0x00, 0x00, 0x00}},
    {')', {0x0C, 0x11, 0x10, 0x10, 0x10, 0x11, 0x0C}},
};
static const big_glyph_t *big_find(char c)
{
    uint32_t i;
    for (i = 0; i < sizeof(BIG_FONT) / sizeof(BIG_FONT[0]); i++)
        if (BIG_FONT[i].ch == c)
            return &BIG_FONT[i];
    return 0;
}
static int32_t big_text_w(const char *str, int32_t scale)
{
    int32_t len = 0;
    while (str[len]) len++;
    return len ? (len * 6 - 1) * scale : 0;
}
static void draw_big_text(int32_t cx, int32_t y, const char *str, int32_t scale, uint16_t col)
{
    int32_t x = cx - big_text_w(str, scale) / 2;
    while (*str) {
        const big_glyph_t *g = big_find(*str);
        int32_t r, c;
        if (g) {
            for (r = 0; r < 7; r++)
                for (c = 0; c < 5; c++)
                    if (g->r[r] & (uint8_t)(0x10u >> c))
                        cv_rect(x + c * scale, y + r * scale, scale, scale, col);
        } else {   /* unknown glyph: hollow box */
            cv_rect(x, y, 5 * scale, scale, col);
            cv_rect(x, y + 6 * scale, 5 * scale, scale, col);
            cv_rect(x, y, scale, 7 * scale, col);
            cv_rect(x + 4 * scale, y, scale, 7 * scale, col);
        }
        x += 6 * scale;
        str++;
    }
}

/* ------------------------------------------------------------- figures --- */
/* Cloaked guitarist silhouettes for the bottom corners (band 3, local coords,
 * origin at the figure's top-left, 46x64). Dark robe, slightly lighter
 * guitar, thin rim light. flip mirrors for the right corner. */
#define FIG_W 56
static void fig_line(int32_t x0, int32_t y0, int32_t x1, int32_t y1, uint16_t c, int32_t ox, int32_t flip)
{
    cv_line(flip ? ox + FIG_W - x0 : ox + x0, y0, flip ? ox + FIG_W - x1 : ox + x1, y1, c);
}
static void fig_lineb(int32_t x0, int32_t y0, int32_t x1, int32_t y1, uint16_t c, int32_t ox, int32_t flip)
{
    fig_line(x0, y0, x1, y1, c, ox, flip);
    fig_line(x0, y0 + 1, x1, y1 + 1, c, ox, flip);
}
static void draw_figure(int32_t ox, int32_t flip, uint16_t ink_in)
{
    /* 1-bit line drawing of a cloaked guitarist: big pointed hood with a
     * clear dark face opening, bell robe, and a large guitar body that
     * breaks the robe silhouette on its side, sound hole, long neck. */
    const uint16_t ink = ink_in;
    /* hood: pointed apex, wide base, rim */
    fig_lineb(28, 4, 11, 24, ink, ox, flip);
    fig_lineb(28, 4, 45, 24, ink, ox, flip);
    fig_lineb(11, 24, 17, 32, ink, ox, flip);
    fig_lineb(45, 24, 39, 32, ink, ox, flip);
    fig_lineb(17, 32, 39, 32, ink, ox, flip);
    /* face opening (void inside) */
    fig_line(19, 16, 21, 27, ink, ox, flip);
    fig_line(37, 16, 35, 27, ink, ox, flip);
    fig_line(21, 27, 35, 27, ink, ox, flip);
    /* shoulders, robe bell, hem */
    fig_lineb(17, 32, 8, 38, ink, ox, flip);
    fig_lineb(39, 32, 48, 38, ink, ox, flip);
    fig_lineb(8, 38, 2, 68, ink, ox, flip);
    fig_lineb(48, 38, 54, 68, ink, ox, flip);
    fig_lineb(2, 68, 54, 68, ink, ox, flip);
    /* arms: to the neck joint and across to the strings */
    fig_line(42, 36, 47, 47, ink, ox, flip);
    fig_line(16, 40, 32, 56, ink, ox, flip);
    /* guitar body: big octagon breaking the robe outline */
    fig_lineb(38, 40, 48, 45, ink, ox, flip);
    fig_lineb(48, 45, 52, 54, ink, ox, flip);
    fig_lineb(52, 54, 48, 63, ink, ox, flip);
    fig_lineb(48, 63, 38, 68, ink, ox, flip);
    fig_lineb(38, 68, 28, 63, ink, ox, flip);
    fig_lineb(28, 63, 24, 54, ink, ox, flip);
    fig_lineb(24, 54, 28, 45, ink, ox, flip);
    fig_lineb(28, 45, 38, 40, ink, ox, flip);
    /* sound hole */
    fig_line(38, 49, 42, 51, ink, ox, flip);
    fig_line(42, 51, 42, 57, ink, ox, flip);
    fig_line(42, 57, 38, 59, ink, ox, flip);
    fig_line(38, 59, 34, 57, ink, ox, flip);
    fig_line(34, 57, 34, 51, ink, ox, flip);
    fig_line(34, 51, 38, 49, ink, ox, flip);
    /* neck to the upper corner + headstock */
    fig_lineb(46, 47, 54, 30, ink, ox, flip);
    fig_lineb(49, 50, 55, 34, ink, ox, flip);
    fig_line(52, 28, 54, 30, ink, ox, flip);
}

static void draw_opening(void)
{
    /* boot splash, extended in-app: black ground, logo-style name, figures.
     * Fades in over the first 500 ms and out over the last 600 ms of the
     * 1800 ms opening (the platform's own splash calls this with f = 1). */
    float f = 1.0f;
    uint16_t logo, ink;
    int32_t remain = (int32_t)ui.boot_until - (int32_t)plat_ms();
    if (ui.boot_until) {
        int32_t elapsed = 1800 - remain;
        if (elapsed < 500)
            f = (float)elapsed / 500.0f;
        else if (remain < 600)
            f = (float)remain / 600.0f;
        if (f < 0.0f) f = 0.0f;
        if (f > 1.0f) f = 1.0f;
    }
    logo = RGB((int)(238.0f * f), (int)(231.0f * f), (int)(214.0f * f));
    ink = RGB((int)(255.0f * f), (int)(255.0f * f), (int)(255.0f * f));
    cv_begin(240, 48, C_BLACK);
    cv_blit(0, 0);
    cv_begin(240, 120, C_BLACK);
    draw_big_text(120, 42, APP_NAME, 5, logo);
    cv_blit(0, 48);
    cv_begin(240, 72, C_BLACK);
    draw_figure(2, 0, ink);
    draw_figure(182, 1, ink);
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
    }
    cv_blit(0, 0);

    /* band 2: one vertical divider in the middle; chord name left, solo note right */
    cv_begin(240, 120, C_BLACK);
    cv_rect(119, 16, 2, 88, C_LINE);
    {
        const char *cn = drone_chord_name[set.chord];
        int32_t len = 0, scale;
        while (cn[len]) len++;
        scale = 104 / (len * 6 - 1);
        if (scale > 8) scale = 8;
        if (scale >= 5) {
            draw_big_text(60, 60 - 7 * scale / 2, cn, scale, C_WHITE);
        } else {
            const felucca_font_t *cf = &FONT_L;
            if (text_w(&FONT_L, cn) > 104)
                cf = &FONT_M;   /* long names (BbMaj7#11) step down a size */
            if (text_w(cf, cn) > 104)
                cf = &FONT_B;
            cv_text(60 - text_w(cf, cn) / 2, 48, cf, cn, C_WHITE);
        }
        solo_text(n);
        len = 0;
        while (n[len]) len++;
        scale = 104 / (len * 6 - 1);
        if (scale > 8) scale = 8;
        if (scale < 5) scale = 5;
        draw_big_text(180, 60 - 7 * scale / 2, n, scale, C_HI);
    }
    cv_blit(0, 48);

    /* band 3: cloaked guitarists in both bottom corners, quiet info between */
    cv_begin(240, 72, C_BLACK);
    draw_figure(2, 0, C_WHITE);
    draw_figure(182, 1, C_WHITE);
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
    if (ui.boot_until)
        ui.redraw = 1;   /* fade frames */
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
