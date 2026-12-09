/* SPDX-License-Identifier: MPL-2.0
 * Copyright (C) 2026 the FMM-O))) contributors (from the fm1-base template,
 * Copyright (C) 2026 Charles Vestal) */
/* FMM-O))): the app. Keys and MIDI set the drone's root (the stack glides there
 * and stays — a drone does not release), OCT± transpose it, SELECT/PRESET cycle
 * the voicing, K1..K4 are GAIN / DETUNE / TREM / AIR, SAVE stores the panel.
 * Sound lives in engine/drone.c; this file is panel, screen and settings.
 * Part of the unity build (device/unity.c, host/plat_host.c), after the platform:
 * gfx.c and announce.c are in scope. */
#include "fastmath.h"

#define SET_MAGIC 0x464D4F31u            /* "FMO1" */
#define ROOT_DEFAULT 40                  /* E2 */
#define ROOT_MIN 28                      /* E1 */
#define ROOT_MAX 52                      /* E3 */
typedef struct {
    uint32_t magic;
    uint8_t gain, detune, trem, air;     /* panel values 0..127 */
    uint8_t voicing;                     /* DRONE_V_* */
    uint8_t root;                        /* MIDI note of the drone root */
    uint8_t rsv[2];
} settings_t;
static settings_t set;
static uint8_t set_dirty;
static volatile uint8_t panicked;

static const char *const ENC_NAME[NE] = {"SELECT", "ALGO", "PRESET", "K1", "K2", "K3", "K4"};
static const char *const PAR_NAME[4] = {"GAIN", "DETUNE", "TREM", "AIR"};

static int32_t clampi(int32_t v, int32_t lo, int32_t hi) { return v < lo ? lo : v > hi ? hi : v; }

/* ------------------------------------------------------------------ drone --- */
static void apply_panel(void)
{
    drone_params_t p;
    p.gain = (float)set.gain / 127.0f;
    p.detune = (float)set.detune / 127.0f;
    p.trem_rate = (float)set.trem / 127.0f;
    p.trem_depth = 0.55f;                /* v0: fixed depth, rate is the knob */
    p.air = (float)set.air / 127.0f;
    p.swell = 0.35f;                     /* v0: fixed slow bow-like attack */
    drone_params(&p);
    drone_set_voicing(set.voicing);
    drone_set_root((float)set.root);
}

