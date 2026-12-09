# Sound profiles: research notes

FMM-O))) recreates the Sunn O))) sound world across three traditions:
**drone/doom metal**, **doom (dark) jazz**, and **gagaku**. Every preset is a
parameterised profile (waveform, lowpass, amp drive, detune spread, attack,
vibrato, noise, AM, two formant peaks) in `app/engine/drone.c` — these are
*parameterisations inspired by* the techniques below, not emulations of
specific commercial gear, and no affiliation with any artist or manufacturer
is claimed. Indices 0–6 (solo) and 0–2 (chord) are the original timbres;
presets from 7/3 on are appended and append-only.

## 1. Drone metal — Sunn O)))

- **Tuning & guitars.** Drop A with very heavy strings (.140 on the bass they
  rented: "drop-A tuning with a .140 string"). O'Malley plays Travis Bean /
  Electrical Guitar Co. aluminium-neck guitars ("a universe apart" resonance,
  highs extended); Anderson plays Les Pauls (P-90s / Lollar humbuckers).
- **Front end.** The core sound is gain staging: Keeley-modded ProCo RAT
  (LM308) and other dirt (Big Muff Civil War, Tone Bender-style Black Ash,
  Shin-Ei FY-2/FY-6 fuzz for "raspy, octave" grind), codified in the
  EarthQuaker Life Pedal (RAT-based distortion + octave-up + boost). Anderson
  runs distortion and octave at 1 o'clock and *rolls his guitar tone all the
  way off* — so the top is dark by design (→ `PEDAL STK` LP 1850, drive 1.45).
- **Amps & cabs.** Eight Sunn Model T heads (70s Super T) into 4×12s (Sound
  City, Fryette, Fender — one Fender 4×12 called "the Black Hole" for its
  absurd bass response); bass through Ampeg SVT into 8×10. O'Malley: "when
  you're an electric guitar player, you're playing amps… To create physical
  sound phenomena requires a lot of energy, especially the low frequencies."
  The guitar–amp–air feedback loop *is* the instrument (→ our sagging amp,
  room-air feedback delays, `SUNN GTR` swell attack).
- **Bowed/Ebow playing.** Sustained bowed/Ebow guitar is a documented Sunn O)))
  and collaborator technique (e.g. Michio Kurihara's purely-Ebow track;
  the O))) Bow albums with Boris). Slow swell attack + wide vibrato +
  bow-hair noise (→ `SUNN BOW`: attack 0.8 s from 0.08, vib 30¢ @ 4.5 Hz).

## 2. Doom metal — Sleep, Electric Wizard

- **Sleep (Matt Pike).** C-standard tuning, Les Pauls; Orange Thunderverb /
  Dual Dark and a dimed 1968 Laney Supergroup; "chug, punch, and sustain… the
  amp just working so hard and punishing the speakers". A hot compressor in
  front gives "never-ending sustain" for solos, and a piercing treble boost
  (Atomic Cock) carries leads through the wall — "I can hold that thing for
  10 minutes" (→ `SLEEP LD`: drive 1.4, mid-forward formant +6 dB @ 650 Hz,
  gentle vibrato). Pike's philosophy: space — one note held says more than
  150 played (our sustain-until-changed model).
- **Electric Wizard.** Tunings around B/A with heavy strings; thick vintage
  fuzz *stacked* (Boss FZ-2 famous at all-max / boost mode) into a cranked
  British stack, little headroom. Two rules encoded here: (1) keep the mids
  ~400 Hz–1 kHz — never scoop, the grind lives there (→ `FUZZ DOOM` formant
  +4 dB @ 700 Hz, dark LP 1500, square grit); (2) protect the fundamental
  with a clean layer under the fuzz or gain thins the low end — our solo
  voice already carries a sub-octave sine, and `SLUDGE BS` doubles it
  (bass split into clean low + dirty high is standard doom practice).
  Hiss/grime is a feature, not a bug (→ noise terms are never fully gated).

## 3. Doom / dark jazz — Bohren & der Club of Gore

- The reference band: former grindcore/hardcore players who became
  "doom-ridden jazz music" — *painfully* slow, modal, harmonically minimal,
  built on "endless organ or mellotron chords" in which piano/bass chords
  and sax lines sink. Critics single out Christoph Clöser's saxophone
  *breathy vibrato trailing*, hollow and increasingly synthetic.
- Morten Gass: organ, Mellotron, Fender Rhodes, Moog, baritone guitar
  (tremolo chords on "Komm Zurück Zu Mir").
- Encoded: `DARKJAZZ` sax — slow 0.5 s breath swell from 0.12, LP 950,
  high breath noise, tiny 8¢ vibrato, low drive (clean, distant); `ORGAN`
  lead — triangle, 0.3 s swell, minimal vibrato; chord `ORG PAD` —
  1.0 s attack triangle pads for the endless organ/mellotron chord beds.

## 4. Gagaku

- **Hichiriki** (main melody): an 18 cm double-reed pipe, ~1 octave range,
  *loud and penetrating* despite its size; players bend pitch with *enbai*
  (embouchure/breath) — constant microtonal transformations are intrinsic.
  → `HICHIRIKI`: square, LP 3200, very low detune (0.15), wide slow pitch
  wobble (35¢ @ 4.2 Hz as enbai), reed noise, formants +6/+5 dB @ 1500/2600 Hz.
- **Ryūteki** (parallel melody, an octave up): bamboo transverse flute,
  strong, with delicate ornamental tones. → `RYUTEKI`: triangle, breath
  chiff noise 0.12, 24¢ vibrato, LP 2800.
