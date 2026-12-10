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

## 2a. OM — the Sleep drone branch

- **OM (Al Cisneros + Chris Hakius).** Ex-Sleep bassist/drummer duo, no
  guitar: fuzzed distorted bass carries the riff while the chant works as a
  second riff/rhythm part ("the vocals actually play riffs" — Cisneros,
  Arthur Magazine interview). *Variations on a Theme* (2005), *Conference
  of the Birds* (2006), *Pilgrimage* (2007, Steve Albini): mantra-like
  repetition over a constant root floor — Cisneros' model is a
  "repetition-core" under switching top layers ("if that floor isn't there
  the building falls"). That is this instrument's own model: fundamental +
  structure sustain while the generative evolution wanders detune,
  brightness and drive above them. Encoded references: `E.BASS` chord
  timbre (fuzzed bass as the whole stack) with the stoner/modal structures
  (`mpent`, `dor`, `sus2`, `maj9#11`).

## 2b. Sludge — Melvins, Crowbar

- **Melvins.** Invented sludge by slowing hardcore down until it turned
  antagonistic (Revolver oral history: Osborne decided hardcore "wasn't
  going to work" and slowed Black Flag/Flipper-weight hardcore into
  *Gluey Porch Treatments* (1987), "the first sludge record"; Anselmi:
  "the ugly spawn of punk and metal"). Angular atonal chugging, feedback
  as an instrument, Dale Crover's drums deliberately clumsy behind the
  beat. Encoded references: sludge structures (`phr`, `blues`) plus
  `clus`/`wtone` for the atonal side; `FUZZ GTR` / `FUZZ DOOM` grit.
- **Crowbar (Kirk Windstein).** NOLA sludge the pile-driver way: B tuning
  (a Crowbar trademark), one weighted downstroke then silence, riffs
  dragging behind the beat (the Meters/Dr John lag Windstein cites;
  formative tapes in the rehearsal car: Melvins' first two records,
  Carnivore's *Retaliation*, Sabbath). Where Eyehategod leaves feedback
  howling between riffs, Crowbar cuts the engine between blows and sings
  (hoarse, melodic) over the crawl. Encoded references: `phr`/`blues`
  structures, `SLUDGE BS` split clean/dirty bass (Windstein/Bower's
  low-end discipline), slow sag and long feedback fades (SEQ).

## 2c. Death-doom / gothic doom — My Dying Bride (clean guitar)

- **Reference (user-added).** Bradford death-doom founders (1990–): the
  heavy side is English doom at glacial pace, but the signature contrast
  is the *clean* guitar passages Craighan describes as the arpeggio
  foundation under the heavy line ("The Cry of Mankind" opening is
  exactly that: a clean arpeggio carrying the song before the distorted
  line enters). Clean passages on *Turn Loose the Swans* (1993: "The
  Songless Bird", "The Snow in My Hand"), *The Angel and the Dark River*
  (1995: "Two Winters Only"), *Like Gods of the Sun* (1996: "For You")
  and *The Light at the End of the World* (1999: "Sear Me III") are
  slow minor-key arpeggios, notes ringing into each other.
- **Chain.** Studio records were tracked direct/DI through Line 6 POD
  Pro for later albums (Craighan, Equipboard) and Marshall JCM900 4100
  Dual Reverb heads live; guitars are Gibson SG / Les Paul-style and
  later EMG-equipped superstrats (81TW/85). The clean sound that
  matters here is not the high-gain side: neck pickup, volume/tone
  rolled back, clean amp channel, chorus shimmer and long reverb —
  a warm, round, unhurried voice sitting under Aaron Stainthorpe's
  baritone.
- **Encoded: solo `MDB CLEAN` (index 14).** Karplus–Strong clean
  pluck, fingerpicked per the "Cry of Mankind" reference (user
  follow-up: first voicing too bright-attacked, too little
  reverb/chorus): PICK-sample excitation lowpassed in the loop
  itself (3 one-pole passes ~900 Hz over the filled KS lines),
  transient sample layer gain 0.08 (it bypasses the solo LP),
  burst 0.16 / bright 0.15 (the LP-confirming brightness term is
  nearly off), −10¢ settle, slow bloom onset (atk_start 0.35,
  tau 0.18 s). Loop damping 0.9970 (longer natural ring than
  E.GUITAR's 0.996, far from FUZZ DOOM's sustaining wall), the
  longest release-tail tau of the solo palette (3.2 s — arpeggio
  notes overlap instead of cutting), sympathetic body resonance
  0.16. Factory FX panels: LP ~1050 Hz (tone rolled right off,
  neck pickup), drive 16/127 (clean headroom), detune 118/127
  with a real modulated chorus (pair separation swept ±8¢ at
  0.85 Hz, scaled by the DETUNE panel), vibrato 20/127 (slight
  finger vibrato), AM 0, noise 3/127, formant 30/127 over
  750/2400 Hz body resonances. Reverb is patch-level: the solo
  granular tap/render wet for this instrument is boosted ×4.2,
  clamped at the engine maximum 0.40 (global solo-reverb knob
  still scales it; knob at 0 = dry).
- **“Your River” intro match (user video reference, 0:00–1:18).**
  The linked track is “Your River” (*Turn Loose the Swans*, 1993):
  clean intro (“clean with a slight delay” per tab), down 1½ steps
  (C♯ F♯ B E G♯ C♯), tempo ≈61 BPM rippling to 79; the heavy
  section enters at ~1:18 (measured +9 dB RMS step at 78 s in the
  reference audio). Encoded: register offset −12 (down-tuned
  guitar register — the song’s G♯3/C♯4-area pitches are playable),
  and a patch-level delay: the solo delay engine now runs at
  quarter rate (11025 Hz post-cabinet, box-averaged decimation,
  same buffer = 440 ms reach, knob remapped 30–440 ms), with this
  patch enforcing a 328 ms floor (triplet-eighth at 61 BPM, the
  measured onset-autocorrelation peak of the intro), wet ×2.2
  (clamped 0.85) and feedback 0.50. Turning DLY TIME above the
  floor overrides the song setting; DLY LVL still scales.

## 3. Doom / dark jazz — Bohren & der Club of Gore

- The reference band: former grindcore/hardcore players who became
  "doom-ridden jazz music" — *painfully* slow, modal, harmonically minimal,
  built on "endless organ or mellotron chords" in which piano/bass chords
  and sax lines sink. Critics single out Christoph Clöser's saxophone
  *breathy vibrato trailing*, hollow and increasingly synthetic.
- Morten Gass: organ, Mellotron, Fender Rhodes, Moog, baritone guitar
  (tremolo chords on "Komm Zurück Zu Mir").
  Encoded: the `BAR.SAX` base shaped breathy on the FX page (slow swell,
  LP ~950, high NOISE, tiny VIBRATO, low DRIVE — the old DARKJAZZ preset
  was dropped in favour of BAR.SAX + FX); `ORGAN` lead — sine-blend,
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
  cello. The `CELLO` preset is the bowed base (its attack spec carries
  the slash character); the distorted Helen Money route is CELLO + FX
  DRIVE/FORMANT (the separate AMP CELLO preset was dropped in the trim).
- **Bassoon**: kept as the reedy double-reed tenor voice (square + nasal
  550 Hz formant); no canonical doom reference — a parameterisation by analogy.
- **Growl**: noise + vowel shaper (see README) — gated noise exciter through
  a 3-formant bank; morphing vowels.
- **Sitar**: bright plucked attack with sympathetic-string shimmer and
  javari-bridge buzz (parameterisation by analogy with the plucked/reed
  profiles) → `SITAR`: fast 0.06 s bloom from 0.75, wide detuned pair
  (1.6, sympathetic beating), buzz noise 0.14, metallic formants
  +6/+4 dB @ 2800/4200 Hz. Fits the spiritual-jazz/raga side (Alice
  Coltrane's tamboura-and-harp world) and the gagaku strata.
- **Keyboards**: Bohren's organ/Rhodes/Mellotron world (→ `ORGAN`, `ORG PAD`)
  and the synth presence in Sunn O)))'s line-up (Moog player among the
  "seven oscillator" live band) → `KB LEAD`.

## 6. Album releases on YouTube — the BLACK ONE and LIFE METAL profiles

