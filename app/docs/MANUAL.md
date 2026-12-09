# FMM-O)))

FMM-O))) is an always-on drone instrument for the M-VAVE FM-1. It recreates the
Sunn O))), Sleep, OM, Electric Wizard, Melvins and Crowbar sound world: a chord stack tuned down to E1, driven into a saturated
amp through a switchable cabinet, with slow tremolo and room feedback. There
is no note-off: press a key and that chord or solo note sustains until the
next key replaces it.

## The keyboard is split in two

- **Left keys are fundamentals only** — twelve notes chromatic from E1
  (E, F, F#, G, …). The chord structure (voicing) does not change when you
  press them: only the fundamental moves, and every chord note follows it.
  **OCT− / OCT+** cycle the structure instead: 5, m, sus4 (doom metal);
  m9, m13, maj9, maj7#11 (doom jazz); -Yo, -Clus1, -Clus2, -In (gagaku and
  clusters) — plus tritone voicings (5b5, mb5, 7b5, m7b5) and a ♯5 minor
  in doom metal, diminished/augmented stacks in death metal, quartal and
  m11 voicings in fusion, the Hendrix 7#9 and 7b9 in psychedelic,
  maj#11 and 7#5 in progressive,
  lydian/open-modal colours in spiritual jazz, and whole-tone/cluster
  stacks in free jazz, minor-pentatonic/dorian in stoner and phrygian/blues-dissonant in sludge. See `docs/SOUND_PROFILES.md` §7. The screen shows the combined chord name (fundamental +
  structure) and the structure's kind. A change morphs slowly, like hands
  moving on strings.
- **Held chords evolve.** Leave a chord playing for minutes and it keeps
  moving on its own: detune, brightness and drive drift slowly (long-period
  LFOs plus random walks), an extension voice steps a semitone or two every
  half-minute or so, and the room feedback fades slowly in and out over
  the hold (the **K2** knob sets the fade-in time, 30 s by default up to
  480 s; **SEQ** steps 30/60/120/240/480 s) — watch the `HOLD` clock. The chord itself never changes identity;
  only the next key replaces it.
- **Right keys are solo only** — a sustaining lead in the chosen timbre. It
  is a separate instrument with its own fixed base (B3 upwards): changing
  the chord, its transpose or its octave never retunes the solo. The LFO
  button raises the solo by its own octaves (+1, +2).

## Instruments and sub-bass

- **FX** cycles the pages **home → FX → chord → home**. On the **FX page**
  every knob edits the current solo instrument's timbre (SELECT LP,
  ALGO DRIVE, PRESET DETUNE, K1 VIBRATO, K2 AM, K3 NOISE, K4 FORMANT;
  instruments start clean and edits are stored per instrument); on
  the **chord page**
  every knob is a chord control (SELECT chord volume, ALGO structure,
  PRESET chord timbre, K1 fundamental, K2 sub level, K3 sub f/2–f/4,
  K4 swell/attack). Chord timbre on the home page is the PRESET knob
  (9 profiles): electric guitar (pick
  transient, bright), electric bass guitar (dark, fundamental-heavy), pad
  (slow swell), plus SUNN GTR, FUZZ GTR, SHO PAD, ORG PAD, BLACK ONE and
  LIFE METAL (the last two from the official album releases).
- **SEL** cycles the solo preset (21): electric guitar, bass guitar, cello,
  baritone saxophone, growl vocal, bassoon, lead keyboard, and the research
  presets SUNN BOW, PEDAL STK, TREM PICK, SLEEP LD, FUZZ DOOM, SLUDGE BS,
  AMP CELLO, DARKJAZZ, HICHIRIKI, RYUTEKI, ORGAN, BLACK ONE, LIFE METAL, SITAR — see
  `docs/SOUND_PROFILES.md` for the evidence behind each. Each preset plays
  in its own register (bass-family presets an octave below the key base,
  hichiriki/ryūteki an octave above); the screen note name always shows
  the sounding pitch. The growl is
  noise plus a buzzing source through a vowel shaper (three formants):
  **GLO** cycles the vowel (AH, EH, EE, OH, OO — it morphs over ~1 s), and
  pressing a new solo key while GROWL is active moves to the next vowel.
- **ENV** switches the sub-bass oscillator that always follows the chord
  fundamental: **F/2** (one octave below) or **F/4** (two below).

## Controls

- **K1 SOLO VOL · K2 FB TIME · K3 FB DENSITY · K4 SOLO INST** — the four
  knobs belong to the solo side: solo level; feedback fade-in time
  (30–480 s on a log scale, default 30 s; the SEQ button steps
  30/60/120/240/480 s); room-feedback amount; and solo instrument
  selection (the SEL button does the same). Amp gain, detune spread,
  tremolo and sub-bass level are fixed at their defaults.
- **SELECT** is the chord volume (the chord stack's level into the amp;
  solo level is K1). **EDIT** cycles the cabinet IR — six real measured
  responses (Jester Dyne Brutal Pack, CC0): COOKIE MONSTER (V30/SM57),
  OCTOBER 32TH (DV-77/SM57), KITTEN SLAYER (Rockdriver/e606),
  KAIJU TAMER, WORLD COLLIDER (V30/SM57), BIG BUBBA (mixed speakers).
  Switching crossfades; levels are matched across cabs.
- **PRESET** knob selects the chord timbre (electric guitar, electric bass
  guitar, pad profiles — the FX button does the same). **ALGO** stages the
  next chord structure; it engages on the next left-key press. **OCT− /
  OCT+** change the structure immediately, at the same fundamental; the
  solo pitch never moves. There is no transpose or solo-level knob any
  more — the left keys give every fundamental.
- **HOME** resets the structure and the fundamental — back to E5.
- **SAVE** stores the panel; the button stays lit while there are unsaved
  changes. **MASTER** is the volume.

MIDI follows the same split: notes below C3 pick fundamentals, notes above set the
solo by absolute pitch from its fixed base. Note-off does nothing — the
drone never releases.

## Sound

Sub sine at the chord fundamental (f/2 or f/4) under four voices playing a
real EBow guitar recording looped and pitch-tracked to the chord; a detuned pair for the solo (no sub octave), through the chosen
timbre's filter, vibrato and (for voices like the growl) formants. Note
and chord changes carry instrument-shaped attacks (pick/bow/tongue
transients, pluck decay, pitch scoop). Together
into one amp: drive, soft clip, supply sag, second clip, the cabinet IR (a
real measured cabinet IR convolution, 1024 taps), a 20 Hz highpass,
slow stereo tremolo and two static feedback delays for room air, plus a
subtle granular reverb shared by both sections (tiny detuned grains
clouded from each section itself; chord wet via the **ARP** button
(OFF, SUBTLE (the default), MORE, BIG), solo wet fixed subtle). Air and
smear, no recognisable echo.
