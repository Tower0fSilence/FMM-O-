# Cabinet IR sources

The six switchable cabinets in FMM-O))) are **real measured impulse
responses**, not modelled ones (the v0/v1 synthetic resonant-network IRs
were replaced after they tested as unrealistic).

## Embedded: Jester Dyne Brutal Pack 1.0 (CC0 1.0)

- Author: Jester Dyne Productions (Bastian Karschewski)
- Pack: <https://www.jester-dyne-productions.com/brutal-ir-pack>
- Licence: **CC0 / public domain dedication** (handbook: "All IR's are
  completely free to use in your private and commercial Projects"), so
  embedding processed derivatives in this firmware is clean. Credit is
  given here and in `app/engine/cab_ir_data.h` / `drone.c`.
- Capture: modified/oversized Behringer BG412S 4×12, upper speaker
  positions; Celestion Vintage 30, Celestion Rockdriver Junior
  (G12F-60) and Eminence DV-77 speakers; Shure SM57, Sennheiser e606 /
  e935 and Pyle PDMIC78 microphones; semi-live room.

Selected slots (44.1 kHz files; handbook patch list):

| Slot | Preset | Speaker(s) | Mic(s) |
| --- | --- | --- | --- |
| 0 | COOKIE MONSTER | Celestion Vintage 30 | SM57 |
| 1 | OCTOBER 32TH | Eminence DV-77 | SM57 |
| 2 | KITTEN SLAYER | Celestion Rockdriver Junior | e606 |
| 3 | KAIJU TAMER | Rockdriver Jr. + DV-77 | e606 + SM57 |
| 4 | WORLD COLLIDER | Celestion Vintage 30 | SM57 |
| 5 | BIG BUBBA | Rockdriver Jr. + Vintage 30 | e606 + SM57 |

Processing (`tools/convert_ir.py`, deterministic): onset trim, first
1024 taps (23 ms — the pack's 1.2 s room tail is dropped; the engine's
air delays supply the room), raised-cosine tail taper, RMS matching
across slots (target RMS 0.020, peak-limited), int16 quantisation;
the engine pre-converts to float at boot.

## Downloaded for reference, NOT embedded

These free packs were downloaded and analysed while choosing, but are
not included in the firmware because their redistribution terms for
embedding derivatives are not stated as clearly as CC0:

- guitar-on-demand.de free pack (Marshall 1960A speakers, Laney
  Ironheart/Lionheart, Eminence Legend V12, Harley Benton V30;
  48 kHz, 2048-sample trimmed WAVs)
- Shift Line Bass HD IR Pack FREE (Ampeg, Mesa, **Sunn 200s 2×15**,
  EBS, Hartke, TC; 48 kHz, 125 ms/20 ms)

If you want one of those cabinets in the firmware, re-run
`tools/convert_ir.py` pointed at its WAVs (48 kHz files need a
resample to 44.1 kHz first) — and check the pack's licence allows
redistribution in your project.
