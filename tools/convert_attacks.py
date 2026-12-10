#!/usr/bin/env python3
"""Extract pitch-tracked attack-transient slices from CC0 recordings.

The synth noise bursts that used to stand in for instrument attacks are
replaced by real recorded transients (pick click, bow catch, tongue
articulation, pizzicato/harp pluck), pitch-tracked to the target note by
the engine (see app/engine/drone.c, atkplay). Sources (all CC0 1.0 /
public domain, see docs/SAMPLE_SOURCES.md for URLs and provenance):

  pick      cluesurf/wavebase (public domain) electric guitar, Stratocaster,
            E3 single picked note  (base/guitar/stratocaster/string-4-E-as-E3.wav)
  bass      cluesurf/wavebase electric bass, E2 single plucked note
            (base/bass/string-2-E-as-E2.wav)
  bow       VSCO 2 CE (CC0) cello section spiccato C3
            (Strings/Cello Section/spic/spic_C3_v1_RR1.wav)
  reed_mid  VSCO 2 CE clarinet staccato D3 (tongue-attack proxy for BAR.SAX)
            (Woodwinds/Clarinet/stac/DCClar_stac_D3_v1_rr1_sum.wav)
  reed_lo   VSCO 2 CE bassoon staccato C3
            (Woodwinds/Bassoon/stac/PSBassoon_C3_v2_rr1.wav)
  harp      VSCO 2 CE harp E3 (pluck proxy for SITAR)
            (Strings/Harp/KSHarp_E3_mf.wav)

Pipeline (deterministic, stdlib only): mono mixdown -> decimate to
11025 Hz (3x cascaded 4-tap moving average, as tools/convert_samples.py)
-> onset find (first 5 ms window over 15% of peak window RMS, backed up
10 ms) -> fixed-length slice -> raised-cosine fade-out over the last 12%
-> peak-normalise -> int16 tables in app/engine/attack_sample_data.h.

Usage: python tools/convert_attacks.py [SRC_DIR]
SRC_DIR holds the six source wavs under the staging names below
(default: ../irpacks/atk next to the repo).
"""
import itertools
import math
import pathlib
import struct
import sys
import wave

DST_SR = 11025
TARGET_PEAK = 0.90

# (key, staging filename, root MIDI, slice seconds, source description)
FAMILIES = [
    ("pick", "pick_e3.wav", 52, 0.30,
     "cluesurf/wavebase Stratocaster electric guitar E3 picked note (public domain)"),
    ("bass", "bass_e2.wav", 40, 0.30,
     "cluesurf/wavebase electric bass E2 plucked note (public domain)"),
    ("bow", "cello_spic_c3.wav", 48, 0.30,
     "VSCO 2 CE cello section spiccato C3 (CC0 1.0)"),
    ("reed_mid", "clarinet_stac_d3.wav", 50, 0.20,
     "VSCO 2 CE clarinet staccato D3, tongue proxy for BAR.SAX (CC0 1.0)"),
    ("reed_lo", "bassoon_stac_c3.wav", 48, 0.30,
     "VSCO 2 CE bassoon staccato C3 (CC0 1.0)"),
    ("harp", "harp_e3.wav", 52, 0.30,
     "VSCO 2 CE harp E3, pluck proxy for SITAR (CC0 1.0)"),
]