static void settings_defaults(void)
{
    set.magic = SET_MAGIC;
    set.gain = 88; set.detune = 45; set.trem = 38; set.air = 45;
    set.voicing = DRONE_V_POWER;
    set.root = ROOT_DEFAULT;
    set.rsv[0] = set.rsv[1] = 0;
}
static void settings_load(void)
{
    if (plat_store_load(OBJ_SETTINGS, &set, sizeof set) != (int)sizeof set || set.magic != SET_MAGIC
        || set.gain > 127u || set.detune > 127u || set.trem > 127u || set.air > 127u
        || set.voicing >= DRONE_NVOICING || set.root < ROOT_MIN || set.root > ROOT_MAX)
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
            set.root = (uint8_t)clampi((int32_t)d1, ROOT_MIN, ROOT_MAX);
            set_dirty = 1;
            drone_set_root((float)set.root);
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
    char t[48];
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
static void root_text(char *t) { note_name(set.root, t); }

static void speak(void)
{
    char t[128], o[12], n[12];
    if (ann_on() && ann_where()) {
        root_text(n);
        (void)o;
        t[0] = 0;
        text_cat(t, APP_NAME ". ROOT ");
        text_cat(t, n);
        text_cat(t, ". VOICING ");
        text_cat(t, drone_voicing_name[set.voicing]);
        ann_say(t, 0, ANN_NOW);
    }
    ann_tick(plat_ms());
}

static void set_root(int32_t r)
{
    r = clampi(r, ROOT_MIN, ROOT_MAX);
    if (r == set.root)
        return;
    set.root = (uint8_t)r;
    set_dirty = 1;
    drone_set_root((float)set.root);
    {
        char n[12];
        root_text(n);
        app_say("ROOT", n);
    }
}
static void cycle_voicing(int32_t d)
{
    int32_t v = clampi((int32_t)set.voicing + d, 0, DRONE_NVOICING - 1);
    if (v == set.voicing) {
        v = (d > 0) ? 0 : DRONE_NVOICING - 1;
        if (v == set.voicing)
            return;
    }
    set.voicing = (uint8_t)v;
    set_dirty = 1;
    drone_set_voicing((int)v);
    app_say("VOICING", drone_voicing_name[v]);
}

static void input(void)
{
    uint32_t keys = plat_keys(), btn = plat_buttons(), k;
    int32_t e;
    for (k = 0; k < NKEYS; k++) {          /* key 0 (F3) -> E1, up the low octave+ */
        uint32_t bit = 1u << k;
        int32_t note;
        if ((keys & bit) && !(ui.keys & bit)) {
            note = ROOT_MIN + (int32_t)k;
            if (note > ROOT_MAX) note = ROOT_MAX;
            plat_midi_send(0x09u | 0x90u << 8 | (uint32_t)note << 16 | 100u << 24, TO_USB);
            set_root(note);
        } else if (!(keys & bit) && (ui.keys & bit)) {
            note = ROOT_MIN + (int32_t)k;
            if (note > ROOT_MAX) note = ROOT_MAX;
            plat_midi_send(0x08u | 0x80u << 8 | (uint32_t)note << 16, TO_USB);
            /* a drone does not release: the root stays where it was left */
        }
    }
    for (k = 0; k < NB; k++) {
        uint32_t bit = 1u << k;
        if (!(btn & bit) || (ui.btn & bit))
            continue;
        if (k == B_OCTDN)
            set_root((int32_t)set.root - 12);
        else if (k == B_OCTUP)
            set_root((int32_t)set.root + 12);
        else if (k == B_SAVE) {
            if (plat_store_save(OBJ_SETTINGS, &set, sizeof set) == 0) {
                set_dirty = 0;
                app_say("SAVED", "");
            } else {
                app_say("SAVE", "FAILED");
            }
        } else if (k == B_HOME) {
            set_root(ROOT_DEFAULT);
        }
    }
    for (k = 0; k < NE; k++) {
        char t[12];
        uint8_t *parp;
        if ((e = plat_enc((int)k)) == 0)
            continue;
        ui.redraw = 1;
        if (k == EN_SELECT || k == EN_PRESET) {
            cycle_voicing(e > 0 ? 1 : -1);
            continue;
        }
        if (k == EN_ALGO) {
            set_root((int32_t)set.root + (e > 0 ? 1 : -1));
            continue;
        }
        parp = (k == EN_K1) ? &set.gain : (k == EN_K2) ? &set.detune
             : (k == EN_K3) ? &set.trem : &set.air;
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

static void draw(void)
{
    char t[24], n[12];
    uint32_t now = plat_ms(), i;
    int32_t pct = (int32_t)(plat_master() * 100u / 4096u);
    static const uint8_t WK[16] = PLAT_WHITE_KEYS, BK[11] = PLAT_BLACK_KEYS;
    const uint8_t *vals[4] = {&set.gain, &set.detune, &set.trem, &set.air};

    cv_begin(240, 48, C_BLACK);
    if (now < ui.msg_until) {
        int32_t x = cv_text(10, 6, &FONT_B, ui.msg[0], C_WHITE);
        cv_text(x + 8, 6, &FONT_B, ui.msg[1], C_HI);
    } else {
        int32_t x = cv_text(10, 6, &FONT_B, APP_NAME, C_WHITE);
        x = cv_text(x + 8, 10, &FONT_XS, drone_voicing_name[set.voicing], C_HI);
        (void)x;
        root_text(n);
        cv_text(230 - text_w(&FONT_B, n), 6, &FONT_B, n, C_HI);
    }
    cv_blit(0, 0);

    cv_begin(240, 120, C_BLACK);
    for (i = 0; i < 4u; i++) {
        int32_t y = 6 + (int32_t)i * 28, w = (int32_t)*vals[i] * 120 / 127;
        cv_text(10, y, &FONT_XS, PAR_NAME[i], C_GRAY);
        cv_rect(70, y + 1, 122, 9, C_LINE);
        if (w > 0)
            cv_rect(70, y + 1, w, 9, C_HI);
        int_text((int32_t)(*vals[i] * 100u / 127u), t);
        text_cat(t, "%");
        cv_text(198, y, &FONT_XS, t, C_WHITE);
    }
    {
        int32_t w = (int32_t)(drone_level() * 160.0f);
        if (w > 160) w = 160;
        cv_text(10, 100, &FONT_XS, "LEVEL", C_GRAY);
        cv_rect(70, 102, 162, 8, C_LINE);
        if (w > 0)
            cv_rect(70, 102, w, 8, C_HI);
    }
    cv_blit(0, 48);

    cv_begin(240, 72, C_BLACK);
    for (i = 0; i < 16u; i++) {
        uint32_t kk = WK[i];
        cv_rect(4 + (int32_t)i * 14, 14, 13, 22, (kk == (uint32_t)(set.root - ROOT_MIN)) ? C_HI : C_DIM);
    }
    for (i = 0; i < 11u; i++) {
        static const uint8_t AT[11] = {0, 1, 2, 4, 5, 7, 8, 9, 11, 12, 14};
        uint32_t kk = BK[i];
        cv_rect(4 + (int32_t)AT[i] * 14 + 8, 0, 11, 16, (kk == (uint32_t)(set.root - ROOT_MIN)) ? C_HI : C_LINE);
    }
    cv_text(4, 44, &FONT_XS, "ROOT", C_GRAY);
    root_text(n);
    cv_text(40, 44, &FONT_XS, n, C_HI);
    cv_text(100, 44, &FONT_XS, "VOL", C_GRAY);
    int_text(pct, t);
    text_cat(t, "%");
    cv_text(134, 44, &FONT_XS, t, C_HI);
    if (set_dirty)
        cv_text(190, 44, &FONT_XS, "SAVE?", C_HI);
    (void)now;
    cv_blit(0, 168);
}

void app_ui_init(void)
{
    lcd_fill(0, 0, 240, 240, C_BLACK);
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
    if (!strcmp(what, "root"))
        *got = set.root;
    else if (!strcmp(what, "voicing"))
        *got = set.voicing;
    else if (!strcmp(what, "gain"))
        *got = set.gain;
    else if (!strcmp(what, "detune"))
        *got = set.detune;
    else if (!strcmp(what, "trem"))
        *got = set.trem;
    else if (!strcmp(what, "air"))
        *got = set.air;
    else if (!strcmp(what, "dirty"))
        *got = set_dirty;
    else if (!strcmp(what, "level"))
        *got = (int32_t)(drone_level() * 1000.0f);
    else
        return 0;
    return 1;
}
#endif
