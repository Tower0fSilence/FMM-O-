# Chord sample sources

The chord section's four voices are no longer oscillators: they play a
real recording (plus the always-on sine sub-bass oscillator following the
fundamental at f/2 or f/4).

## Embedded: EBow guitar drone (CC0 1.0)

- Recording: "EBow guitar drone - G2" by spurioustransients,
  Freesound sound 545877 — Gibson SG with P90 pickups played with an
  EBow, sustained G2, 2:20 stereo.
- Licence: **CC0 1.0** (public domain dedication) —
  <https://creativecommons.org/publicdomain/zero/1.0/>. Embedding a
  processed derivative is clean; credit is given here and in
  `app/engine/chord_sample_data.h`.
- Page: <https://freesound.org/people/spurioustransients/sounds/545877/>
  (downloaded via the Freesound HQ preview MP3, decoded to WAV).

Processing (`tools/convert_samples.py`, deterministic, stdlib only):
mono mix, decimation 44.1 kHz → 11025 Hz (3× cascaded moving average),
stable segment search (found 27.5 s–33.8 s into the performance),
seamless loop point by waveform-similarity search (loop seam ≈2.3× the
median sample-to-sample step — no click), peak normalisation, int16.
Loop: 69,908 samples ≈ 6.34 s at 11025 Hz, rooted at G2 (MIDI 43).
Playback is linear-interpolated and pitch-tracked per voice from the
gliding semitone targets, so every voicing is the same real EBow
performance transposed; chord timbres (guitar/bass/pad families)
shape it via their existing filter/drive/attack/noise parameters,
with E.BASS playing the loop an octave down.

## Evaluated, not embedded (download access/licence)

- FreePats *Distorted Electric Guitar* (CC0, multisampled Fender
  through an amp rack) — very large SFZ/SF2 packs; a direct WAV
  download was impractical here.
- Freesound Ax_Grinder "Electric Guitar Power Chords" (CC-BY 3.0) —
  login required for WAV download.
- Freesound EBow drones D2/B♭2/G3 (same CC0 pack as the embedded G2) —
  available if a second sample root is ever wanted.
- Signature Sounds *Loops of Ambience* (CC0, 227 MB) and 99Sounds
  *Drones* (royalty-free) — ambient loop packs; candidates for a
  dedicated pad sample (the pad profiles currently use the EBow loop
  through heavy lowpass/swell instead).