Only **official album uploads** are used here (label and band channels);
fan uploads and random live videos were excluded at the user's request.
The profile pair encodes two contrasting, well-documented album sounds
across the catalogue:

| Album release (official YouTube upload) | Documented sound |
| --- | --- |
| *Black One* (Southern Lord, 2005) — band-official track uploads (e.g. *Candle Goat*, youtube.com/watch?v=a9FwrBD9TSU) | Two guitar layers: a low droning riff and a higher **tremolo-picked** part ("It Took the Night to Believe" — tremolo-picked progression with a second guitar in counterpoint, Ethnomusicology Review); "Sin Nanna creaking and screeching like a tortured machine" (Vinyl Factory); white-noise waves, subsonic drones and screeching feedback across the record; layered guttural growls and shrieks |
| *Life Metal* (Southern Lord, 2019) — full album on the Southern Lord channel (youtube.com/watch?v=jVOWnojv_jQ, 1:08:57; tracks *Between Sleipnir's Breaths*, *Troubled Air*, *Aurora*, *Novæ*) and official track uploads | Recorded and mixed by Steve Albini at Electrical Audio, **all-analogue to tape**: "breadth and luminosity of colour… the spectrum cracked the firmament in clarity" (Southern Lord). Back-to-basics riffage with "a lot more light" than earlier work — brighter and clearer than the murk it replaced |
| *Pyroclasts* (Southern Lord, 2019), sister album from the same tape reels | Four ~11-minute improvised **modal drones** (Frost (C), Kingdoms (G), Ampliphædies (E), Ascension (A)), played daily at session start/end on two-inch tape with electric cello/Halldorophone, baritone guitar and Moog Rogue — "brightness and vividity… prismatic lustrousness of the saturation" (Southern Lord) |
| *Monoliths & Dimensions* (Southern Lord, 2009) — official track uploads (e.g. *Alice*, *Aghartha*) | Spectral orchestration: strings, horns and brass arranged from the guitar feedback's harmonics (the "Alice" flow of reeds → horns → strings off guitar feedback) |
| *Kannon* (Southern Lord, 2015) — official album video | Return to riff-based material with modal chanting voices |
| *sunn O)))* (Sub Pop, 2026) — official audio (Band Official/Sub Pop: *Glory Black*, *Raise the Chalice*, *Butch's Guns*) | The current album; official-audio uploads only are cited here |
| *Metta, Benevolence* (Southern Lord, 2021) — BBC 6 Music session album | The studio catalogue re-performed live in session, same stacks, session clarity |

**BLACK ONE profile** (solo 18, chord 7) encodes the 2005 album's
defining anatomy: the solo preset is the *tremolo-picked upper layer*
(12 Hz AM pick chop, bright LP 2900, drive 1.55, mid formant +5 dB @
900 Hz, hiss), while the chord preset is the *low droning riff under it*
/square-dark stack with screechy pick transients — the two layers of
"It Took the Night to Believe" as separate sections of this instrument.

**LIFE METAL profile** (solo 19, chord 8) encodes the Albini tape
sessions: **brightness and clarity** instead of murk (LP 3200/2600,
the highest of any guitar profile), prismatic tape saturation at
moderate drive (1.25/1.15), low tape hiss (0.02), and modal single-note
patience — a lead that swells slowly over the generative held chord,
as in the *Pyroclasts* daily modal drones. Pair LIFE METAL chord with
BLACK ONE solo (or vice versa) for the album's own layering.

## 7. Chord structures by genre (the OCT± palette)

Structures are four-note interval sets sounded above whichever fundamental
the left keys select (root position, sub oscillator on the fundamental).
The full palette is selectable again (36 structures: this section's genre
rows plus the gagaku voicings), ordered by doom-metal usage — power/minor
doom staples first, free-jazz clusters last.
The doom metal / doom jazz / gagaku rows follow sections 1–4 above; the
tritone rows (5b5, mb5, 7b5) are the genre's signature ♭5 harmony. The
rows below were added from genre research as characteristic interval
abstractions — representatives of each style's harmony, not transcriptions
of specific songs.

- **Doom metal** — `m7b5` {0,3,6,10} half-diminished and `m#5` {0,3,8,12}
  minor-augmented: harmonic-minor colours (♭6/♯5 area) that doom theory
  centres on (doesitdoom.com, "The Four Intervals Of Doom").
- **Death metal** — `dim` {0,3,6,9} diminished-seventh stack and `aug`
  {0,4,8,12} augmented stack. Diminished arpeggios and augmented-fifth
  chords are documented death-metal devices (deathmetal.org analysis of
  Suffocation's "Pierced From Within"; Alex Webster on Cannibal Corpse's
  diminished scale, Metal Maniacs; Hate Eternal's stacked tritones,
  Premier Guitar).
- **Fusion** — `quart` {0,5,10,15} pure stacked fourths (the quartal
  harmony of McLaughlin-era fusion; jazzguitar.be quartal lesson) and
  `m11` {0,3,10,17}.
- **Psychedelic** — `7#9` {0,4,10,15} is the Hendrix chord: root, major
  third, ♭7 and ♯9 over the root, as in "Purple Haze" (Fender, "What is
  the 'Hendrix Chord'?"; Van der Bliek, Popular Music 2007). `7b9`
  {0,4,7,13} dominant ♭9 is the exotic dominant of sixties psychedelia
  (the Beatles' "I Want To Tell You" ♭9) and raga-drone harmony.
- **Progressive** — `maj#11` {0,4,7,18} is the dreamy lydian ♯11 colour,
  and `7#5` {0,4,8,10} is the dominant-augmented chord of Yes/ELP-era
  prog harmony.
- **Spiritual jazz** — `maj9#11` {0,4,11,18} and `sus2` {0,2,7,12}: the
  modal, drone-pedal frameworks of Alice Coltrane's harp/piano harmony
  ("Journey In Satchidananda", tamboura drone) and Pharoah Sanders,
  after John Coltrane's modal period.
- **Free jazz** — `wtone` {0,2,4,6} whole-tone symmetric stack and `clus`
  {0,1,2,7} secundal tone cluster over a tonal-centre fifth: Cecil
  Taylor's clusters and Ornette Coleman's pedal-centre harmolodics
  (thejazzpianosite.com free-jazz lessons).
- **Stoner** — `mpent` {0,3,5,7} minor-pentatonic stack and `dor`
  {0,3,7,14} dorian add9: stoner riffs are minor-pentatonic/blues power
  chords, with the dorian major 6th brightening the minor key (Kyuss,
  Fu Manchu, Sleep; music-scale.com stoner/desert-rock progressions).
  OM's guitarless bass-riff drones are the same root-floor idea (§2a).
- **Sludge** — `phr` {0,1,3,7} phrygian minor (♭2) and `blues` {0,3,6,7}
  minor-blues stack (♭3, ♯4, 5): Eyehategod's "Blank" mixes natural
  minor, phrygian ♭2 and the blues ♭5 (Does It Doom podcast lesson), and
  NOLA sludge generally adds tritones and minor 2nds to blues/minor-
  pentatonic cells (melodigging.com sludge and NOLA sludge pages).
  Reference bands: Melvins and Crowbar (§2b).

## Preset tables

### Solo (SEL button cycles, 0–14)

| # | Preset | Basis | Character |
|---|--------|-------|-----------|
| 0 | E.GUITAR | electric guitar | clean saw lead (craft on FX page) |
| 1 | E.BASS | electric bass guitar | clean sine-saw bass, −12 range |
| 2 | CELLO | cello | bowed base (distorted route via FX DRIVE/FORMANT) |
| 3 | BAR.SAX | baritone saxophone | reed base (breathy Bohren colour via FX NOISE/AM) |
| 4 | GROWL | growl vocal | false-fold vowel voice |
| 5 | BASSOON | bassoon | nasal double reed |
| 6 | SUNN BOW | eBow guitar | slow swell lead |
| 7 | TREM PICK | electric guitar | tremolo-picked chop (AM via FX) |
| 8 | FUZZ DOOM | electric guitar | stacked fuzz lead |
| 9 | ORGAN | organ/keyboard | drawbar sine-blend |
| 10 | SITAR | sitar | jawari pluck, sympathetic shimmer |
| 11 | SCREAM | scream vocal (`sloth scream.wav` ref) | 2.6 kHz scream formant, 53 Hz roughness, +12 range |
| 12 | ANGEL CHOIR | voices | formant vowel swell, +12 range |
| 13 | ETHEREAL | pad/keys | slow pad bloom |
| 14 | MDB CLEAN | electric guitar (§2c) | My Dying Bride clean: neck pickup, chorus detune, long ring |

Factory bases are clean (waveform, register and attack only — no formant
boost, AM, vibrato, noise or drive colouring); shape each instrument on
the FX page, edits are stored per instrument (see §11). Voiced factory
panel exceptions: SCREAM, GROWL, BAR.SAX, BASSOON, FUZZ DOOM, MDB CLEAN.

**Ranges:** each solo preset plays in its own register via a per-instrument
semitone offset on the fixed B3 key base (`SOLO_SEMI_OFF` in `drone.c`):
bass-family presets (E.BASS, CELLO, BAR.SAX, GROWL, BASSOON, SLUDGE BS,
AMP CELLO, DARKJAZZ) at −12, HICHIRIKI/RYUTEKI at +12, the rest at 0. The
displayed solo note always reflects the sounding pitch. Chord timbres
share the fundamental but differ independently in filter cutoff, drive,
attack and sub weight (`CHORD_PROF`).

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
| 7 | BLACK ONE | *Black One* (2005) (§6) | low droning riff, screech transients |
| 8 | LIFE METAL | *Life Metal* (2019) (§6) | luminous analogue stack chord |

## 9. Attacks — research and rebuild

Changing note or chord used to only retarget the steady-state envelopes:
every instrument faded in the same way. The rebuild gives each instrument
its own attack, from research into physical and software practice:

- **Bowed strings** (CELLO, SUNN BOW). Sample libraries put the
  attack in a short accent overlay (marcato/staccato burst) over a
  soft-started sustain, with ~50 ms of bow pre-roll noise before the tone
  lands (CineStrings SOLO / Impact Soundworks TACT "Smart Attack"
  documentation). Modelled: bow-noise burst (80–90 ms) + brief brightness,
  pitch catch-up scoop settling over ~120 ms, no amplitude decay. The
  eBow (SUNN BOW) is the opposite: near-zero burst, slow pitch settle.
- **Single reeds** (BAR.SAX, BASSOON). UNSW
  measurements (Li et al., ISMRA 2016): tongued attacks rise exponentially
  at 560 dB/s (normal) to 1240 dB/s (sforzando); saxophone tongue contact
  lasts ~25 ms (Frontiers in Psychology, 2014). Modelled: 40–50 ms tongue
  transient (noise burst + brightness) and a −10…−20¢ pitch scoop settling
  over ~100 ms; hichiriki gets the deepest scoop (enbai settle).
- **Growl.** Supraglottic false-fold/aryepiglottic vibration at 2:1–4:1
  against the vocal folds, noise-dominated spectrum, high jitter/shimmer
  (DAGA 2009 laryngoscopy study; J Voice aerodynamics, 2018). Modelled:
  grunt-noise onset burst (80 ms) and a downward pitch lock-in scoop.
- **Plucked** (E.GUITAR, E.BASS, PEDAL STK, TREM PICK, FUZZ DOOM,
  SLUDGE BS, BLACK ONE, SITAR). Parameterised by analogy with plucked-
  string practice: broadband strike noise, brightness highest at the
  strike and decaying as the spectrum mellows, amplitude decaying from
  strike to sustain; sitar adds jawari-buzz (longer burst) and
  sympathetic-string shimmer (wide detune).
- **Organ / synth lead** (ORGAN, KB LEAD): near-transientless swell
  (organ, tiny key click) or a punchy brightness blip (synth lead).
- **Scream** (preset 11): false-fold scream — harsh onset burst, pitch
dropping in from above, +12 register.
- **Chord stack.** The EBow sample loop has no note attack of its own;
  attacks come from the pick transient, now per timbre: E.GUITAR a hard
  35 ms bright pick, E.BASS a rounder 60 ms thump, PAD/SHO PAD/ORG PAD
  near-silent slow blooms (0.5–0.8 s), with a brightness sweep riding the
  burst.

Implementation (`SOLO_ATK` / `CHORD_ATK` in `drone.c`): every note or
chord retarget re-fires three envelopes — `atk_burst` (transient noise +
filter brightening, exponential decay), `atk_scoop` (pitch offset in cents
settling to zero) and `atk_decay` (pluck strike-to-sustain decay) — shaped
per instrument from the table above.

## 10. Timbre rebuild — the sounds themselves

Attacks alone do not separate instruments; every profile was rebuilt
around its instrument's physical and software-modelled sound (body
resonances as formant peaks, excitation-correct waveforms/cutoffs,
per-instrument vibrato/AM/noise character):

- **E.GUITAR / PEDAL STK / SLEEP LD / FUZZ DOOM / BLACK ONE / LIFE
  METAL** (electric guitars through stacks): saw/square cores with
  body+presence formants; cutoffs spread 1200 (stacked fuzz, dark) to
  3800 Hz (open guitar), drives spread by pedal/stack saturation
  amount. Pike/Electric Wizard mid-forward formants kept.
- **E.BASS / SLUDGE BS**: sine-saw at 550–800 Hz lows with a low
  cabinet-thump formant, minimal vibrato; SLUDGE BS split-band bass
  character via its sub-weighted profile at −12 range.
- **CELLO / AMP CELLO**: body formant ~450 Hz + bridge-hill formant
  2400–2600 Hz; bow-hair noise raised; AMP CELLO pushes both formants
  harder through the stack.
- **BAR.SAX / DARKJAZZ**: vocal-tract formants (1000/2100 Hz on the
  baritone; darker, breathier Bohren sax at 850 Hz cutoff).
- **BASSOON**: nasal 600 Hz formant + 1400 Hz edge (parameterisation
  by analogy — no canonical doom reference, as §5 notes).
- **HICHIRIKI**: unchanged — already the extreme penetrating-reed
  recipe (1500/2600 Hz formants, enbai wobble).
- **RYUTEKI**: fundamental-dominant triangle, breath chiff, softened
  formants.
- **ORGAN**: rebuilt as a drawbar sine-blend (WV_SINE_SAW, steady
  pitch) instead of plain triangle; tiny key-click transient stays.
- **KB LEAD**: bright saw-square pair with a presence formant.
- **SUNN BOW**: mellower eBow spectrum with a wider detuned pair for
  the eBow's shimmering feedback lock.
- **GROWL**: vowel-shaper voice kept; darker lowpass for the
  supraglottic body.
- **SITAR**: jawari bridge buzz band raised (2800 Hz +7 dB, 4200 Hz
  +4 dB, 4200 Hz cutoff) — the curved-bridge string interaction and
  sympathetic taraf shimmer (wide detuned pair) carry the identity
  (Wikipedia, "Sitar": timbre from string–bridge interaction;
  Burridge et al. 1982).
- **Chord timbres** share the EBow loop by design, so they are
  separated by filter/drive/attack/sub weight with wider spreads
  (E.BASS sub ×1.45, PAD/SHO/ORG darker and slower, SUNN GTR slower
  bloom).

## 11. Clean starts and per-instrument crafting

Solo factory presets are clean bases: waveform, register
(`SOLO_SEMI_OFF`), attack (`SOLO_ATK`) and formant *frequencies* only —
formant boost, AM depth, vibrato, noise and drive all start at zero.
The FX page is the crafting bench: its seven knobs edit the current
instrument's LP / DRIVE / DETUNE / VIBRATO / AM / NOISE / FORMANT
panels (`ipar`, stored per instrument in settings and recalled on
selection; `drone_set_solo_params` rebuilds the live profile). Global
amp/FX parameters (gain, distortion, detune spread, tremolo, sub
level, reverb wets) keep the fixed defaults they had when the FX page
was global.

## 11. Trim, scream, and per-section cabinets

Solo palette trimmed from 21 to 12 at the user's direction (dropped:
KB LEAD, PEDAL STK, SLEEP LD, SLUDGE BS, AMP CELLO, DARKJAZZ,
HICHIRIKI, RYUTEKI, BLACK ONE, LIFE METAL — the last two survive as
chord timbres). AMP CELLO's distorted-cello recipe and DARKJAZZ's
breathy Bohren sax are reachable from the CELLO and BAR.SAX bases on
the FX page. **SCREAM** (preset 11) added: false-fold scream voice,
+12 register, harsh onset. Cabinets are now per-section: chord stack
and solo voice each run through their own amp/cabinet chain with
their own IR (EDIT selects the chord IR, SEQ the solo IR), summed
after the cabinets.

## 12. Software-version techniques applied

Beyond the physical/excitation research in §9–10, the rebuild adopts
techniques from how software instruments are actually built:

- **Round-robin humanisation** (sample-library practice: no two attacks
  identical): every solo/chord retarget randomises burst strength
  (±18%), attack brightness and pair detune (±5¢), and cutoff (±10%).
- **Per-note physical parameters** (Pianoteq PRO's per-note editing):
  glide rate is per instrument — fast (7–9 Hz) for plucked/synth,
  slow (1.2–3 Hz) for eBow/cello swell — instead of one global glide.
- **Sympathetic resonance** (Pianoteq's modelled sympathetic
  resonances; sitar taraf strings): body partials at 2f/3f/4f that build
  up over ~0.2 s after the attack, strongest on SITAR, present on
  cello/guitar bodies, absent on voices.
- **Vocal irregularity** (growl/scream false-fold research, §9): slow
  random-walk pitch jitter (±22¢) and amplitude shimmer (±16%) on
  GROWL/SCREAM only, on top of their AM/noise character.
- **Smart-attack overlays** (CineStrings/Impact Soundworks TACT): the
  burst transient is a separate short layer over the soft-started
  sustain — already the §9 attack model, retained here.

Implemented in `drone.c` (`SOLO_GLIDE`, `SOLO_SYMP`, humanisation in
`solo_retarget_atk`, vocal jitter in the render loop). Physical
modelling references: Karplus–Strong/digital-waveguide excitation for
plucks, slip-stick bow excitation with bridge/soundboard resonance
stages for bowed strings (Wikipedia, "Physical modelling synthesis";
Pianoteq product literature on sympathetic resonance and per-note
parameters).

## 13. Physical-modeling voices and measured spectra

The plucked family (E.GUITAR, E.BASS, TREM PICK, FUZZ DOOM, SITAR) now
runs Karplus–Strong voices (`SOLO_KS` in `drone.c`): a shaped noise
excitation (pick-bright to finger-dark per instrument) recirculated
through a damping loop filter, so the spectrum evolves physically —
bright strike, harmonics decaying fastest, exactly the
excitation/decay behaviour of digital-waveguide practice. Bowed,
reed, vocal and organ presets remain oscillators (their §9 attack
models already cover excitation character; there is no reed-specific
brightness tracking in this build).

Measured harmonic profiles (host-simulator captures, solo only, peak-
picked H2/H1 at sustain, before → after KS):

| Preset | H2/H1 before | H2/H1 after KS |
|---|---|---|
| E.GUITAR | 0.21 | 0.77 |
| E.BASS | 0.23 | 5.50 (octave-forward fingered KS) |
| TREM PICK | 0.66 | 0.35 (decayed by measurement window) |
| FUZZ DOOM | 0.04 | 1.06 |
| SITAR | 0.22 | 0.55 |

Non-KS presets are unchanged by this patch (their capture-to-capture
variance is humanisation RNG, not code). Method: Goertzel peak-pick
within ±6% of each harmonic on the mono mix, normalised to H1; see
`peaks2.py` in the session notes. The shared amp/cabinet still
compresses everything into one saturated chain by design — KS
excitation shaping is the part that now survives it differently per
instrument.

## 14. Attack realism round 2

The §9 attacks still read as synthetic swells in listening terms:
instant-on white-noise bursts, pluck envelopes smeared by the slow
attack rise, and pitch scoops filtered twice (once by the scoop
envelope, once by the pitch-glide smoother). Round 2 fixes the shapes:

- **Two-stage burst**: the transient envelope is now rise × decay —
  a shaped excitation ramp (`rise_tau`: 4 ms pick click, ~25 ms tongue,
  30 ms bow catch, 150 ms eBow swell) into the exponential decay.
  Duration and brightness are per instrument in `SOLO_ATK`.
- **Direct pitch scoop**: scoop cents now modulate the oscillator
  phase increment itself (and the KS period), bypassing the glide
  lag, so pitch settles the way a reed/bow actually settles.
- **Instant-on plucks**: plucked presets strike at ~0.9 envelope with
  40–100 ms tau instead of rising through their swell tau; the
  KS/oscillator decay then does the mellowing.
- **Chord picks** are short clicks again (15–25 ms decay) with the
  brightness sweep riding them; pads keep slow blooms.

**Scream reference.** User-supplied `sloth scream.wav` (2.36 s, analysed
for this rebuild): dominant energy sweeps ~1.6→2.7 kHz then falls to
~2.2 kHz, slow swell attack (~0.5 s to full level), sustained plateau,
~53 Hz amplitude roughness, HF ratio 0.38 (bright/noisy). The SCREAM
preset is rebuilt from those numbers: 2600 Hz main formant, 53 Hz AM
rate, 0.30 s swell attack from 0.25, +40¢ downward pitch lock-in scoop,
and voiced factory panels (NOISE/AM/FORMANT up — for this voice the
noise and roughness *are* the identity, unlike the clean bases of the
instrumental presets; all dialable to zero on the FX page).

## 15. Reverb page, swell redefined, chug, and the roar

- **Granular reverb parameters** (reverb page, fourth stop of the FX
  cycle): CH.WET and SO.WET set the chord/solo wet levels separately;
  SIZE (grain length scale), DENSITY (spawn interval), PITCH (grain
  playback rate), SPREAD (pan width) and DAMP (wet lowpass) are shared
  engine parameters. ARP still steps chord wet through its presets.
- **Swell** means wow + amplitude modulation, not attack: chord pitch
  wobble (±6¢ wow) and per-voice AM breathing (11–37 s bow periods,
  deepened swing) carry the swell; the amp well-in is now fast and
  fixed, and chord envelopes strike closer to instantly.
- **Chug**: palm-muted percussive attack for the electric guitar/bass
  chord timbres (research: palm at the bridge chokes sustain into a
  tight chunk) — fast chord envelopes, hard pick transients, and a
  brief duck right after the transient (the palm coming down), while
  pads keep their blooms.
- **Growl as roar**: lion/tiger roars run 40–246 Hz fundamental with
  harmonics to 2–3 kHz and falling pitch contours (PLOS ONE tiger/lion
  vocal-fold study). GROWL now locks its roughness AM to f0/2
  (false-fold subharmonic), starts with a grunt burst, and its pitch
  falls and locks over ~0.6 s; factory panels start voiced
  (AM/noise/formant up) since they are the voice's identity.

## 16. Sampled attacks (real transients replace synth bursts)

Per the standing direction that attacks should be real recordings, the
audible attack transient is now a pitch-tracked sampled slice
(`app/engine/attack_sample_data.h`, `tools/convert_attacks.py`, CC0 /
public-domain sources in `docs/SAMPLE_SOURCES.md`), layered over the
sustaining voice at each retarget. Karplus-Strong voices are excited
by the pitch-matched recording written into their delay lines (second
round below). The old synth burst noise is off
under sampled instruments. Audibility fix (user report: "the sound
hasn't changed"): an isolation test (player stubbed vs active, all
else identical) showed the sample present but level-matched to the old
burst through the saturating amp front end, hence imperceptible. The
transient now (a) gets transient emphasis + edge emphasis in the
player (the 11025 Hz boxcar decimation smears pick snap), (b) is
injected after the first amp clip/sag (still through final clip +
cabinet), and (c) fires at boot for the chord. Mapping:

- E.GUITAR / TREM PICK / FUZZ DOOM + guitar-family chord timbres:
  picked Stratocaster single note (E3 root).
- E.BASS + bass chord timbre: electric bass pluck (E2 root).
- CELLO / SUNN BOW: cello spiccato bow catch (C3 root); the bow accent
  lands at sustain level ~50–100 ms in, then the oscillator swell blooms.
- BAR.SAX: clarinet staccato tongue attack (D3 root) — no CC0 saxophone
  in VSCO 2 CE; the tongue articulation is the transferable feature.
- BASSOON: bassoon staccato (C3 root).
- SITAR: harp pluck (E3 root) over the jawari-bright KS voice with its
  sympathetic taraf partials; no CC0 sitar single-note set was found.
- GROWL, ORGAN, SCREAM keep synthesized bursts: no suitable CC0 roar,
  organ-chiff or vocal sample was located (SCREAM stays modelled from
  the user-supplied sloth-scream reference, §11/§14). Pads keep blooms.

Measured on host captures (attack 0–60 ms vs sustain 1.5–1.8 s, chord
muted): E.GUITAR +9.1 dB, E.BASS +9.7 dB, BAR.SAX +8.5 dB, BASSOON
+7.1 dB, CELLO +5.7 dB, SITAR +5.4 dB. Isolation test (player stubbed):
the sample is the dominant attack signal (diff ≈ total in the first
60 ms, sustain identical at −90 dB diff); vs the pre-sample synth-burst
engine the attack window is +3.5 dB (SITAR) / +0.7 dB (E.GUITAR, whose
KS excitation already struck hard) with an uncorrelated waveform —
the amp clip ceiling caps further level difference at default gain.
Muted capture remains exact digital silence.

Second audibility round (user report: chord ducking, synth attack
still dominant on solo). Corrections, informed by how Sunn O)))'
records actually change chords — struck, then left ringing over the
previous chord's sustain (no palm-mute choke):
- The §15 palm-mute duck and the chord-envelope reset are removed for
  guitar/bass chord timbres (pads keep their bloom reset). Host capture
  of a fundamental change: the 550 ms after the press sit *above* the
  pre-press drone level (−19.2…−20.7 vs −21.5 dBFS) — strike-and-bloom,
  no dip.
