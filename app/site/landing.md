# FMM-O)))

FMM-O))) is an always-on drone instrument for the M-VAVE FM-1: an ultra-low
chord stack driven into a saturated, sagging amp, with slow tremolo and room
feedback — a pocket recreation of the Sunn O))) sound world. It boots silent; the
first key starts the drone, and keys and knobs then move the root, the voicing and the amp.

![The FMM-O))) screen](manual/img/screen-ready.png "FMM-O))) on the FM-1's screen")

This is version {{VERSION}}. You install it at your own risk, and the installer can put M-VAVE's own firmware back.

- [Try it in the browser](emu/). Play it right here, with sound. It runs the same code as the FM-1, so you don't
  need one.
- [Install](install/) it from Chrome or Edge, with the FM-1 connected by USB.
- [Back up](backup/) your saved settings over USB (and restore them later).
- The [Manual](manual/) explains the screen, the controls, saving and MIDI.
- [Download {{PKG}}](firmware/{{PKG}}) to use the command-line installer: `python3 tools/fm1_install.py {{PKG}}`.
- The [Source](https://github.com/Tower0fSilence/FMM-O-) is under MPL-2.0. It's built on fm1-base and
  felucca-bsp, which come from Felucca by Leo Kuroshita, Hügelton Instruments.

M-VAVE and FM-1 are trademarks of their owners. FMM-O))) is not affiliated with
M-VAVE, Hügelton, or Sunn O))).
