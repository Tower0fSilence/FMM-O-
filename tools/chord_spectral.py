#!/usr/bin/env python3
"""Spectral audit of the 9 chord presets.

Reads steady-state captures (one wav per chord timbre, captured with the
host simulator via ct_<name>.txt scenarios: PRESET turn, solo muted),
computes 9-band normalized spectra (20 Hz-12 kHz, log edges) over the
steady window, and prints the pairwise cosine-distance matrix summary.
Distance = (1 - cosine similarity) x 100%; target >= 30% per pair.

Usage: python tools/chord_spectral.py [WAV_DIR] [PREFIX]
  WAV_DIR   directory holding ct_<prefix><name>.wav (default: app/build/host)
  PREFIX    filename prefix before timbre name (default: ct_sp_)
Timbre names: egtr ebass pad sunngtr fuzz sho org black life
"""
import math
import pathlib
import struct
import sys
import wave

EDGES = [20, 50, 100, 200, 400, 800, 1600, 3200, 6400, 12000]
NAMES = ['egtr', 'ebass', 'pad', 'sunngtr', 'fuzz', 'sho', 'org', 'black', 'life']


def load(p):
    w = wave.open(str(p))
    sr, n, ch = w.getframerate(), w.getnframes(), w.getnchannels()
    vals = struct.unpack('<%dh' % (n * ch), w.readframes(n))
    w.close()
    return [(vals[ch * i] + vals[ch * i + ch - 1]) * 0.5 / 32768 for i in range(n)], sr


def spec9(x, sr, a, b):
    seg = x[int(a * sr):int(b * sr)]
    n = len(seg)
    seg = [v * (0.5 - 0.5 * math.cos(2 * math.pi * i / n)) for i, v in enumerate(seg)]
    pw = {}
    f = 15.0
    while f < 12000:
        re = im = 0.0
        w = 2 * math.pi * f / sr
        for i, v in enumerate(seg):
            re += v * math.cos(w * i)
            im -= v * math.sin(w * i)
        pw[f] = re * re + im * im
        f *= 1.05
    bands = [0.0] * 9
    for fq, v in pw.items():
        for k in range(9):
            if EDGES[k] <= fq < EDGES[k + 1]:
                bands[k] += v
                break
    s = sum(bands)
    return [v / s for v in bands]


def main():
    repo = pathlib.Path(__file__).resolve().parent.parent
    wav_dir = pathlib.Path(sys.argv[1]) if len(sys.argv) > 1 else repo / 'app' / 'build' / 'host'
    prefix = sys.argv[2] if len(sys.argv) > 2 else 'ct_sp_'
    specs = {}
    for nm in NAMES:
        x, sr = load(wav_dir / f'{prefix}{nm}.wav')
        specs[nm] = spec9(x, sr, 0.9, 1.7)
        print(f'{nm:8s}', ' '.join(f'{v:.3f}' for v in specs[nm]))

    def cosdist(a, b):
        num = sum(x * y for x, y in zip(a, b))
        den = math.sqrt(sum(x * x for x in a) * sum(y * y for y in b))
        return (1 - num / den) * 100

    pairs = []
    for i in range(len(NAMES)):
        for j in range(i + 1, len(NAMES)):
            pairs.append((cosdist(specs[NAMES[i]], specs[NAMES[j]]), NAMES[i], NAMES[j]))
    pairs.sort()
    print('closest pairs:')
    for d, a, b in pairs[:14]:
        print(f' {a:8s} vs {b:8s} {d:5.1f}%')
    ok = sum(1 for d, _, _ in pairs if d >= 30)
    print(f'min {pairs[0][0]:.1f}% median {pairs[len(pairs) // 2][0]:.1f}% pairs>=30%: {ok}/36')


if __name__ == '__main__':
    main()
