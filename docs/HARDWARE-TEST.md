# FMM-O))) hardware test — FM-1 bench checklist

Run on a real FM-1 (either flash part: Puya `856014` or UC25HQ80
`B36014`). Everything before this list is verified in fm1-emu and the
host simulator; this pass covers what only hardware can prove.

## 0. Identify the unit (non-destructive)

- Connect FM-1 by USB (data cable, not charge-only). It should appear
  as a USB MIDI device.
- `python3 tools/fm1_install.py --info` (fm1-base) — reads identity
  and flash chip from the running firmware. Record: identity, flash
  part. Our firmware must accept **either** part (boot check +
  installer both do).

## 1. Install the release package

- Via the site `install/` page (Chrome/Edge) or
  `python3 tools/fm1_install.py app/build/fmm-o-0.1.0.fwsc`.
- Unit shows UPDATE steps and reboots into FMM-O))) by itself.
- **Interruption drill** (once, deliberately): start an install,
  pull USB mid-write, reconnect, press Install again — the installer
  resumes and finishes; the unit must come up running FMM-O)).
  It must never end up unbootable: the loader/bootloader is not
  overwritten by an app install (see `docs/RELEASE.md`).

## 2. Boot behaviour

- Power on: opening screen ~1.8 s, then home page. **Silent**:
  no chord, no solo until a key is pressed (no key LEDs lit).
- Press a left key → chord starts (that fundamental, E5 structure `5`
  by default). Press the same left key again → chord fades out.
- Press a right key → solo starts. Same key again → fades out.
- HOME → home page + both sides sound; HOME again → reset E5.

## 3. Controls matrix (against `docs/CHEAT-SHEET.md`)

- All 7 home knobs turn both ways, no dead zones, SEL-held = coarse.
- FX button cycles home→FX→chord→SPACE→reverb; every page's knobs
  match the cheat sheet; ann/self-test: each change announces.
- Buttons: SEL (12 solo insts), ENV (f/2↔f/4 audible sub change),
  LFO/OCT±/K2 (solo octave), GLO (retired),
  EDIT/SEQ (chord/solo cabs differ), ARP (reverb steps), SAVE
  (LED lit when dirty, off after save, survives power cycle).
- Keys: duo (hold 2 right keys, release one → legato return),
  SLIDE mode (SPACE K2), last-key release keeps droning.

## 4. Sound checks (listen)

- Chord: `5` on E1/E2 — sub weight, no 10–20 Hz pumping (motorboating)
  at f/4; structure changes morph, fundamentals glide.
- Each solo instrument once: attack character, register, sustain;
  FX-page panels audibly change that instrument only.
- FUZZ DOOM (Melvins ref), MDB CLEAN (Your River intro: chorus,
  328 ms delay repeats, wash), SCREAM shriek. E.BASS chord: asymmetric
  clip grind; high SAT + LF-heavy chords: no crackle.
- Master volume: no clipping crackle at max; idle hiss gated
  (mute chord+solo → silence, incl. reverb tail dying out).

## 5. USB backup/restore (hardware)

- Site `backup/` page: back up → change panel → restore → panel
  matches the backup (and SAVE LED state is consistent).
- Terminal equivalent: `fm1_backup.py` backup/restore round-trip.

## 6. Soak + robustness

- 30 min continuous drone at match settings: no dropouts, crackle,
  overheating or pitch drift beyond the designed slow evolution.
- Power-cycle a few times: boots silent, saved panel returns.
- MIDI: below C3 moves fundamental, above plays solo; note-off
  semantics per manual (duo release / legato return, last note drones).
- Held chord for minutes: HOLD clock runs, feedback breathes,
  extension voice wanders but chord identity stays.

## Record

Fill in: unit flash part, firmware build (from the boot/version
announce), date, and any step that fails. A fail on §1 interruption
or §2 boot silence is release-blocking; listening notes (§4) are
tuning feedback, not blockers.
