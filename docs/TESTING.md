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
The cab convolution runs decimated at 22050 Hz (512 taps, ~11M MAC/s)
and the tremolo/vibrato/pitch math is per-block; with that, the current
build runs clean at the chip's own 240 MHz in this browser (no
"runs out of time" warning; status line ~36% load on this host — the
warning is about emulated audio pacing on the host, not measured silicon
load, and it fluctuates with host load). Still measure real CPU headroom
on hardware.

## 4. Native runner (optional)

`fm1-live` (in the fm1-emu repo) runs a `.fwsc` natively with audio/MIDI
and a headless `--remote` JSON-RPC interface (`FM1.getAudioMetrics`,
`FM1.getLcd`, `FM1.pressButton`, …) for scripted tests. Building it on
this machine needs MSVC `link.exe` (Visual Studio Build Tools), which is
not installed here; the browser route above covers the same firmware
binary. The browser emulator build (fm1-base `--web`) remains the quick
sound-design loop; fm1-emu is the gate for "does the real binary boot,
draw, save and sound right on the chip".
