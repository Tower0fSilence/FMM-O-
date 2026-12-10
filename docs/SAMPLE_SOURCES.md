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

## Embedded: attack transients (CC0 1.0 / public domain)

Real recorded attack slices layered over the sustaining voices at each
note retarget, pitch-tracked from a slice root (`app/engine/
attack_sample_data.h`, `tools/convert_attacks.py`). All sources are
CC0 1.0 or public domain; embedding processed derivatives is clean.

| family | recording | root | used by |
| --- | --- | --- | --- |
| pick | cluesurf/wavebase (public domain) electric guitar, Stratocaster, single picked E3 — `base/guitar/stratocaster/string-4-E-as-E3.wav` (branch `make`, Git-LFS) | E3 (52) | solo E.GUITAR, TREM PICK, FUZZ DOOM, MDB CLEAN; chord E.GUITAR/FUZZ GTR/BLACK ONE/LIFE METAL |
| bass | cluesurf/wavebase electric bass, single plucked E2 — `base/bass/string-2-E-as-E2.wav` | E2 (40) | solo E.BASS; chord E.BASS |
| bow | VSCO 2 CE (CC0) cello section spiccato C3 — `Strings/Cello Section/spic/spic_C3_v1_RR1.wav` | C3 (48) | solo CELLO, SUNN BOW; chord SUNN GTR |
| reed_mid | VSCO 2 CE clarinet staccato D3 — `Woodwinds/Clarinet/stac/DCClar_stac_D3_v1_rr1_sum.wav` | D3 (50) | solo BAR.SAX (tongue-attack proxy; VSCO 2 CE has no saxophone) |
| reed_lo | VSCO 2 CE bassoon staccato C3 — `Woodwinds/Bassoon/stac/PSBassoon_C3_v2_rr1.wav` | C3 (48) | solo BASSOON |
| harp | VSCO 2 CE harp E3 — `Strings/Harp/KSHarp_E3_mf.wav` | E3 (52) | solo SITAR (pluck proxy) |

- wavebase: <https://github.com/cluesurf/wavebase> — "100% public
  domain" single-note electric guitar/bass recordings; files are
  Git-LFS objects (fetch via `media.githubusercontent.com/media/...`
  on branch `make`, or clone + `git lfs fetch`).
- VSCO 2 CE: <https://github.com/sgossner/VSCO-2-CE>, licence file is
  CC0 1.0 Universal. VSCO 2 CE (Versilian Studios Community Edition)
  is a sampled orchestral library; the takes above are section/ solo
  staccato and spiccato articulations.

Processing (`tools/convert_attacks.py`, deterministic, stdlib only):
mono mixdown (16/24/32-bit sources handled), decimation to 11025 Hz
(3× cascaded moving average, as `convert_samples.py`), onset slice
(first 5 ms window over 15% of peak RMS, backed up 10 ms; 0.20–0.30 s),
raised-cosine fade over the last 12%, peak normalisation, int16.
Stage the six downloads under the filenames in the script
(`pick_e3.wav`, `bass_e2.wav`, `cello_spic_c3.wav`,
`clarinet_stac_d3.wav`, `bassoon_stac_c3.wav`, `harp_e3.wav`) and run
`python tools/convert_attacks.py [SRC_DIR]`.

Not sampled (no suitable CC0 recording found): GROWL (roar), ORGAN
(pipe chiff) and SCREAM (vocal) keep their synthesized bursts; SCREAM
remains modelled from the user-supplied `sloth scream.wav` reference
analysis, which is not embedded.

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
