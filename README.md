# FMM-O)))

An always-on drone instrument for the M-VAVE FM-1, recreating the sound of
**Sunn O)))**: an ultra-low chord stack (sub sine + detuned saws) driven into a
saturated, sagging amp, with slow tremolo and room feedback. Turn it on and it
is already droning; the keys and knobs only move it.

**Status: v0 skeleton.** The audio graph in `app/engine/drone.c` is provisional
and will be reshaped to the detailed design spec. This project is entirely
separate from NIMB-101 and FMtron — no shared code, settings or presets.

Built on [fm1-base](https://github.com/charlesvestal/fm1-base) (MPL-2.0) and
felucca-bsp, the hardware layer of
[Felucca](https://github.com/hugelton/Felucca) (GPL-3.0; the firmware here is
MPL-2.0 like the template it starts from, and the engine files carry their own
SPDX lines). Felucca itself is a synth firmware; FMM-O))) uses only its
platform layer, the same way NIMB-101 does.

## Sound (v0)

```text
sub sine (root-12) + 4 detuned saws (voicing) -> per-voice lowpass
-> preamp drive -> soft clip -> sag (supply ducking)
-> clip + even harmonic -> speaker LP + 20 Hz HP
-> slow tremolo (L/R offset) -> air (two modulated feedback delays)
```

Voicings: `POWER` (0,0,7,12), `MAJOR` (0,4,7,12), `MINOR` (0,3,7,12),
`OPEN` (0,7,12,19), always over the root-12 sub.

## Controls

| Control | Action |
| --- | --- |
| Keys | set the drone root (key 0 = E1, up the low range); releasing a key does **not** stop the drone |
| OCT− / OCT+ | transpose the root by an octave (E1–E3) |
| HOME | back to the default root E2 |
| SELECT / PRESET knobs | cycle the voicing |
| ALGO knob | root ± 1 semitone |
| K1 / K2 / K3 / K4 | GAIN (amp drive) · DETUNE (root pair spread) · TREM (rate) · AIR (room feedback) |
| SAVE | store the panel (lit while unsaved) |
| MASTER | volume |

MIDI note-on glides the root to the played pitch (clamped E1–E3); note-off
leaves the drone sounding.

## Layout

```text
fmm-o/
  app/
    app.c app.h      panel, screen, settings (fm1-base template contract)
    engine/          the drone engine (drone.c compiled -O2, pure DSP)
    fm1.toml         build settings (ble = false, companion = true)
    tests/           host-simulator scripts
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

The browser build compiles the real `app.c` + `engine/drone.c` to WebAssembly
through fm1-base's host simulator (`../fm1-base`, felucca-bsp in its `bsp/`).

## Licence

MPL-2.0 (see the SPDX lines in the sources and `app/LICENSES` inherited from
the template). M-VAVE and FM-1 are trademarks of their respective owners;
FMM-O))) is not affiliated with M-VAVE, Hügelton, or Sunn O))).