def read_wav(p: pathlib.Path):
    """Any sample rate / channel count / 8-32 bit PCM -> mono float at source SR."""
    with wave.open(str(p), "rb") as w:
        sr, ch, sw, n = w.getframerate(), w.getnchannels(), w.getsampwidth(), w.getnframes()
        raw = w.readframes(n)
    if sw == 1:
        vals = [(b - 128) / 128.0 for b in raw]
    elif sw == 2:
        vals = [v / 32768.0 for v in struct.unpack("<%dh" % (len(raw) // 2), raw)]
    elif sw == 3:
        vals = [int.from_bytes(raw[i:i + 3], "little", signed=True) / 8388608.0
                for i in range(0, len(raw) - 2, 3)]
    elif sw == 4:
        vals = [v / 2147483648.0 for v in struct.unpack("<%di" % (len(raw) // 4), raw)]
    else:
        raise SystemExit(f"{p}: unsupported sample width {sw}")
    if ch > 1:
        vals = [sum(vals[i:i + ch]) / ch for i in range(0, len(vals) - ch + 1, ch)]
    return vals, sr


def boxcar(x, n):
    if n == 1:
        return x
    c = [0.0]
    c.extend(itertools.accumulate(x))
    half = n // 2
    out = []
    for i in range(len(x)):
        lo = max(0, i - half)
        hi = min(len(x), lo + n)
        lo = hi - n
        if lo < 0:
            lo = 0
            hi = min(len(x), n)
        out.append((c[hi] - c[lo]) / n)
    return out


def to_11025(x, sr):
    """Decimate to 11025 Hz: boxcar smoothing + linear-interp resample."""
    if sr == DST_SR:
        return x
    if sr % DST_SR == 0:
        decim = sr // DST_SR
        for _ in range(3):
            x = boxcar(x, decim)
        return x[decim // 2::decim]
    # generic ratio: smooth with a kernel ~ one output sample, then resample
    kern = max(1, round(sr / DST_SR))
    x = boxcar(boxcar(x, kern), kern)
    step = sr / DST_SR
    out = []
    pos = 0.0
    while int(pos) + 1 < len(x):
        i = int(pos)
        frac = pos - i
        out.append(x[i] * (1.0 - frac) + x[i + 1] * frac)
        pos += step
    return out


def find_onset(x, sr):
    win = max(8, sr // 200)          # 5 ms windows
    nw = len(x) // win
    rms = []
    for w in range(nw):
        seg = x[w * win:(w + 1) * win]
        rms.append(math.sqrt(sum(v * v for v in seg) / len(seg)))
    peak = max(rms)
    if peak <= 0:
        raise SystemExit("silent source")
    for i, r in enumerate(rms):
        if r > 0.15 * peak:
            return max(0, i * win - sr // 100)   # back up 10 ms for the pre-attack
    raise SystemExit("no onset found")


def slice_family(x, sr, seconds):
    start = find_onset(x, sr)
    want = int(seconds * sr)
    seg = x[start:start + want]
    if len(seg) < sr // 10:
        raise SystemExit(f"slice too short ({len(seg)} samples)")
    # raised-cosine fade-out over the last 12% (click-free end into the sustain)
    fade = max(1, int(len(seg) * 0.12))
    for i in range(fade):
        t = i / fade
        seg[len(seg) - fade + i] *= 0.5 + 0.5 * math.cos(math.pi * t)
    peak = max(abs(v) for v in seg)
    if peak < 0.005:
        raise SystemExit(f"slice peak too low ({peak:.4f})")
    g = TARGET_PEAK / peak
    seg = [max(-1.0, min(1.0, v * g)) for v in seg]
    return seg, start


def main():
    repo = pathlib.Path(__file__).resolve().parent.parent
    src_dir = pathlib.Path(sys.argv[1]).resolve() if len(sys.argv) > 1 else \
        repo.parent / "irpacks" / "atk"
    lines = [
        "/* Generated by tools/convert_attacks.py -- do not edit by hand.",
        " * Real recorded attack transients (CC0 1.0 / public domain),",
        " * pitch-tracked by the engine at each retarget. Sources:",
        " *  - cluesurf/wavebase electric guitar/bass single notes (public domain)",
        " *  - VSCO 2 CE (sgossner/VSCO-2-CE) cello spiccato, bassoon/clarinet",
        " *    staccato, harp (CC0 1.0). See docs/SAMPLE_SOURCES.md.",
        " * Processed: mono mixdown, decimated to 11025 Hz, onset slice,",
        " * faded tail, peak-normalised, int16. */",
        "#pragma once",
        "#include <stdint.h>",
        "",
        f"#define ATK_SAMPLE_SR {DST_SR}.0f",
        f"#define ATK_NFAM {len(FAMILIES)}",
    ]
    for idx, (key, fname, root, secs, desc) in enumerate(FAMILIES):
        lines.append(f"#define ATK_FAM_{key.upper()} {idx}")
    inits = []
    for key, fname, root, secs, desc in FAMILIES:
        src = src_dir / fname
        if not src.exists():
            raise SystemExit(f"missing {src}\nDownload the CC0 sources listed in "
                             f"docs/SAMPLE_SOURCES.md and stage them under these names.")
        x, sr = read_wav(src)
        x = to_11025(x, sr)
        seg, start = slice_family(x, DST_SR, secs)
        q = [max(-32768, min(32767, round(v * 32767))) for v in seg]
        rms = math.sqrt(sum(v * v for v in seg) / len(seg))
        print(f"{key:9s} src {fname} onset@{start/DST_SR:.3f}s slice {len(seg)} samples "
              f"({len(seg)/DST_SR:.2f}s @ {DST_SR} Hz) root MIDI {root} rms={rms:.4f}")
        lines.append("")
        lines.append(f"#define ATK_{key.upper()}_LEN {len(seg)}u")
        lines.append(f"#define ATK_{key.upper()}_ROOT {root}.0f    /* {desc} */")
        lines.append(f"static const int16_t atk_{key}_data[ATK_{key.upper()}_LEN] = {{")
        for row in range(0, len(q), 16):
            lines.append("    " + ", ".join(str(v) for v in q[row:row + 16]) + ",")
        lines.append("};")
    out = repo / "app" / "engine" / "attack_sample_data.h"
    out.write_text("\n".join(lines) + "\n", encoding="utf-8")
    print("wrote", out, out.stat().st_size, "bytes")


if __name__ == "__main__":
    main()
