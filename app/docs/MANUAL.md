# FMM-O))) manual

![FMM-O))) home screen](img/screen-ready.png "FMM-O))) home screen: chord left, solo right")

FMM-O))) is an always-on drone instrument for the M-VAVE FM-1, built from
fm1-base and the Felucca hardware layer. It recreates the Sunn O))), Sleep,
OM, Electric Wizard, Melvins and My Dying Bride sound worlds: a sampled
guitar chord stack tuned down to E1, through a saturated, sagging amp and
real cabinet impulses, plus a separate solo instrument on the right-hand
keys. Research behind every timbre: `docs/SOUND_PROFILES.md`.

**It boots silent** — no chord or solo sounds until the first key press
starts that side (the restored panel is shown and ready). **There is
no note-off.** Press a key and that chord or solo note sustains
until the next key replaces it. Releasing a key does not stop the sound
(duo and slide releases are described below); pressing the active key
again fades that side out, and any key on that side fades it back in.

## The keyboard is split in two

- **Left keys (0–11) are fundamentals only** — twelve notes chromatic from
  E1 (E, F, F#, G, …). The chord **structure** (voicing) never changes
  when you press them; every chord note follows the fundamental. Voices
  glide to the new root in about half a second.
- **Right keys (12–26) are solo only** — a sustaining lead voice from its
  own fixed base (B3 + key + 12 × solo octave, plus a per-instrument
  register offset). The solo is a separate instrument: chord changes,
  structure changes and chord timbre never retune or restart it, and
  solo changes never touch the chord.

### Solo playing modes (SPACE page)

- **HIT** (default): every key press re-attacks. Press a second key while
  holding the first and the first note keeps sounding underneath as a
  sustained second voice (**duo**, max 2 voices); releasing the second
  key lets it ring out under the first, releasing the top key returns
  legato to a still-held key.
- **SLIDE**: legato — new keys glide to the new pitch with no re-attack,
  monophonic.

## Pages and knobs

The **FX** button cycles five pages: **home → FX → chord → SPACE →
reverb → home**. **HOME** returns to the home page (and unmutes both
sections); pressing HOME again on the home page resets structure and
fundamental to E5. Holding **SEL** while turning any value knob turns in
coarse steps (×5).

### Home page (the performance surface)

| Knob | Action |
|---|---|
| SELECT | chord volume |
| ALGO | chord structure, immediate (36 voicings, no staging) |
| PRESET | chord timbre (9 profiles) |
| K1 | solo volume |
| K2 | solo octave 0–2 |
| K3 | room-feedback density |
| K4 | solo instrument (like SEL) |

### FX page — solo timbre editor

Every knob edits the **current solo instrument**; edits are stored per
instrument (15 panels): SELECT LP · ALGO DRIVE · PRESET DETUNE ·
K1 VIBRATO · K2 AM · K3 NOISE · K4 FORMANT. Instruments ship with clean
factory bases (a few — GROWL, SCREAM, BAR.SAX, BASSOON, FUZZ DOOM,
MDB CLEAN — ship voiced).

### Chord page

SELECT chord volume · ALGO structure · PRESET chord timbre ·
K1 fundamental · K2 sub-bass level · K3 sub divider f/2–f/4 ·
K4 amp saturation.

### SPACE page

SELECT chord pan (±50%) · ALGO solo pan (±50%) · PRESET delay time
(30–440 ms) · K1 delay level · K2 glide HIT/SLIDE toggle ·
K3 duophonic on/off · K4 room-feedback fade time (30–480 s).

### Reverb page

One shared granular reverb engine for both sections: SELECT chord wet ·
ALGO solo wet · PRESET grain size · K1 density · K2 pitch ·
K3 spread · K4 damp.

## Buttons

| Button | Action |
|---|---|
| FX | cycle pages (above) |
| SEL | solo instrument +1 (pitch-continuous switching) |
| ENV | sub-bass oscillator f/2 ↔ f/4 |
| LFO | solo octave cycle 0→1→2→0 (K2/OCT± set it directly) |
| GLO | growl vowel cycle AH→EH→EE→OH→OO (also advances on each new GROWL key) |
| EDIT | chord-section cabinet IR (6 IRs) |
| SEQ | solo-section cabinet IR (6 IRs, independent) |
| ARP | chord reverb preset OFF→SUBTLE→MORE→BIG |
| OCT− / OCT+ | solo octave down/up (stock FM-1 semantics; structure is ALGO) |
| SAVE | store the panel (LED lit while unsaved changes exist) |
| HOME | home page + unmute; again on home page: reset to E5 |
| MASTER | volume |

MIDI mirrors the split: notes below C3 (48) select fundamentals, notes at
or above C3 set the solo by absolute pitch. Note-offs release the solo
only in the duo/slide senses above; the last note always drones on.

## Instruments

**Chord timbres** (PRESET knob; guitar/bass/pad families only):
E.GUITAR, E.BASS, PAD, SUNN GTR, FUZZ GTR, SHO PAD, ORG PAD, BLACK ONE,
LIFE METAL. A sine sub-bass oscillator always tracks the fundamental at
f/2 or f/4 (ENV), independent of timbre.

**Solo instruments** (SEL/K4; each in its own register, switching keeps
the sounding pitch): E.GUITAR, E.BASS, CELLO, BAR.SAX, GROWL, BASSOON,
SUNN BOW, TREM PICK, FUZZ DOOM, ORGAN, SITAR, SCREAM, ANGEL CHOIR,
ETHEREAL, MDB CLEAN (My Dying Bride-reference clean guitar: fingerpicked
attack, modulated chorus, long ring, patch delay/reverb — see
`docs/SOUND_PROFILES.md` §2c).

## Chord structures (36, ALGO order)

`5, m, mpent, phr, blues, m7b5, mb5, 5b5, dor, sus4, sus2, -Yo5, -Yo,
-In, dim, aug, m#5, 7b5, -Yo9, m9, m13, maj9, maj7#11, -Clus1, -In5,
7#9, 7b9, maj#11, 7#5, maj9#11, quart, m11, -Clus2, -Clus3, wtone, clus`
— doom-metal usage first, across doom, stoner, sludge, gagaku, doom
jazz, psych, prog, spiritual, fusion and free-jazz categories.

## Sound

Chord voices play a real CC0 EBow guitar loop, pitch-tracked per voice;
solo voices are Karplus–Strong plucks (excited by real recorded attacks)
or oscillator/reed/formant voices, all with sampled/recorded-modelled
attacks. Both sections run through per-section saturated amp + sag into
their own cabinet IR (real measured CC0 cabinet responses, 256 taps at
11025 Hz), then a shared granular reverb (separate wet per section) and a
30–440 ms feedback delay on the solo. Held chords evolve over minutes:
detune/brightness/drive drift, an extension voice wanders a semitone or
two, and the room feedback fades in and out on the FB TIME cycle — the
chord's identity never changes on its own. The screen's HOLD clock shows
how long the current chord has been held.

## Saving, backup and restore

**SAVE** stores the whole panel (knobs, pages, per-instrument FX edits)
to the FM-1; the SAVE LED stays lit while changes are unsaved. Over USB
you can also back up and restore the saved settings from the
backup page (`backup/` on the site, Chrome/Edge) or with
`fm1_backup.py` from fm1-base, and keep the settings as a file
through the companion page.
Restoring replaces all saved settings with the backup's.

## Try it and install

- Browser emulator (`emu/` on the site) — the same code in WASM; no hardware needed.
- Install page (`install/`) — flashes the firmware over USB from
  Chrome/Edge and can put M-VAVE's firmware back.
  If an install is interrupted (cable pulled, browser closed), the unit
  stays in update mode with the loader intact: reconnect and press
  Install again to resume/finish — see `docs/RELEASE.md`.
- Backup page (`backup/`) — save/restore your settings over USB.
