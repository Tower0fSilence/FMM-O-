# FMM-O)))

A drone instrument for the M-VAVE FM-1, recreating the sound of **Sunn O)))**
and its neighbouring worlds — Sleep, OM, Electric Wizard, Melvins and
Crowbar doom/stoner/sludge, doom jazz, gagaku, fusion, prog, psych,
spiritual and free jazz (see `app/docs/SOUND_PROFILES.md`):
an ultra-low chord stack driven into a saturated, sagging amp, with slow
tremolo, room feedback and switchable cabinet IRs. Turn it on and it is
already droning; the keyboard only moves it. **Nothing releases** — chords and
solo notes sustain until the next one is pressed.

**Status: v2.** The split keyboard, chord palette with instrument timbres,
solo voices, sub-bass divider and cabinet IRs are implemented and
browser/host-verified; hardware CPU and audio gates remain (unmeasured
locally — see below). This project is entirely separate from NIMB-101 and
FMtron — no shared code, settings or presets.

Built on [fm1-base](https://github.com/charlesvestal/fm1-base) (MPL-2.0) and
felucca-bsp, the hardware layer of
[Felucca](https://github.com/hugelton/Felucca) (GPL-3.0; this firmware is
MPL-2.0 like the template it starts from). Felucca itself is a synth firmware;
FMM-O))) uses only its platform layer, the same way NIMB-101 does.

## The split keyboard

The 27 keys are divided in two, with a bright rule on screen:

- **Left (keys 0–11) — fundamentals only.** Each key is one fundamental
  note (chromatic from E1: E, F, F♯, G, …). The chord **structure** stays
  exactly the same — only the fundamental changes, and every chord note
  follows it (~0.5 s voice glide). OCT−/OCT+ cycle the structure instead
  (palette below).
- **Right (keys 12–26) — solo only.** A sustaining lead voice with its own
  fixed base (`59 + key index + 12 × solo octave`, B3 upwards). The two
  sections are **separate instruments**: changing the chord, its transpose
  (PRESET) or its octave (OCT±) moves only the chord fundamental and its
  voicing — the solo pitch never follows. The LFO button pushes the solo up
  by its own octaves (0–2). Also sustains until the next solo key. Its level
  is the ALGO knob.

### Instruments

Both sections are timbre-parameterised voices (waveform, lowpass, drive,
attack, vibrato, noise, formants) sharing one amp:

- **Chord timbres** (FX button cycles, 9 profiles in the guitar/bass/pad
  families): `E.GUITAR` (bright saws, pick transient), `E.BASS`
  (fundamental-heavy, dark, stronger sub), `PAD` (triangle swell), plus
  research profiles `SUNN GTR` (feedback-swelling stack), `FUZZ GTR`,
  `SHO PAD` (gagaku shō aitake bloom), `ORG PAD` (endless organ chords),
  `BLACK ONE` (2005: low droning riff) and `LIFE METAL` (2019: luminous
  analogue stack) — from the official album releases on YouTube.
- **Solo timbres** (SEL button cycles, **20 presets**): the originals
  `E.GUITAR`, `E.BASS`, `CELLO`, `BAR.SAX`, `GROWL` (see below), `BASSOON`,
  `KB LEAD`, plus research presets `SUNN BOW` (bowed/Ebow guitar),
  `PEDAL STK` (saturated pedal into a stack, rolled-off top), `TREM PICK`
  (11 Hz picking chop), `SLEEP LD` (compressed endless sustain, mid-forward),
  `FUZZ DOOM` (stacked vintage fuzz), `SLUDGE BS` (split clean/dirty bass),
  `AMP CELLO` (cell through a guitar stack), `DARKJAZZ` (breathy Bohren sax),
  `HICHIRIKI` (penetrating gagaku reed, enbai wobble), `RYUTEKI` (bamboo
  flute), `ORGAN` (church-organ lead), `BLACK ONE` (tremolo-picked lead
  over the drone, from the 2005 album) and `LIFE METAL` (bright modal
  lead from the Albini tape sessions — see §6 of the profiles doc).
  Research basis for every preset:
  [`app/docs/SOUND_PROFILES.md`](app/docs/SOUND_PROFILES.md).

