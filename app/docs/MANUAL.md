# FMM-O)))

FMM-O))) is an always-on drone instrument for the M-VAVE FM-1. It recreates the
Sunn O))) sound world: a chord stack tuned down to E1, driven into a saturated
amp through a switchable cabinet, with slow tremolo and room feedback. There
is no note-off: press a key and that chord or solo note sustains until the
next key replaces it.

## The keyboard is split in two

- **Left keys are chords only** — twelve fixed voicings rooted around E1:
  E5, Em, Eb5, Asus4 (doom metal); Em9, Dm13, Fmaj9, BbMaj7#11 (doom jazz);
  D-Yo, E-Clus1, A-Clus2, D-In (gagaku and clusters). The screen shows the
  chord name and its kind. A change morphs slowly, like hands moving on strings.
- **Right keys are solo only** — a bowed lead voice from F2 up, chromatic,
  with a vibrato that blooms after each note. It also sustains until changed.

## Controls

- **K1 GAIN · K2 DETUNE · K3 TREM · K4 AIR** — amp drive, spread of the
  detuned pairs, tremolo rate, room feedback.
- **SELECT** cycles the cabinet IR: MODEL-T 4x12, V30 4x12, GREENBACK 4x12,
  BASS 8x10, WOOD 2x12, FLAT. Switching crossfades; level at the low end is
  matched across cabs.
- **ALGO** is the solo level. **PRESET** transposes the chord roots by
  semitone. **OCT− / OCT+** shift both sections by an octave.
- **HOME** resets the transposes and returns to the E5 chord.
- **SAVE** stores the panel; the button stays lit while there are unsaved
  changes. **MASTER** is the volume.

MIDI follows the same split: notes below C3 pick chords, notes above play the
solo. Note-off does nothing — the drone never releases.

## Sound

Sub sine at root−12 under four detuned saws for the chord; sub octave plus a
detuned saw pair for the solo. Together into one amp: drive, soft clip, supply
sag, second clip, the cabinet IR (a real 512-tap convolution of a modelled
cabinet response), a 20 Hz highpass, slow stereo tremolo and two modulated
feedback delays for room air.