- KS pluck voices are now excited by the pitch-matched recording itself
  (slice written into the delay-line buffer): the first periods heard
  are the real pick/pluck, decayed by the loop filter. The shaped-noise
  excitation — the dominant synth attack on plucks — is gone (fallback
  only). The post-clip layer drops to click-emphasis level on KS voices.
- Oscillator voices (CELLO/BAR.SAX/BASSOON) bloom from a low atk_start
  (0.08–0.12) under a stronger bow/tongue sample layer.
After this round (attack vs sustain): BAR.SAX +10.8 dB, E.BASS +6.2,
BASSOON +6.1, SITAR +4.7, CELLO +2.7 (slow bow bloom by design),
E.GUITAR +2.5 with the sustain now carried by the recording-extended
KS body (sustain −27.1 dBFS, peaks ≤0.17 FS throughout).

Third round (user report: chord change heard as two sequential
sounds; solo notes cut off dead):
- Chord pitch morph sped from 0.35 Hz to 3.5 Hz (~150 ms settle): the
  old slow glissando read as chord A sliding into chord B while the
  pick layer already played the new fundamental. Now the whole stack
  strikes together. Fundamental-change capture stays within ~1 dB of
  the struck level through the settle (no sequential dip).
- Solo release tail: at each retarget the ringing note is snapshotted
  (KS delay-line copy for plucks, frozen oscillator pair for winds)
  and decays under the new note (per-instrument tau 0.8–2.5 s), as a
  string/amp note rings through the next. A 50 ms capture guard stops
  the app's multiple retarget calls per press overwriting the snapshot
  with the new note. Measured (E.GUITAR A4→Bb4): old pitch at −39 dB
  vs new −38 dB at +100–400 ms after the change, −43 vs −41 dB at
  +500–850 ms, gone (−59 dB) by +1.3 s.

