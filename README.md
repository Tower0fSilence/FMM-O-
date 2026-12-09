# FMM-O)))

A drone instrument for the M-VAVE FM-1, recreating the sound of **Sunn O)))**:
an ultra-low chord stack driven into a saturated, sagging amp, with slow
tremolo, room feedback and switchable cabinet IRs. Turn it on and it is
already droning; the keyboard only moves it. **Nothing releases** — chords and
solo notes sustain until the next one is pressed.

**Status: v1.** The split keyboard, chord palette, solo voice and cabinet IRs
are implemented and browser/host-verified; hardware CPU and audio gates remain
(unmeasured locally — see below). This project is entirely separate from
NIMB-101 and FMtron — no shared code, settings or presets.

Built on [fm1-base](https://github.com/charlesvestal/fm1-base) (MPL-2.0) and
felucca-bsp, the hardware layer of
[Felucca](https://github.com/hugelton/Felucca) (GPL-3.0; this firmware is
MPL-2.0 like the template it starts from). Felucca itself is a synth firmware;
FMM-O))) uses only its platform layer, the same way NIMB-101 does.

## The split keyboard

The 27 keys are divided in two, with a bright rule on screen:

- **Left (keys 0–11) — chords only.** Each key is one fixed voicing from the
  palette below, rooted around E1. Pressing a key morphs the whole stack to
  that chord (~0.5 s voice glide) and it sustains there.
- **Right (keys 12–26) — solo only.** A bowed lead voice (detuned saw pair +
  sub octave, delayed vibrato) starting at F2, chromatic up. Also sustains
  until the next solo key. Its level is the ALGO knob.

### Chord palette (left keys, in order)

| Key | Chord | Kind |
| --- | --- | --- |
| 0 | E5 | doom metal — root/fifth/octave/twelfth |
| 1 | Em | doom metal |
| 2 | Eb5 | doom metal — tuned-down power |
| 3 | Asus4 | doom metal |
| 4 | Em9 | doom jazz — ♭3, ♭7, 9 |
| 5 | Dm13 | doom jazz — ♭3, ♭7, 13 |
| 6 | Fmaj9 | doom jazz |
| 7 | BbMaj7♯11 | doom jazz |
| 8 | D-Yo | gagaku — yō pentatonic colour |
| 9 | E-Clus1 | gagaku cluster — semitone crunch |
| 10 | A-Clus2 | gagaku cluster — whole-step + tritone |
| 11 | D-In | gagaku — in colour |

A sub sine always doubles the root an octave down. PRESET transposes all
chord roots by semitone (±12); OCT± shifts everything (both sections) by
octave; HOME resets transposes and returns to chord 0 (E5).

## Sound

```text
chord stack (sub + 4 saws) ┐
solo voice (sub + saw pair, vibrato) ┘ -> sum
-> preamp drive -> soft clip -> sag (supply ducking)
-> clip + even harmonic
-> CABINET IR: mono 512-tap FIR convolution, switchable, crossfaded
-> 20 Hz highpass -> slow stereo tremolo -> air (two modulated feedback delays)
-> safety clip
```

Cabinet IRs are built in and synthetic: at boot an impulse is run through each
cab's resonant network (lowpass + two peaks), early reflections are added and
the tail tapered; every IR is normalised to unity gain at DC so the low drone
keeps its level when you switch cabs. SELECT cycles them mid-drone (23 ms
crossfade, no click):

`MODEL-T 4x12` · `V30 4x12` · `GREENBACK 4x12` · `BASS 8x10` · `WOOD 2x12` · `FLAT`

These are modelled cabinet responses, not captures of specific commercial
cabinets; loading your own WAV IRs is future work (it needs a file path
through the companion services).

## Controls

| Control | Action |
| --- | --- |
| Left keys 0–11 | pick a chord (sustains) |
| Right keys 12–26 | pick a solo note (sustains) |
| K1 / K2 / K3 / K4 | GAIN (amp drive) · DETUNE · TREM (rate) · AIR (room feedback) |
| SELECT knob | cabinet IR |
| ALGO knob | solo level |
| PRESET knob | chord transpose, semitone |
| OCT− / OCT+ | global octave (both sections) |
| HOME | reset transposes, back to E5 |
| SAVE | store the panel (lit while unsaved) |
| MASTER | volume |

MIDI mirrors the split: notes below C3 (48) select chords 0–11 (C2 = chord 0),
notes at/above C3 play the solo voice. Note-off is ignored by design.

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

Engine harness (stats per 250 ms, chord/cab/solo switches mid-render):

```text
emcc -O2 -I ../fm1-base/include -I app/engine app/engine/drone.c tools/drone_harness.c -o /tmp/harness.js && node /tmp/harness.js
```

## Known gates / TODO

- Hardware CPU peak and glitch-free audio are **unverified**: the 512-tap FIR
  is the main cost (22.6M MAC/s, doubled briefly on cab change). Measure on a
  real FM-1 before calling a release glitch-free.
- `fm1.toml` still needs `install` and `screenshot` for a release build; the
  `repo` URL assumes `Tower0fSilence/FMM-O`, which must be created.
- Tremolo depth and chord swell are fixed in v0/v1 (rate and attack are
  chosen, not knobbed); user WAV IR loading is not implemented.

## Licence

MPL-2.0 (see the SPDX lines in the sources). M-VAVE and FM-1 are trademarks of
their respective owners; FMM-O))) is not affiliated with M-VAVE, Hügelton, or
Sunn O))).
