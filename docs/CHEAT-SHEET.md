# **FMM-O)))** at a glance

For the current development build · checked against its source

A split-keyboard drone instrument: left keys hold chord fundamentals, right
keys play sustaining solo voices — nothing releases, notes drone on.

[Install firmware](https://tower0fsilence.github.io/FMM-O-/install/)
[The full manual](https://tower0fsilence.github.io/FMM-O-/manual/)

Home screen: CHORD (fundamental + structure + timbre) · CABINET · REVERB ·
FEEDBACK FADE · SOLO (instrument + note)

## Getting around

**tap FX**
: Cycle pages: home → FX → chord → SPACE → reverb → home.

**tap HOME**
: Home page, and unmute both sides. Again on the home page: reset.

**tap SAVE**
: Store the panel. Lit while there are unsaved changes.

**turn SELECT · ALGO · PRESET · K1–K4**
: The values of the current page (see Sound and Pages below).

**hold SEL + turn**
: Coarse steps (×5).

## Playing

**left keys 0–11**
: Chord fundamental, chromatic from E1. The structure stays as engaged.

**turn ALGO**
: Stage a structure (36 voicings). The display shows your selection now;
the chord changes on the next chord key press.

**right keys 12–26**
: Solo note, from its own fixed base. Each instrument has its own register.

**hold a right key, press another**
: Two solo voices together (duophonic, when on).

**release the second key**
: Legato return to the held note.

**tap GLO**
: Duophonic solo on/off (same as SPACE page K3).

**same key again**
: Fade that side out. Any key on that side fades it back in.

**tap LFO · OCT− / OCT+**
: Solo octave cycle / down / up.

**tap ENV**
: Sub-bass oscillator f/2 ↔ f/4.

## Sound

**turn SELECT**
: Chord volume.

**turn PRESET**
: Chord timbre (9): SLUDGE · E.BASS · PAD · FUZZ GTR · ORG PAD ·
BLACK ONE · LIFE METAL · STONER · FUNERAL.

**turn K1**
: Solo volume.

**turn K2**
: Solo octave (knob form of OCT±).

**turn K3**
: Feedback density — how much room feedback builds under held notes.

**turn K4 · tap SEL**
: Solo instrument (12): HARP · CELLO · BAR.SAX · SUNN BOW · TREM PICK ·
FUZZ DOOM · ORGAN · SITAR · SCREAM · ANGEL CHOIR · ETHEREAL · MDB CLEAN.

**tap EDIT**
: Chord-section cabinet IR (6 real measured IRs).

**tap SEQ**
: Solo-section cabinet IR (independent choice).

**tap ARP**
: Chord reverb preset: OFF → SUBTLE → MORE → BIG.

## Pages

**FX page — turn SELECT · ALGO · PRESET · K1–K4**
: Edit the current solo instrument: LP · DRIVE · DETUNE · VIBRATO · AM ·
NOISE · FORMANT. Stored per instrument (12 panels).

**Chord page — turn SELECT · ALGO · PRESET · K1–K4**
: Chord volume · structure (staged, as above) · chord timbre ·
fundamental · sub level · sub divider (clockwise f/4, counter-clockwise
f/2) · saturation.

**SPACE page — turn SELECT · ALGO · PRESET · K1–K4**
: Chord pan (±50%) · solo pan (±50%) · solo delay time (30–440 ms) ·
delay level · glide mode (clockwise slide, counter-clockwise hit) ·
duophonic (clockwise on, counter-clockwise off) · feedback fade time
(30–480 s).

**Reverb page — turn SELECT · ALGO · PRESET · K1–K4**
: Chord wet · solo wet · grain size · grain density · grain pitch ·
spread · damping. One granular engine, separate sends per section.

## Lists

**Chord structures (36, ALGO)**
: 5 · m · mpent · phr · blues · m7b5 · mb5 · 5b5 · dor · sus4 · sus2 ·
-Yo5 · -Yo · -In · dim · aug · m#5 · 7b5 · -Yo9 · m9 · m13 · maj9 ·
maj7#11 · -Clus1 · -In5 · 7#9 · 7b9 · maj#11 · 7#5 · maj9#11 · quart ·
m11 · -Clus2 · -Clus3 · wtone · clus

**Cabinets (6 per section, EDIT / SEQ)**
: COOKIE MONSTER · OCTOBER 32TH · KITTEN SLAYER · KAIJU TAMER ·
WORLD COLLIDER · BIG BUBBA

## Effects in brief

**Solo delay**
: SPACE page PRESET/K1. MDB CLEAN patches in a 400 ms floor, stronger
wet and longer repeats.

**Room feedback**
: Home K3 (density) + SPACE K4 (fade time). Builds up while notes are
held, ebbs on the fade cycle.

**Reverb**
: ARP preset (chord) + reverb page wets. MDB CLEAN solo reverb is
boosted in its patch.

## Recovery

**Interrupted install**
: Reconnect and finish it — the loader is never overwritten, the
installer resumes where it left off.

**Unit will not start**
: The bootguard drops to update mode; `fm1_rescue.py` (felucca-bsp
tools) recovers it. See docs/RELEASE.md in the repo.

## Good to know

- Boot is silent: the restored panel shows ready, and the first key press
  on each side starts that side.

- Nothing releases: chords and solo notes sustain until the next key.
  The last notes always drone on.

- ALGO stages, keys engage: turn ALGO to select a structure, press any
  chord key to hear it.

- Every chord preset and every solo instrument is loudness-matched:
  same key, same volume. The chord section sits at solo level.

- Hold a chord and raise FB DENSITY (home K3) for the feedback swell;
  it breathes in and out over the FB TIME cycle (SPACE K4).

- SAVE stores the panel. Backup/restore over USB from the site's backup
  page.

Checked against the firmware source. When in doubt, the manual is right:
`app/docs/MANUAL.md` · Research notes: `app/docs/SOUND_PROFILES.md`