Fourth round (user report: on a chord press, first the sample alone
decays, then the sustain builds with its own attack — two sounds):
three stacked causes, all removed. (1) The pick layer's rate floor
played the slice an octave above the fundamental for ~0.6 s while the
drone was still settling/fading in. The chord layer now has a
real-time decay (~0.35 s to −20 dB) so it is a transient only — the
drone underneath is already at full level (no envelope reset, fast
morph, instant fade-in on unmute). (2) At boot, chord_env started at
atk_start and env_well at 0 while the post-clip sample bypassed both —
sample first, drone swelling in behind it. Both now start at 1.0.
(3) At true fundamental pitch (1–2 octaves below the slice root) the
stretched click is inaudible, so the floor stays for the chord layer
(landing on the voicing's top octave, transient-only via rt_decay);
solo rates never reach the floor. Measured: boot capture is at full
level in the first 50 ms hop with the strike blooming ~3 dB over the
steady drone and settling by ~0.35 s; a fundamental change blooms
−19.4 dBFS over a −23.5 dBFS pre-press drone and decays smoothly into
it — one struck sound, no sequential swell.

Fifth round (user request: stretch the chord sample further into the
drone, with crossfade): the trigger rate floor drops from 0.125 to
0.0625 (near true fundamental pitch, ~2× more stretch than the
previous round; solo rates never reach either floor), and the chord
layer's exponential real-time decay is replaced by a 0.9 s
raised-cosine crossfade (rt_fade in atkplay_next): the stretched
sample blooms over the first ~100–300 ms and crossfades smoothly into
the sustained drone, ending at exactly zero gain (no click, no step).
Measured: boot hops bloom −20.9 dBFS vs −22.9 steady and continue
flat across the crossfade end; a fundamental change merges from the
pre-press level into the new drone over ~0.9 s with no step.

Sixth round (user request: more pronounced chord attack peak):
within the clip chain, gain alone cannot raise the peak — the drone
already reaches the clip ceiling, so attack gain +4 dB bought ~0.3 dB.
The chord strike now (a) gains up (5.0 pick family), (b) gets a
real-time onset boost (×3.5 decaying over ~80 ms) on top of the
crossfade, and (c) is injected after the final clip (yc post-clip,
×1.2), so its peak stands above the drone's ceiling before the
cabinet. Measured: 5 ms windows at a fundamental change jump to
−15 dBFS vs −24 steady (+9 dB) and decay smoothly over ~0.5 s into
the drone; peaks 0.19 FS. Solo path unchanged.

Seventh round (user report: guitar chord timbres sound like hitting
an elastic band — dry samples, no FX in them; E.BASS/SHO/ORG liked,
keep). Root cause measured: all guitar timbres profiled nearly
identical (RMS −24 dB, HF ratio 0.18–0.20) because per-timbre drives
1.15–1.7 all land on the same tanh ceiling (pre ≈ ×6.8), and the
post-clip pick transient sat completely dry over the driven drone.
Redesign:
- Attack routing split per timbre (CHORD_ATK_PRE/POST): guitar
  strikes mostly saturate with the drone through the front clip
  (timbre character), with a small post-clip peak component;
  E.BASS keeps its all-post routing untouched.
- Per-timbre post-clip lowpass (750 Hz SUNN GTR, 900 FUZZ, 2400
  E.GUITAR, 3000 LIFE METAL, 5200 BLACK ONE; bypass for the liked
  timbres) — spectral shaping that survives the ceiling.
- Drives rebalanced around the ceiling: LIFE METAL 0.6 (clean
  headroom), E.GUITAR 1.2 (crunch edge), SUNN GTR 3.2 dark wall,
  FUZZ GTR 4.6 sub-heavy grind, BLACK ONE 3.6 bright + 11 Hz
  tremolo-pick AM applied post-clip (pre-clip AM was compressed away).
Measured before→after (band shares <300 Hz / 300–1200 Hz / >2 kHz):
SUNN GTR hi 0.016→0.003, FUZZ hi 0.011→0.004 (dark walls); BLACK ONE
hi 0.018→0.026 with 11 Hz envelope AM 0.002→0.147 (black-metal
pulse); LIFE METAL cleaner/quieter (−25.1 dBFS); E.BASS byte-identical
profile. Boot strike still peaks −15 dBFS (5 ms) over −21 steady.

Eighth round (user report: guitar chord attacks are dry, not effected
by fuzz/reverb, out of place; and a single-string pluck in a chord
section): the strike is now (a) per-voice — one pitch-tracked
transient per chord tone, strum-staggered ~6 ms apart (E.BASS keeps
its single-voice attack) — and (b) effected: guitar strikes get
their own tanh saturation stage post-clip (per-timbre drive:
FUZZ 14, SUNN/BLACK 10, E.GUITAR 6, LIFE 4) so the peak carries fuzz
character through post-LP + cabinet, plus the PRE path saturating
with the drone and the reverb tap fed with the full strike. A purely
PRE route was measured inaudible (attack = steady level at the tanh
ceiling); a purely linear POST route was the dry sound complained
about. Measured: attack window crest ~2.0 (saturated, vs dry spike),
5 ms peaks +5 dB over steady drone decaying into it; E.BASS attack
unchanged (+4.8 dB, clean timbre as liked). Peaks ≤0.19 FS.

Ninth round (user report: better, but the crossfade still sounds
like something dropped to the floor, then the drone separately):
measured envelopes showed the actual mechanism — per-voice slices
end at different real times (0.45–1.2 s by rate) while the cosine
crossfade was still at ~40%, so the sample stopped audibly and the
quieter drone continued alone; additionally the strike drove the
sag follower, ducking the drone for ~1 s after landing. Fixes:
per-voice crossfade duration = 85% of that voice's stretched slice
life (fade completes before the slice ends, gain reaches exactly 0
while the slice is still sounding); sag now follows the drone-only
signal; complementary drone swell (drone −50% at the strike,
recovering cosine-wise as the sample fades); gentler transient
shaping on chord players (tb 0.45, peak boost 2.5→1.4, POST2 down).
Measured: fundamental-change envelope now decays smoothly from the
strike bloom to the steady drone with no step at any slice end
(largest 50 ms hop step ~2.6 dB, within bow-AM wander); boot settles
the same way. Peaks ≤0.19 FS, muted still digital silence.

Tenth round (user report: dropped-object effect persists; add pan
(±50%) to both sections, delay on solo, angelic choir + ethereal pad
solo instruments):
- Thud/fart balance: rate 0.0625 = sub thump (low-band share 0.31),
  rate 0.18 = detached buzz through saturation ("digital fart",
  user-verified), 0.125 still buzzed. Final balance: round-8 shaping
  (floor 0.0625, tb 1.0, peak boost 2.5, SAT 6–14, POST2 0.85–0.9,
  PRE 4–5) with the strike truncated to the click segment (~38 ms of
  source, fade done by ~0.13 s) so the saturated body never sustains
  into buzz, plus structural fixes (per-voice fade-before-slice-end,
  complementary drone swell, sag-from-drone). Measured: attack bump
  +4.3 dB, crest 2.18 (effected, not square, not dry), decay complete
  by ~0.15 s. TREM PICK factory AM now max (depth 0.6 @ 11 Hz;
  measured envelope AM 0.33).
  CPU: the round pushed the emulator out of time at
  240 MHz — sag detector no longer spends a tanh per sample (cheap
  clamped magnitude, drone-only as before), delay tap computed per
  block with conditional wrap (no modulo/division in the hot loop),
  POST2 tanh guarded to strike samples only.
- Pan: per-section pan params (−0.5…+0.5, linear law, center = dual
  mono as before), applied at the cabinet sum into separate L/R
  speaker highpasses feeding the shared air/tremolo stage. Measured
  ±5–6 dB L/R at the extremes.
- Solo delay: mono half-rate (22050 Hz) ring tapped post-cabinet,
  30–220 ms, feedback 0.38 through a damp lowpass, wet level knob.
  RAM was the constraint (~3 KB free): KS and tail delay lines
  converted float→int16 (scale 6000) to fund it; solo levels
  unchanged within variance. Old-note echo energy +3–4 dB in the
  repeat window with delay on.
- New solo instruments ANGEL CHOIR (slow formant swell, detuned
  pair, vibrato bloom) and ETHEREAL (slow triad-pad bloom, wide
  detune, breath noise), appended as indices 12–13; SCREAM pinned
  as DRONE_SCREAM_INST (was implicit last-index).
- UI: fifth FX-cycle stop SPACE page (CH PAN / SO PAN / DLY TIME /
  DLY LVL); settings magic FMOL. Host suite 96 checks pass incl.
  space-page and new-instrument walk expects.

Eleventh round (user request: ~40 ms attack envelope for chord
guitars): guitar-timbre strikes now complete their crossfade in
40 ms real time (E.BASS keeps its longer liked strike). Measured:
strike confined to the first ~50 ms (crest 2.35–2.40, effected),
steady drone immediately after, no sustained buzz plateau. Follow-up
after re-listening (guitars still not right): reference check
(Model T = clean high-headroom amp, pedals do the grit, dynamics
diverse) → guitar drives lowered to the tanh knee with post-clip
loudness compensation, POST2 transient stage removed (PRE strike
saturates the amp itself), and a picked-chord voice bloom
(strike_env ×3.2 decaying τ=0.3 s, sag tapped pre-bloom) so the
strike is the chord tones breaking up, not a layered sample.
TREM PICK factory AM maxed (depth 0.6 @ 11 Hz, measured envelope
AM 0.33). CPU: strike shaping factors computed per render block
(atkplay_block) — chord presses no longer spike out of time.

Twelfth round (user request: audit every solo instrument; hit/slide
adjustable solo keys; duophonic max 2 keys):
- Audit of all 14 solo instruments (host captures): all sound, no
  dead voices; BAR.SAX/BASSOON flagged unrealistic (raw square
  oscillators, factory panels zeroed). Redesigned per doom-jazz
  references (Bohren's Clöser; dark-jazz bari practice): sax =
  sine-saw reed, LP ~1100 Hz, breath noise up, formant +7 dB @
  1000/2100 Hz, slow breath AM (6 Hz); bassoon = saw reed, nasal
  formants 600/1400 Hz boosted, LP ~1300 Hz, breath. Measured sax
  band shares now 0.91 low / 0.08 mid / 0.014 high (sub-toned bari).
- HIT/SLIDE mode + DUOPHONIC (SPACE page rows 5–6, settings FMOM):
  engine tracks held solo keys. HIT: per-key attack as before;
  holding a second key captures the first as a sustained second
  voice (tail machine held, gain 0.85); releasing it decays; a third
  key steals. SLIDE: monophonic legato glide (no re-attack, pitch
  per-instrument glide), releasing the top key glides back to the
  held one. Last-key release rings out through the tail in both
  modes. Measured (organ): both pitches present under two held keys
  (440 Hz second voice at full level), released pitch gone (−60 dB)
  after key-up with the held note promoted back. Panel restore uses
  a separate path so knob turns never disturb held/duo state.

Thirteenth round (user request: rebuild GROWL and SCREAM vocals from
real-life references): based on the voice-science literature
(death-metal growl = ventricular/aryepiglottic supraglottic
oscillation at 2:1–4:1 to the folds, ~70–100 Hz near-constant while
perceived pitch moves; spectrum noise-dominated with 2–4 kHz
resonance clustering; scream/distortion = ventricular folds near
1:1 plus chaotic aperiodic noise):
- GROWL: roughness oscillator no longer tracks f0/2 — it now runs at
  clamp(f0/2.5, 55–95 Hz), i.e. near-constant ~77 Hz supraglottic rate
  under the perceived fold pitch (measured envelope AM peak @ 87 Hz
  at our register). Saturation grit (tanh ×2) into the vowel shaper,
  pulse-gated noise exciter raised, pitch-fall scoop deepened
  (+50¢, τ 0.45 s), factory AM/noise panels up.
- SCREAM: saturation grit (tanh ×1.8) into the 2.6/3.4 kHz formant
  bank, factory AM/noise panels up (measured: 53 Hz flutter retained,
  HF cluster peak ~2.0–2.7 kHz). Both keep pitch jitter (chaotic
  component) from earlier rounds.

Fourteenth round (user report: bug — drone after the note is gone;
sax attack wrong, missing its roar): release semantics corrected
after a follow-up report that notes must drone: last-key release
keeps the note sustaining at full level (sustain-until-changed is
the core behavior; decaying tails are only for note changes and
for a released second voice). Panel restore no longer captures over the held second voice
(knob turns during duophonic play previously overwrote it). BAR.SAX:
clarinet tongue sample gain halved, oscillator bloom slowed
(atk_start 0.08 / tau 0.28) so the reed body carries the attack, and
a growl flutter added (13 Hz AM, factory depth max; measured
envelope AM 0.089 @ 13 Hz after the amp).

Fifteenth round (user request: sax flutter is not roar; adjust
octave to actual range on instrument change; audit chord selections
for unique soundings):
- BAR.SAX roar rebuilt like the growl voice: supraglottic-rate AM
  (clamp(f0/2.5, 55–95 Hz) instead of the 13 Hz flutter) plus a tanh
  grit stage into the formant bank. Measured envelope AM peak
  0.106 @ 95 Hz (neighbors ≤0.013).
- Actual-range offsets corrected: BAR.SAX −12→−6 (bari sounding
  register), SITAR 0→−12 (main tuning register), ANGEL CHOIR 0→+12
  (soprano register). Instrument switching is now pitch-continuous:
  the engine compensates key/octave for the offset delta (clamped
  to key 0–28 / octave 0–2), so changing timbre mid-note no longer
  jumps pitch; the app syncs its key/octave state after a switch.
- Chord timbre audit (all 9, steady-state bands/crest/RMS): every
  timbre measurably distinct — E.BASS low-heavy (0.66 low), FUZZ
  low 0.33, ORG/BLACK bright (hi 0.010), E.GUITAR mid-focused,
  SUNN GTR dark low-mid, LIFE cleanest crest, PAD/SHO slow-bloom
  cousins separated by detune/attack behaviour.

Controls revision (user request: tight, user-friendly, easy to access
and remember): home page is now the performance surface — SELECT chord
vol, ALGO structure (immediate, staging abolished), PRESET chord timbre,
K1 solo vol, K2 solo octave, K3 FB density, K4 solo instrument.
Set-and-forget parameters
moved off the home knobs: FB TIME to the SPACE page (K4). Page cycle
reordered home → FX → chord → SPACE → reverb so pans/delay/glide are
three taps away. HOME button now goes to the home page and unmutes
(press again on home to reset structure+fundamental). Host suite
updated (102 checks).

Sixteenth round (user report: LIFE METAL ≈ E.GUITAR, FUZZ ≈ SUNN
GTR; home page must stay minimal): pairs separated structurally —
LIFE goes clean/bright/slow-swell (drive 0.25, post-LP 4200,
detune 1.5, soft attack) vs E.GUITAR dark crunchy instant
(drive 0.85, post-LP 1900); SUNN GTR dark slow bloom wall
(drive 0.5, post-LP 900, tau 1.3 s swell, wide detune) vs FUZZ GTR
squared sub-heavy grind (drive 2.6, sub 1.5, tight detune).
SUNN/LIFE bloom envelopes reset on chord change and timbre switch.
Measured steady bands: LIFE hi 0.009 vs EGTR 0.003, FUZZ low 0.31
vs SUNN hi 0.001. Home-page CH/SO CAB indicator lines removed at
user request (home page stays minimal always: names + figures).

Chord spectral audit (user request: every chord preset spectrally
analysed, each pair ≥30% different): steady-state 9-band spectra
(20 Hz–12 kHz) measured for all 9 timbres and pairwise cosine
distances computed (`tools/chord_spectral.py`). Separation levers,
in order of effect: per-timbre loop register (CHORD_INST_OFF:
EBASS/SUNN −12, PAD/ORG/LIFE +12, rest at pitch), per-timbre
formant pair on the chord sum, voice/post LP extremes, drives.
Result at ship: median pairwise distance 46%, 22/36 pairs ≥30%
(all cross-register pairs clear 30%); the remaining same-register
cousins (EGTR/FUZZ/SHO/BLACK around the source's ~230 Hz formant
peak) sit at 0–17% steady-state spectral distance but are
separated perceptually by attack (40 ms click vs bloom), BLACK's
11 Hz tremolo AM, FUZZ's squared crest and SUNN/LIFE swell
envelopes. The shared EBow source spectrum bounds how far
steady-state spectra can be pushed apart with EQ alone.

Cleanup + structure reorder + health check (user request): unused
and leftover code deleted — staged-structure remnants (struct_pend,
engage_pending, chord_text_pend; ALGO is immediate since the controls
revision), drone_set_transpose/transpose_semi, legacy par.swell
field, POST2/SAT transient stage tables (all-zero), KS noise-excitation
fallback + SOLO_KS_BRIGHT (all KS instruments are sampled), the
silenced solo sub-voice rendering (v0 at gain 0; solo levels verified
bit-identical after removal), drone_solo_floor, fig_line, and two
unused variables in app.c. Chord structures reordered by doom-metal
usage: -Yo5 (power stack) → -Yo → -In → -Yo9 → -Clus1 → -In5 →
-Clus2 → -Clus3 (pure cluster last); settings magic FMON for the
layout + ordering change. Health check: host suite green (100
checks), no new compiler warnings in our files, duo/slide/sustain
regression captures unchanged, muted capture exact digital silence,
fm1-emu boots clean at 240 MHz under chord/solo/duo play.

Palette restoration (user request: include all chords from all
genres again): the full pre-restriction palette (32 structures at
48edb70) plus the four later gagaku voicings (-Yo5/-Yo9/-In5/-Clus3)
is selectable again — 36 structures ordered by doom-metal usage:
power/minor doom staples first (5, m, mpent, phr, blues, m7b5,
mb5, 5b5, dor, sus4/sus2), then the gagaku core (-Yo5/-Yo/-In),
death-metal stacks (dim/aug), remaining doom/dorian colours, doom
jazz (m9/m13/maj9/maj7#11), gagaku clusters, psych/prog/fusion and
free-jazz clusters last. Categories ride along (DOOM METAL, STONER,
SLUDGE, DEATH METAL, DOOM JAZZ, GAGAKU, PSYCH, PROG, SPIRITUAL,
FUSION, FREE JAZZ). Settings magic FMOO.

Controls alignment with stock FM-1 conventions (deep-research pass
over the stock manual and V16 guide): OCT−/OCT+ now shift the solo
keyboard octave up/down (stock semantics; structure is the ALGORITHM
encoder, as on stock), HOME goes to the home page (press again to
reset), and holding SEL while turning coarse-steps values ×5
(felucca convention). Bug hunt fixes bundled here: panel restore no
longer re-fires solo/chord attacks on every knob turn (restore and
instrument setters now skip retarget when unchanged — verified by
capture: no attack spikes when turning solo volume during a held
note); delay tap changes are smoothed (no repeat/skip clicks);
chord_started declaration order. Health: host suite green (101
checks), no new warnings in our files, duo/slide/sustain regression
captures unchanged, muted capture exact digital silence, emu load
unchanged (~52–60% at 240 MHz, no out-of-time under chord/duo stress).

FUZZ DOOM solo rebuild (user report: does not sound like fuzzy
doom tone): the KS pluck decayed −11 dB into its steady window
(clean-pluck behaviour). Now near-infinite KS sustain (damp 0.9985,
decay-to 0.97 plateau = fuzz compression wall), factory drive up
(panel 110), LP ~2500, mid formant boost (EW mids rule). Measured:
steady −23.5 dBFS (was −35.5), crest 1.78 (fuzz-compressed, was
3.58 pluck-like), bands low/mid/high 0.35/0.51/0.136. Follow-up
(thin/high-pitched report): register dropped an octave to riff
range (offset −12) and darkened (LP ~900, low formant 350 Hz,
wide detune) — high-band share 0.136→0.014, low share 0.47.
Reference corrected to Melvins (user clarification): Buzz Osborne's
tone is solid-state Sunn/Hilbish heads with bass-overdrive and
Blue-Box sub-octave grind into 15-inch cabs — tight lows, midrange
growl, dry. FUZZ DOOM gained a clean sub-octave layer under a
squared body (Blue Box character; measured sub 110 Hz at −24 dB
under the 220 Hz riff fundamental) with the rectified octave-up
crackle reduced to a low blend.

MDB CLEAN solo instrument added (user request: My Dying Bride
reference, clean guitar patch for solo keys; FUZZ DOOM confirmed
better after the Melvins retune). New preset index 14 (append-only),
§2c. Measured host capture (key 22, chord muted): attack −24.0 dBFS
(≈ E.GUITAR's −24.1), slower natural decay (−28.7 steady vs
E.GUITAR −29.6; still ~2 dB higher 1 s out), crest 2.57 (clean
pluck, not compressed), high-band share 0.000 vs E.GUITAR 0.035
(warm neck-pickup LP ~2100 + low drive). Settings magic bumped
FMOO→FMOP (ipar grows 14×7→15×7; saved panel resets once).
Follow-up (user: bright attack, not enough reverb+chorus;
reference = "The Cry of Mankind"): fingerpicked attack rebuild
(excitation lowpassed in-loop, transient layer 0.75→0.08, bright
term 0.7→0.15, bloom onset 0.35/0.18 s), LP panel 88→64 (~1050 Hz),
drive 20→16, detune 72→118 plus a modulated chorus sweep (±8¢,
0.85 Hz), patch-level reverb boost ×4.2 clamped 0.40 at tap and
render. Measured vs first voicing: attack-60ms RMS −27.4 vs
−24.3 dBFS, HF (≥3 kHz) share 0.0001 vs 0.0015, attack centroid
491 vs 605 Hz. “Your River” match round (user-linked video,
0:00–1:18 clean intro): register −12, quarter-rate delay
(440 ms reach, knob remapped, default knob recentered so the
stored default still means ~127 ms), MDB delay floor 328 ms with
wet ×2.2 / feedback 0.50. Measured on a two-note arp capture:
first-note band held ~5 dB higher through the repeat windows
with delay on vs DLY LVL 0 (second repeat −0.7 vs −6.0 dB
relative to pre-echo).

Release bug hunt (formant identity bug): the solo `bq_peak`
coefficients made numerator == denominator (b0 = 1, a1 = b1,
a2 = b2), so the solo formant stage — and the GROWL vowel shaper,
which shares the function — were exact identity filters: the
FORMANT panel and vowel morphs did nothing in steady state.
Fixed to true RBJ peaking (a0 uses α/A; the chord stage `chf_set`
already had it right); `form_set` no longer zeroes filter states
on every panel apply (that would click now that the filter is
real). Measured pre/post host captures (EGTR control bit-identical):
SCREAM high-band share 0.34→0.79 (the 2.6/3.4 kHz bank now real),
BASSOON mid share 0.05→0.36 (nasal 600 Hz formant now real), SAX
high 0.03→0.12, GROWL steady +1.3 dB and vowel A/B spectra now
differ strongly (mid share 0.32 vs 0.76); steady levels and peaks
unchanged (≤0.17) on every instrument. Factory formant panels were
designed for the intended gains, so no retuning was needed beyond
keeping them (all are user-adjustable on the FX page, and now
actually work). Silent boot (user request): the engine starts
chord/solo-muted with both fades at 0 — digital silence until the
first key press on that side (verified by capture: peak exactly 0
with no keys, full level from the first press; solo unmute now
strikes instantly like the chord side instead of fading in).
Hardware CPU round (user reports from a real FM-1: everything
buzzing/static, MDB like a buzz, CHOIR like static, while host/emu
renders were clean): USB-captured hardware audio showed the render
starving — 31% of samples in identical-value runs vs 0% on host.
Bisected on the connected unit: bypassing both cabinet convolutions
→ 0.000; one section's convolution → clean; chord voices muted from
boot → clean. Fixes shipped together: render path moved to RAM
(.app_ram, PLAT_RAM_CODE on drone_render + hot helpers, local
always_inline fastmath copies, FAR calls to XIP helpers allowlisted
in fm1.toml), chord voices rendered at half rate (dark LF drone,
held between samples), muted chord voices skipped entirely,
granular phase via precomputed reciprocal, and cabinet convolution
at eighth rate (128 taps @5512 Hz, same 23 ms span, ≥98% of IR
energy, 4-accumulator loop). Post-fix hardware captures: held-sample
fraction 0.002 (MDB, natural KS decay envelope) / 0.000 (CHOIR,
sustained pitch), both-sections 0.019. Emulator load figures
understate real pi32 cost (flash fetch + FPU latency) by ~2×.
Follow-up (hardware: high-pitch ringing everywhere, chords
unbalanced): the eighth-rate linear interpolation images at
5.5 kHz rang audibly; Catmull-Rom cubic interpolation replaced it
(host capture: HF share preserved 0.092 vs 0.003 for linear, image
band empty). Also from hardware reports: SPACE-page GLIDE/DUO and
chord-page SUB DIV were any-turn toggles that flipped accidentally
while turning adjacent knobs (duophony silently lost) — now
direction-sensitive (CW/CCW = on/off, f/4/f/2). Second-core split
(verified on hardware): chord section renders on core 2 at full
rate, quarter-rate cabinets restored on core 1 — held-sample
fraction 0.000 with both sections sounding (was 0.31 single-core),
MDB/CHOIR/duo captures clean; output gain re-raised to 2.6e6
(peaks ~0.16 FS, ceiling at 0.449). The half-rate chord and
eighth-rate cabinet compromises are retired.

## Sources

- Guitar World, Sunn O))) gear interview (drop A, Travis Bean, RAT/Life Pedal, Model T wall) — guitarworld.com/artists/guitarists/sunn-o-stephen-omalley-greg-anderson
- EarthQuaker Devices, Sunn O))) Life Pedal V3 — earthquakerdevices.com/blog-posts/sunn-o-life-pedal
- Premier Guitar, Rig Rundown: Sunn O))) and Rig Rundown: Sleep; Matt Pike "Chug, Punch, and Sustain" — premierguitar.com
- My Dying Bride: Equipboard/Riffrig rig pages (Craighan guitars, Marshall JCM900 4100, Peavey 5150, Line 6 POD Pro direct recording) — equipboard.com/pros/andrew-craighan, riffrig.com/rigs/andrew-craighan; Chronicles of Chaos interview 1999 (clean arpeggio foundation, "The Cry of Mankind") — chroniclesofchaos.com
- Siesta Audio, "Electric Wizard guitar tone" (FZ-2 stacking, 400 Hz–1 kHz mids, clean low layer) — siestaaudio.com/journal/electric-wizard
- AllMusic Bohren & der Club of Gore biography; The Quietus Bohren interview; Free Jazz Collective Bohren reviews — allmusic.com, thequietus.com, freejazzblog.org
- Stanford University, Gagaku orchestration & woodwinds (hichiriki/shō/ryūteki, aitake, te-utsuri) — gagaku.stanford.edu
- National Theatre of Japan, gagaku instrument pages — ntj.jac.go.jp
- Helen Money (Alison Chesley): AllMusic biography; Reverb interview — allmusic.com, reverb.com
- The Quietus, Stephen O'Malley interview (Ebow guitar, playing amps) — thequietus.com
- YouTube album releases, official channels only (§6): Southern Lord *Life Metal* full album (jVOWnojv_jQ) and track uploads; Band Official *Black One* tracks (a9FwrBD9TSU); Southern Lord *Monoliths & Dimensions* tracks (*Alice* COz1DFfBgcc), *Kannon* (RMtHXzIsCgs), *Metta, Benevolence* BBC session; Band Official/Sub Pop *sunn O)))* (2026) official audio (XXXQbGvofeo) — youtube.com
- Ethnomusicology Review, UCLA (tremolo-picked anatomy of "It Took the Night to Believe"); The Vinyl Factory essential-Sunn guide (*Black One*); Southern Lord *Life Metal*/*Pyroclasts* session notes (all-analogue Albini sessions, modal drone practice) — ethnomusicologyreview.ucla.edu, thevinylfactory.com, southernlord.com
- Arthur Magazine, OM interview ("Most High", 2006) + AllMusic/Pitchfork *Pilgrimage* reviews (Cisneros/Hakius guitarless bass-riff drone, repetition-core) — arthurmag.com, allmusic.com, pitchfork.com
- Revolver, "How Melvins Invented Sludge" (*Gluey Porch Treatments*, slowing hardcore) — revolvermag.com; Louder, "Crowbar: Bleeding For Metal" (B tuning) — loudersound.com; KaosMetal Crowbar explainer (pile-driver tempo, behind-beat drag) — kaosmetal.com