- **Shō** (harmony): 17-pipe free-reed mouth organ playing *aitake* —
  5–6 note clusters (major/minor 2nds prominent) whose lowest note is the
  fundamental ("freeze the melody"), shifted gradually by *te-utsuri*
  finger motion. → chord `SHO PAD`: triangle pad, 2.2 s attack from 0.05
  (te-utsuri-like gradual bloom), widest detune (2.0, many pipes beating).
  Our gagaku chord voicings (D-Yo, E-Clus1, A-Clus2, D-In) pair with it.
- Stanford's gagaku research stresses the three winds *do not fuse* —
  heterophony and distinct timbres keep strata separate: exactly our
  section/floor design (chord pad + solo reed/flute stay stratified).

## 5. Cello, bassoon, voices, keyboards

- **Cello**: Alison Chesley (Helen Money) "emulate[s] the extreme distortion
  and feedback of an electric guitar played through a giant stack", opening
  for Earth/Neurosis/Shellac with aggressively amplified, looped, distorted
  cello. → `AMP CELLO`: fast slash attack (0.12 s), drive 1.35, noise 0.08,
  24¢ vibrato. The original `CELLO` preset stays the classical bowed voice.
- **Bassoon**: kept as the reedy double-reed tenor voice (square + nasal
  550 Hz formant); no canonical doom reference — a parameterisation by analogy.
- **Growl**: noise + vowel shaper (see README) — gated noise exciter through
  a 3-formant bank; morphing vowels.
- **Keyboards**: Bohren's organ/Rhodes/Mellotron world (→ `ORGAN`, `ORG PAD`)
  and the synth presence in Sunn O)))'s line-up (Moog player among the
  "seven oscillator" live band) → `KB LEAD`.

## Preset tables

### Solo (SEL button cycles, 0–17)

| # | Preset | Basis | Character |
|---|--------|-------|-----------|
| 0 | E.GUITAR | generic lead guitar | bright saw, fast |
| 1 | E.BASS | generic electric bass | sine/saw, dark, strong sub |
| 2 | CELLO | classical bowed cello | slow swell, 28¢ vibrato, bow noise |
| 3 | BAR.SAX | baritone sax | square, breathy growl AM |
| 4 | GROWL | noise + vowel shaper | gated noise + buzz, vowels AH–OO |
| 5 | BASSOON | bassoon | nasal square, 550 Hz formant |
| 6 | KB LEAD | synth lead | wide-detune saw/square |
| 7 | SUNN BOW | bowed/Ebow guitar | 0.8 s swell, 30¢ vib, bow noise |
| 8 | PEDAL STK | RAT/Life-Pedal → Model T | drive 1.45, dark LP 1850 |
| 9 | TREM PICK | tremolo picking | 11 Hz AM chop |
| 10 | SLEEP LD | Pike: compressed sustain lead | drive 1.4, +6 dB @ 650 Hz |
| 11 | FUZZ DOOM | Electric Wizard stacked fuzz | square, LP 1500, grit, mid formant |
| 12 | SLUDGE BS | split clean/dirty bass | sine/saw, drive 1.3, sub ×1.25 |
| 13 | AMP CELLO | Helen Money distorted cello | drive 1.35, noise, slash attack |
| 14 | DARKJAZZ | Bohren sax | breath swell, LP 950, clean |
| 15 | HICHIRIKI | gagaku main melody | enbai wobble 35¢, penetrating formants |
| 16 | RYUTEKI | gagaku bamboo flute | triangle, breath chiff |
| 17 | ORGAN | Bohren church organ | triangle swell lead |

### Chord (FX button cycles, 0–6) — guitar/bass/pad families only

| # | Preset | Basis | Character |
|---|--------|-------|-----------|
| 0 | E.GUITAR | chord guitar | saw stack, pick transient |
| 1 | E.BASS | chord bass | dark, sub ×1.2 |
| 2 | PAD | synth pad | triangle, 1.4 s swell |
| 3 | SUNN GTR | feedback-swelling stack | 0.4 s attack, drive 1.3 |
| 4 | FUZZ GTR | doom fuzz chords | square, drive 1.5 |
| 5 | SHO PAD | shō aitake | 2.2 s bloom, widest detune |
| 6 | ORG PAD | endless organ chords | 1.0 s triangle pad |

## Sources

- Guitar World, Sunn O))) gear interview (drop A, Travis Bean, RAT/Life Pedal, Model T wall) — guitarworld.com/artists/guitarists/sunn-o-stephen-omalley-greg-anderson
- EarthQuaker Devices, Sunn O))) Life Pedal V3 — earthquakerdevices.com/blog-posts/sunn-o-life-pedal
- Premier Guitar, Rig Rundown: Sunn O))) and Rig Rundown: Sleep; Matt Pike "Chug, Punch, and Sustain" — premierguitar.com
- Siesta Audio, "Electric Wizard guitar tone" (FZ-2 stacking, 400 Hz–1 kHz mids, clean low layer) — siestaaudio.com/journal/electric-wizard
- AllMusic Bohren & der Club of Gore biography; The Quietus Bohren interview; Free Jazz Collective Bohren reviews — allmusic.com, thequietus.com, freejazzblog.org
- Stanford University, Gagaku orchestration & woodwinds (hichiriki/shō/ryūteki, aitake, te-utsuri) — gagaku.stanford.edu
- National Theatre of Japan, gagaku instrument pages — ntj.jac.go.jp
- Helen Money (Alison Chesley): AllMusic biography; Reverb interview — allmusic.com, reverb.com
- The Quietus, Stephen O'Malley interview (Ebow guitar, playing amps) — thequietus.com