`GROWL` is built, as it should be, from **noise + a vowel shaper**: a
saw/square vocal-fold buzz plus a noise exciter gated by the ~27 Hz
roughness AM, all shaped by a three-formant vowel filter bank
(F1/F2/F3 per vowel, Peterson & Barney values). Vowels are `AH EH EE OH OO`;
the GLO button cycles them, each new solo key advances to the next vowel
while GROWL is active, and changes **morph** (~1.2 s coefficient glide)
instead of jumping. The screen shows e.g. `GROWL EE`.

### Sub-bass oscillator

The chord always carries a sine sub-bass oscillator locked to the chord
fundamental. ENV toggles it between **f/2** (one octave below the root) and
**f/4** (two octaves below). It is independent of the chord timbre, so a pad
chord still sits on a physical sub, and an E.BASS chord strengthens it.
The sub is routed **after the amp's sag stage** (and the sag follower is a
slow AGC): feeding a 10–20 Hz sine through the fast sag follower made it
pump the whole amp at the sub's frequency — measured AM up to 57% at f/4,
the "motorboating" defect. Post-sag routing drops that to ~1–2%.

### Chord structures (OCT−/OCT+, in order)

The structure is the voicing's interval set, applied to whichever
fundamental the left keys select — e.g. structure `m9` on fundamental F♯
sounds as F#m9. OCT+ steps up the list, OCT− steps down, wrapping around.

| Step | Structure | Kind |
| --- | --- | --- |
| 0 | 5 | doom metal — root/fifth/octave/twelfth |
| 1 | m | doom metal — minor third colour |
| 2 | 5b5 | doom metal — power chord with ♭5 tritone |
| 3 | sus4 | doom metal |
| 4 | m9 | doom jazz — ♭3, ♭7, 9 |
| 5 | m13 | doom jazz — ♭3, ♭7, 13 |
| 6 | maj9 | doom jazz |
| 7 | maj7♯11 | doom jazz |
| 8 | -Yo | gagaku — yō pentatonic colour |
| 9 | -Clus1 | gagaku cluster — semitone crunch |
| 10 | -Clus2 | gagaku cluster — whole-step + tritone |
| 11 | -In | gagaku — in colour |
| 12 | mb5 | doom metal — minor with ♭5 tritone |
| 13 | 7b5 | doom metal — ♭5, ♭7, ♯11 tritone stack |
| 14 | m7b5 | doom metal — half-diminished |
| 15 | m#5 | doom metal — minor with ♯5 |
| 16 | dim | death metal — diminished seventh stack |
| 17 | aug | death metal — augmented stack |
| 18 | quart | fusion — stacked fourths |
| 19 | m11 | fusion — minor 11 |
| 20 | 7#9 | psychedelic — the Hendrix chord |
| 21 | maj#11 | progressive — lydian colour |
| 22 | maj9#11 | spiritual jazz — lydian major (Coltrane harp colour) |
| 23 | sus2 | spiritual jazz — open modal pedal |
| 24 | wtone | free jazz — whole-tone stack |
| 25 | clus | free jazz — tone cluster over the fifth |
| 26 | 7#5 | progressive — dominant augmented |
| 27 | 7b9 | psychedelic — dominant flat nine |
| 28 | mpent | stoner — minor pentatonic stack |
| 29 | dor | stoner — dorian add9 |
| 30 | phr | sludge — phrygian minor (♭2) |
| 31 | blues | sludge — minor blues stack (♭3, ♯4, 5) |

A sub sine always tracks the chord fundamental (f/2 or f/4, ENV button).
The **PRESET knob** selects the chord timbre (electric guitar / electric
bass / pad profiles, like the FX button). **OCT−/OCT+** cycle the chord
structure at the same fundamental right away, while the **ALGO knob**
stages the next structure, which engages on the next left-key press. (The
solo is untouched by all of this.) HOME resets structure and fundamental
— back to E5. There is no semitone-transpose or solo-level knob any more:
the left keys give every fundamental, and the solo level is fixed.

