# FMM-O)))

**[Install firmware](https://tower0fsilence.github.io/FMM-O-/install/) ·
[Backup settings](https://tower0fsilence.github.io/FMM-O-/backup/) ·
[Browser emulator](https://tower0fsilence.github.io/FMM-O-/emu/) ·
[Cheat sheet](docs/CHEAT-SHEET.md) ·
[Manual](https://tower0fsilence.github.io/FMM-O-/manual/)**

A drone/doom firmware instrument for the M-VAVE FM-1, recreated from the
Felucca platform (fm1-base). Boot opens silent — nothing sounds until the
first key press on each side.

**Unique points**

- **Real measured cabinet IRs — a core design point:** six real
  guitar-cabinet impulse responses (Jester Dyne Brutal Pack, CC0 —
  Celestion Vintage 30, Eminence DV-77, Rockdriver speakers with SM57/e606
  mic positions) are built into the firmware, **one independent cabinet per
  section** (chord and solo can run different IRs). Each IR is
  onset-trimmed, tapered and RMS-matched across slots so switching
  cabinets changes character, not volume. Convolution runs at quarter rate
  with cascaded halfband decimation and zero-order-hold reconstruction —
  the lightest alias-controlled method — and IR changes crossfade instead
  of clicking.
- **Split keyboard, two independent instruments:** left keys set chord
  fundamentals across 36 structures that never retune the solo side; right
  keys play sustaining solo notes (hit or slide, duophonic). Same-key
  press fades that side out; any key on the side brings it back.
- **Real recorded attacks:** Karplus–Strong string voices are excited by
  pitch-matched CC0/public-domain attack recordings, with a sustained
  drone body underneath so held notes drone indefinitely instead of
  decaying.
- **Designed saturation chain:** cubic soft-clipper (no tanh alias fizz)
  with inter-stage tone-stack EQ per preset, pre/post anti-alias
  filtering, and amp sag that breathes slowly.
- **Generative behaviour:** a granular reverb engine with independent
  wet/grain controls, a hold-built room-feedback loop, and slow
  amplitude/brightness wander keep long drones evolving.
- **Second-core rendering:** the chord section runs on core 2 at full rate
  so both sections sound together without dropouts.
- **Tested and tuned on real hardware:** every preset and level balance
  was verified with USB captures from a physical FM-1 unit, not only in
  simulation; the host simulator renders identical settings for
  comparison.
- Installs on both FM-1 flash parts and resumes safely if interrupted —
  see the install page and manual.

**Status:** implemented and hardware-verified (host suite + on-device
tuning). This project is entirely separate from NIMB-101 and FMtron — no
shared code, settings or presets.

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
  follows it (~0.5 s voice glide). The **ALGO knob** cycles the structure
  instead (palette below); **OCT−/OCT+** shift the *solo* octave (stock
  FM-1 semantics).
- **Right (keys 12–26) — solo only.** A sustaining lead voice with its own
  fixed base (`59 + key index + 12 × solo octave`, B3 upwards, plus a
  per-instrument register offset). The two sections are **separate
  instruments**: changing the fundamental, structure or chord timbre never
  retunes or restarts the solo, and vice versa. The LFO button pushes the solo up
  by its own octaves (0–2). Also sustains until the next solo key. Its level
  is the K1 knob (home page).

### Instruments

Both sections are timbre-parameterised voices (waveform, lowpass, drive,
attack, vibrato, noise, formants) sharing one amp:

- **Chord timbres** (PRESET knob, 9 profiles in the guitar/bass/pad
  families): `E.GUITAR` (bright saws, pick transient), `E.BASS`
  (fundamental-heavy, dark, stronger sub), `PAD` (triangle swell), plus
  research profiles `SUNN GTR` (feedback-swelling stack), `FUZZ GTR`,
  `SHO PAD` (gagaku shō aitake bloom), `ORG PAD` (endless organ chords),
  `BLACK ONE` (2005: low droning riff) and `LIFE METAL` (2019: luminous
  analogue stack) — from the official album releases on YouTube.
- **Solo timbres** (SEL button cycles, **15 presets**, pitch-continuous
  switching): `E.GUITAR`, `E.BASS`, `CELLO`, `BAR.SAX` (dark-jazz bari with
  growl flutter), `GROWL` (see below), `BASSOON`, `SUNN BOW` (bowed/Ebow
  guitar), `TREM PICK` (11 Hz picking chop), `FUZZ DOOM` (stacked vintage
  fuzz), `ORGAN`, `SITAR`, `SCREAM` (black-metal shriek), `ANGEL CHOIR`
  (formant vowel swell), `ETHEREAL` (slow pad bloom) and `MDB CLEAN`
  (My Dying Bride-reference clean guitar: warm neck pickup, chorus
  detune, long arpeggio ring). Each instrument
  plays in its own register; switching instruments compensates
  key/octave so the sounding pitch stays put. Research basis:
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

### Chord structures (ALGO knob, in order)

The structure is the voicing's interval set, applied to whichever
fundamental the left keys select — e.g. structure `-In5` on fundamental F♯
sounds as F#-In5. The ALGO knob steps through all 36 structures
(doom-metal usage first; categories in `drone_struct_cat`):

`5, m, mpent, phr, blues, m7b5, mb5, 5b5, dor, sus4, sus2, -Yo5, -Yo,
-In, dim, aug, m#5, 7b5, -Yo9, m9, m13, maj9, maj7#11, -Clus1, -In5,
7#9, 7b9, maj#11, 7#5, maj9#11, quart, m11, -Clus2, -Clus3, wtone, clus`

A sub sine always tracks the chord fundamental (f/2 or f/4, ENV button).
The **PRESET knob** selects the chord timbre (electric guitar / electric
bass / pad profiles). The **ALGO knob** cycles the structure immediately
(no staging); **OCT−/OCT+** shift the solo octave and never touch the
chord. HOME goes to the home page and unmutes both sections; pressing
HOME again resets structure and fundamental — back to E5. There is no
semitone-transpose knob: the left keys give every fundamental.

### Generative evolution (chords held for minutes)

A held chord is never static. While a chord sustains: three incommensurate
long LFOs (47/83/131 s) and slow random-walk drifts modulate detune,
brightness (voice lowpass), drive and sub level; each voice's tuning wanders
a few cents; every ~18–50 s an extension voice steps ±1–2 semitones and
glides there (the chord's colour evolves, its identity doesn't); and the
room-air feedback **fades slowly in and out** over the hold (triangle
cycle: in over the fade time, back out over the same time, repeating) —
the fade-in time is adjustable on the **SPACE page (K4)** (30–480 s, log scale, default **30 s**, shown as `FB 30S` on screen). On top of that, a **slow swelling layer** keeps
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
-> CABINET IR: mono FIR convolution (128 taps @5512 Hz, decimated from the measured IRs; first 128 taps hold >=98% of the energy) of a real measured IR, switchable per section, crossfaded
-> 20 Hz highpass -> slow stereo tremolo -> air (two static feedback delays, fixed subtle level, builds with hold time; no knob)
+ granular reverb (same engine, chord and solo taps with separate wet levels and shared grain size/density/pitch/spread/damp — reverb page; ARP presets set chord wet)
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
| FX button | cycle pages home → FX page → chord page → space page → reverb page (FX knobs edit the current solo instrument: LP/DRIVE/DETUNE/VIBRATO/AM/NOISE/FORMANT, stored per instrument; chord-page knobs: CH.VOL/STRUCTURE/CH.INST/FUNDAMENTAL/SUB LVL/SUB DIV/SATURATION; space-page knobs: CH PAN/SO PAN/DLY TIME/DLY LVL/GLIDE (hit↔slide)/DUO/FB TIME; reverb-page knobs: CH.WET/SO.WET/SIZE/DENSITY/PITCH/SPREAD/DAMP) |
| SEL button | cycle solo instrument (15 timbres, pitch-continuous) |
| ENV button | sub-bass oscillator f/2 ↔ f/4 |
| LFO button | solo octave up (0→1→2→0) |
| GLO button | growl vowel cycle (AH→EH→EE→OH→OO) |
| EDIT button | chord-section cabinet IR (6 IRs) |
| ARP button | granular reverb level: OFF → SUBTLE (default) → MORE → BIG |
| SEQ button | solo-section cabinet IR (6 IRs, independent of chord) |
| K1 / K2 / K3 / K4 | SOLO VOL · solo octave (0–2, like LFO button) · FB DENSITY (room-feedback amount) · solo instrument (like SEL); on the FX page they edit the solo instrument's timbre; FB TIME is on the SPACE page (K4) |
| SELECT knob | chord volume |
| ALGO knob | chord structure down/up, immediate |
| PRESET knob | chord timbre (guitar/bass/pad profiles) |
| OCT− / OCT+ | solo octave down/up (stock FM-1 semantics; structure is ALGO) |
| HOME | go to home page + unmute both sections; press again (on home page) to reset structure+fundamental to E |
| SAVE | store the panel (lit while unsaved) |
| MASTER | volume |

MIDI mirrors the split: notes below C3 (48) select fundamentals 0–11 (C2 = E1),
notes at/above C3 set the solo by absolute pitch — converted to a key index
from the solo's fixed base, independent of the current chord. Note-offs
release the solo voice (duophonic second voice releases; in slide mode the
pitch glides back to a still-held key). Two solo keys held at once sound
together (duophonic, hit mode); releasing one returns to the other.

One-page summary: [`docs/CHEAT-SHEET.md`](docs/CHEAT-SHEET.md). Full
manual: [`app/docs/MANUAL.md`](app/docs/MANUAL.md). Settings back up and
restore over USB from the site's backup page (or `fm1_backup.py`).

## Layout

```text
fmm-o/
  app/
    app.c app.h      panel, screen, settings (fm1-base template contract)
    engine/          the drone engine (drone.c compiled -O2, pure DSP)
    fm1.toml         build settings (ble = false, companion = true, backup = true)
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

- Hardware CPU peak and glitch-free audio are **unverified**: the
  quarter-rate cabinet FIR (256 taps @11025 Hz per section, doubled
  briefly on cab change) is the main cost; clean at 240 MHz in fm1-emu
  (~47–66% load there depending on stress). Measure on a
  real FM-1 before calling a release glitch-free.
- The repository is `Tower0fSilence/FMM-O-` (with dash, as created);
  URLs in `fm1.toml` (repo + install page on GitHub Pages) match it.
  Release metadata (`install`, `screenshot`, backup) is complete; see
  `docs/RELEASE.md` for the publish sequence.
- Tremolo depth and chord swell are fixed (rate and attack are chosen, not
  knobbed); user WAV IR loading is not implemented.
- Instrument profiles are first-pass parameterisations (the growl/vocal and
  reeds are suggestive, not physical models); retuning a profile is a table
  edit in `app/engine/drone.c`.

## Licence

MPL-2.0 (see the SPDX lines in the sources). M-VAVE and FM-1 are trademarks of
their respective owners; FMM-O))) is not affiliated with M-VAVE, Hügelton, or
Sunn O))).
