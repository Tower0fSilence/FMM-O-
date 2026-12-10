# Release checklist — FMM-O)))

Local prep is done (metadata, site, emu, backup, cheat sheet).
The GitHub repository exists as **Tower0fSilence/FMM-O-** (with dash,
as created on GitHub); all URLs in `fm1.toml` match that name.

## One-time setup

1. The repository **Tower0fSilence/FMM-O-** exists on GitHub (public).
2. Add it as the `origin` remote here and push `master`.
3. In repo Settings → Pages, allow the **gh-pages branch** as the
   publishing source (the site publisher pushes that branch).
4. The release workflow (`.github/workflows/release.yml`) builds and
   attests packages on a version tag via the shared FM-1 builder.

## Per release (version X.Y.Z)

1. `build-host-test.cmd` — host suite + backup round-trip green.
2. Spot-check audio captures / fm1-emu (see `docs/TESTING.md`).
3. Tag the release: `git tag vX.Y.Z && git push origin vX.Y.Z`
   — CI builds `fmm-o-X.Y.Z.fwsc`, the `.bin`, the `.rfm1` and
   `firmware.json`, runs `tests/run_tests.sh`, attests, and publishes
   the GitHub release.
4. Publish the site for the same version (from fm1-base):
   `tools/publish_site.sh <repo>/app X.Y.Z <attested-package>`
   — pushes `index.html`, `install/`, `backup/`, `manual/`, `emu/`,
   `companion/` and `firmware/` to gh-pages, served at
   https://tower0fsilence.github.io/FMM-O-/
5. Verify the live pages: install page flashes the tagged package,
   backup page round-trips settings, emu boots with sound.
6. Announce (Firmware Hub picks up `firmware.json` from the release).

## Local-only equivalents (no repo needed)

- Dev package: `python tools\build_fwsc_windows.py` (Docker) →
  `app/build/fmm-o.fwsc`; test in fm1-emu (`docs/TESTING.md`).
- Release package: the same with `--release X.Y.Z` (identity
  `FM-1_102…`) — CI does this on tags; locally the Windows wrapper
  variant used for 0.1.0 proved the gate passes.
- Browser emulator: `build-web.cmd`, then `serve.cmd`
  (http://localhost:8000/). Same `app/build/emu` the published
  site's `emu/` folder is copied from.
- Site (local preview): `build-web.cmd`, then from fm1-base:
  `python tools/make_site.py <repo>/app <repo>/app/build/fmm-o-X.Y.Z.fwsc X.Y.Z <repo>/app/build/site`
  and serve `app/build/site` statically. Needs a release package
  (step above) — the generator refuses dev identities.

## Chip versions + install interruption safety (verified 2026-12-10)

- **Both FM-1 flash parts**: stock units carry a Puya P25Q80
  (JEDEC `856014`); newer units a UC25HQ80 (`B36014`, same 1 MiB SPI
  NOR). The platform boot accepts exactly these two
  (`device/fm1_flash_ok.h`, `FM1B_FLASH_JEDEC_OK`, used in
  `main_fm1.c`'s boot check); both constants are present in the
  built ELF, and the generated `firmware.json` lists both in
  `hardware.flash`. The update loader and installers
  (`fm1_install.py`, web installer) speak the same protocol to
  either part — one package serves both versions. A firmware that
  only knew the Puya would refuse to update on UC units; ours
  does not.
- **Interrupted installs do not brick**: the running firmware only
  *stages* the update loader (staging area `0xE0000..0xE4FFF`); the
  loader then writes the app region and commits. The boot loader /
  chip update mode is never overwritten by an app install, and the
  web installer *resumes* an interrupted write (`up.resume`) — the
  unit stays in update mode until finished, so: reconnect, press
  Install again. Repeated failed boots fall back through safe mode
  to the chip's own update mode (bootguard in `main_fm1.c`), and
  `fm1_rescue.py` (felucca-bsp tools) recovers a unit that will not
  start at all. Saved settings ride on CRC-checked A/B copies
  (torn write → older valid copy; our settings layer re-validates
  ranges/magic and falls back to defaults). As always: do not pull
  USB/power mid-write if you can avoid it, and keep a backup
  (`backup/` page) before updating across versions.

## Metadata (already in place)

- `app/fm1.toml`: `install` page URL, `screenshot`
  (`docs/img/screen.png`, 240×240 from the host simulator),
  `backup = true` (+ `backup_holds`), `companion = true`.
- `firmware.json` is generated from the toml at build time
  (gitignored): carries install, screenshot and the
  `backup`/`companion` features for firmware hubs.
- Backup format: `APP_BACKUP_MAGIC` "FMOB", version 1
  (`app/app.h`); saved settings = the one `OBJ_SETTINGS` object.
  The site `backup/` page and `fm1_backup.py` read/write it.