### Generative evolution (chords held for minutes)

A held chord is never static. While a chord sustains: three incommensurate
long LFOs (47/83/131 s) and slow random-walk drifts modulate detune,
brightness (voice lowpass), drive and sub level; each voice's tuning wanders
a few cents; every ~18–50 s an extension voice steps ±1–2 semitones and
glides there (the chord's colour evolves, its identity doesn't); and the
room-air feedback **fades slowly in and out** over the hold (triangle
cycle: in over the fade time, back out over the same time, repeating) —
the fade-in time is adjustable with the **K2 knob** (30–480 s, log scale, default **30 s**) or stepped with the SEQ button (**30 s** / 60 / 120 /
240 / 480 s, default 30 s, shown as `FB 30S` on screen). On top of that, a **slow swelling layer** keeps
the sound breathing like a bow/feedback actually does: per-voice bow
pressure (11–37 s periods, coherently shared) swells amplitude *and*
brightness together with bow-noise riding the pressure, pitch wobbles a
few cents with the bow, attacks bloom over seconds instead of striking,
the amp's sag releases slowly, its idle hiss runs through the cab, and a
post-amp room swell (±24%, ~23 s) lets the whole chord ebb and flow.
Nothing is a naive square (all waveforms are polyBLEP band-limited).
The screen's `HOLD mm:ss` clock shows how long the current chord has
been evolving. Changing the fundamental or the structure resets the
chord's evolution, but the room feedback fade cycle keeps running
independently — and the solo, a separate instrument, is never retuned or
restarted by a chord change.

## Sound

```text
chord stack (sub sine + 4 sampled EBow-loop voices, pitch-tracked) ┐
solo voice (detuned pair, vibrato; no sub) ┘ -> sum
-> preamp drive -> soft clip -> sag (supply ducking)
-> clip + even harmonic
-> CABINET IR: mono 1024-tap FIR convolution of a real measured IR, switchable, crossfaded
-> 20 Hz highpass -> slow stereo tremolo -> air (two static feedback delays, fixed subtle level, builds with hold time; no knob)
+ granular reverb (same engine for chord and solo taps; chord wet via ARP presets, solo wet fixed subtle)
-> safety clip
```

The chord voices play a **real recording**: a CC0 EBow guitar drone
(Gibson SG/P90, Freesound 545877) looped seamlessly and pitch-tracked
per voice — see [`docs/SAMPLE_SOURCES.md`](docs/SAMPLE_SOURCES.md).
(Timbre families still shape it via filter/drive/attack; E.BASS plays
the loop an octave down; the sub-bass oscillator always tracks the
fundamental at f/2 or f/4.) Attacks are modelled per instrument (pick/bow/tongue/chiff transients, pluck decay, pitch scoop — see `docs/SOUND_PROFILES.md` §9).

