# FMM-O)))

FMM-O))) is an always-on drone instrument for the M-VAVE FM-1. It recreates the
Sunn O))) sound world: a chord stack tuned down to E1–E3, driven into a
saturated amp with slow tremolo and the feedback of a loud room. There is no
note-off: press a key and the whole stack glides to that root and stays there.

## Controls

- **Keys** set the root (leftmost key = E1); releasing a key never stops the drone.
- **OCT− / OCT+** transpose the root by an octave. **HOME** returns to E2.
- **SELECT / PRESET** cycle the voicing: POWER, MAJOR, MINOR, OPEN.
- **ALGO** moves the root one semitone at a time.
- **K1 GAIN · K2 DETUNE · K3 TREM · K4 AIR** — amp drive, spread of the paired
  roots, tremolo rate, room feedback.
- **SAVE** stores the panel; the button stays lit while there are unsaved changes.
- **MASTER** is the volume.

MIDI note-on sets the root (clamped to E1–E3, with a slow glide); note-off is
ignored by the drone itself.

## Sound

Sub sine at root−12 under four detuned saws, per-voice lowpass, two clipping
stages with supply sag between them, a dark speaker lowpass, slow stereo
tremolo, and two modulated feedback delays for room air. This is a v0 graph;
the detailed design is being revised into `engine/drone.c`.
