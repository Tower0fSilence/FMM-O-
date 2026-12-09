# Testing FMM-O))) in fm1-emu

[fm1-emu](https://github.com/joakimeriksson/fm1-emu) (MIT) emulates the
FM-1's JieLi AC791N chip itself — CPU, screen, keys, knobs, audio — and
runs real `.fwsc` packages unchanged, in the browser or natively. It is a
much stronger test than the fm1-base host simulator: the actual pi32v2
firmware binary, built for the actual chip, executing on an emulated chip.

Local checkout: `C:\Users\User\fm1\fm1-emu` (same repo, kept current).

## 1. Build the package

On this Windows machine (Docker-backed JieLi toolchain):

```text
python tools\build_fwsc_windows.py
```

Produces `app\build\fmm-o.fwsc` (identity `FM-1_10200`). The script works
around the Windows-host issues in fm1-base's build (no `os.getuid`,
`Path("/work")`, backslash paths, broken symlink extraction of the pinned
toolchain) without modifying fm1-base. On Linux CI the normal path is
`./build.sh` (the release workflow does the same on Ubuntu).

## 2. Run it in the browser emulator

1. Open <https://joakimeriksson.github.io/fm1-emu/>.
2. Open your local package (`fmm-o.fwsc`) with the page's file opener —
   the page lists it as `fmm-o (your file)`.
3. Press **Start**. The firmware boots on the emulated chip; the LCD
   shows the FMM-O))) panel (chord/solo split keyboard highlighted,
   HOLD clock counting, LEVEL moving).
4. Play with the computer keyboard (letters row = panel keys), mouse
   drag/scroll on knobs, the panel buttons, or a MIDI keyboard.
   The page keeps the firmware's flash saves between visits.

## 3. Clock-speed note (important)

The page defaults to a 100 MHz emulated clock and warns *"fmm-o runs out
of time at 100 MHz … its own sound breaks up"*, offering higher clocks.
The cab convolutions run decimated at 11025 Hz (256 taps per section, ~5.6M MAC/s for both sections together)
and the tremolo/vibrato/pitch math is per-block; with that, the current
build runs clean at the chip's own 240 MHz in this browser (no
"runs out of time" warning; status line ~36% load on this host — the
warning is about emulated audio pacing on the host, not measured silicon
load, and it fluctuates with host load). Still measure real CPU headroom
on hardware.

A second, different warning — *"The sound drops out although the emulator
has time to spare (load N%): this device's audio buffer is too small"* —
is the emulator's host audio callback underrunning its small default
(`interactive`) buffer, not firmware load. Open the page with
`?mhz=240&latency=playback` (or click its "Use a larger audio buffer"
button; it is remembered) to silence it; the only cost is a little more
key latency in the emulator.

## 4. Native runner (optional)

`fm1-live` (in the fm1-emu repo) runs a `.fwsc` natively with audio/MIDI
and a headless `--remote` JSON-RPC interface (`FM1.getAudioMetrics`,
`FM1.getLcd`, `FM1.pressButton`, …) for scripted tests. Building it on
this machine needs MSVC `link.exe` (Visual Studio Build Tools), which is
not installed here; the browser route above covers the same firmware
binary. The browser emulator build (fm1-base `--web`) remains the quick
sound-design loop; fm1-emu is the gate for "does the real binary boot,
draw, save and sound right on the chip".

## 5. Host-simulator test suite (Windows)

The scripted expectations in `app/tests/basic.txt` (panel behaviour,
engine state via `expect`, rendered audio level, spoken announcements)
run against the fm1-base host simulator, which needs a native C compiler.
Install MinGW-w64 GCC once:

```text
winget install -e --id BrechtSanders.WinLibs.POSIX.UCRT
```

Then build and test in one go:

```text
build-host-test.cmd
```

The wrapper prepends the WinLibs `mingw64\bin` to `PATH`, sets `CC=gcc`
(MinGW ships no `cc.exe`) and `X0X_FONTSET=terminus` (the Windows Pillow
wheels have no raqm/FriBiDi), runs `tools/build.py app --host`, then
`app\build\host\fmm-o_host.exe app\tests\basic.txt app\build\host`.
It exits non-zero if any expectation fails; screenshots and `drone.wav`
land in `app\build\host\`. Fresh shells won't see the winget `PATH`
entry until they are restarted, which is why the wrapper sets it itself.