Cabinet IRs are **real measured responses** from the CC0 Jester Dyne
Brutal Pack (oversized BG412S 4×12; Celestion V30, Eminence DV-77 and
Rockdriver Junior speakers), processed by `tools/convert_ir.py`:
onset-trimmed, first 1024 taps (23 ms — the room tail is dropped, the
engine's air delays do the room), tapered, RMS-matched across slots so
level holds when switching. The EDIT button cycles them mid-drone (23 ms
crossfade, no click):

`COOKIE MONSTER` · `OCTOBER 32TH` · `KITTEN SLAYER` · `KAIJU TAMER` ·
`WORLD COLLIDER` · `BIG BUBBA`

Sources, licences and processing: [`docs/IR_SOURCES.md`](docs/IR_SOURCES.md).
Loading your own WAV IRs at runtime is future work (it needs a file path
through the companion services); swapping the embedded set is a
`convert_ir.py` re-run.

## Controls

| Control | Action |
| --- | --- |
| Left keys 0–11 | pick the fundamental, chromatic from E1 (structure unchanged, sustains) |
| Right keys 12–26 | pick a solo note from its fixed base B3 (sustains) |
| FX button | cycle pages home → FX page → chord page (FX knobs edit the current solo instrument: LP/DRIVE/DETUNE/VIBRATO/AM/NOISE/FORMANT, stored per instrument; chord-page knobs: CH.VOL/STRUCTURE/CH.INST/FUNDAMENTAL/SUB LVL/SUB DIV/SWELL) |
| SEL button | cycle solo instrument (7 timbres) |
| ENV button | sub-bass oscillator f/2 ↔ f/4 |
| LFO button | solo octave up (0→1→2→0) |
| GLO button | growl vowel cycle (AH→EH→EE→OH→OO) |
| EDIT button | cabinet IR |
| ARP button | granular reverb level: OFF → SUBTLE (default) → MORE → BIG |
| SEQ button | feedback fade-in time: 30S → 60S → 120S → 240S → 480S (default 30S) |
| K1 / K2 / K3 / K4 | SOLO VOL · FB TIME (feedback fade-in 30–480 s, log) · FB DENSITY (room-feedback amount) · solo instrument (like SEL); on the FX page they edit the solo instrument's timbre |
| SELECT knob | chord volume |
| ALGO knob | stage next chord structure (engages on next left key) |
| PRESET knob | chord timbre (guitar/bass/pad profiles) |
| OCT− / OCT+ | cycle chord structure down/up (fundamental and solo unaffected) |
| HOME | reset transposes, back to E5 |
| SAVE | store the panel (lit while unsaved) |
| MASTER | volume |

MIDI mirrors the split: notes below C3 (48) select fundamentals 0–11 (C2 = E1),
notes at/above C3 set the solo by absolute pitch — converted to a key index
from the solo's fixed base, independent of the current chord. Note-off is
ignored by design.

## Layout

```text
fmm-o/
  app/
    app.c app.h      panel, screen, settings (fm1-base template contract)
    engine/          the drone engine (drone.c compiled -O2, pure DSP)
    fm1.toml         build settings (ble = false, companion = true)
    tests/           host-simulator scripts
  tools/drone_harness.c   host render of the engine (emcc + node)
  build-web.cmd      browser emulator build (Windows, pinned emsdk)
  build.sh           release build through fm1-base (Linux/CI)
  serve.cmd          serve the emulator on http://localhost:8000/
tests/run_tests.sh   package smoke check for CI
```

## Build

```text
C:\Users\User\fm1\fmm-o\build-web.cmd     browser emulator (no JieLi toolchain)
C:\Users\User\fm1\fmm-o\serve.cmd         http://localhost:8000/
./build.sh                                FM-1 package (needs the JieLi toolchain / CI)
./build.sh --release 0.1                  signed release package
```

Test the real `.fwsc` package on the emulated chip
([fm1-emu](https://github.com/joakimeriksson/fm1-emu)): see
[`docs/TESTING.md`](docs/TESTING.md) — `python tools\build_fwsc_windows.py`
builds the package on Windows, then open it in the browser emulator.

Engine harness (stats per 250 ms, chord/cab/solo switches mid-render):

```text
emcc -O2 -I ../fm1-base/include -I app/engine app/engine/drone.c tools/drone_harness.c -o /tmp/harness.js && node /tmp/harness.js
```

## Known gates / TODO

- Hardware CPU peak and glitch-free audio are **unverified**: the 1024-tap
  FIR is the main cost (512 taps at 22050 Hz decimated, ~11M MAC/s,
  doubled briefly on cab change; clean at 240 MHz in fm1-emu, ~36% load
  there). Measure on a
  real FM-1 before calling a release glitch-free.
- `fm1.toml` still needs `install` and `screenshot` for a release build; the
  `repo` URL assumes `Tower0fSilence/FMM-O`, which must be created.
- Tremolo depth and chord swell are fixed (rate and attack are chosen, not
  knobbed); user WAV IR loading is not implemented.
- Instrument profiles are first-pass parameterisations (the growl/vocal and
  reeds are suggestive, not physical models); retuning a profile is a table
  edit in `app/engine/drone.c`.

## Licence

MPL-2.0 (see the SPDX lines in the sources). M-VAVE and FM-1 are trademarks of
their respective owners; FMM-O))) is not affiliated with M-VAVE, Hügelton, or
Sunn O))).
