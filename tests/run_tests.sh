#!/bin/sh
# SPDX-License-Identifier: MPL-2.0
# FMM-O))): smoke checks on the built package (the release workflow's test step).
set -e
python3 - <<'PY'
import pathlib
pkg = pathlib.Path("app/build/fmm-o.fwsc")
assert pkg.is_file(), "app/build/fmm-o.fwsc missing (build first)"
data = pkg.read_bytes()
prod = "".join(
    chr((data[i * 48 + 47] - i - 1) & 0xFF)
    for i in range(20)
    if data[i * 48 + 47] != 0x7D
)
assert prod.startswith("FM-1_102"), prod
assert len(data) > 100000, len(data)
print("ok fmm-o.fwsc identity", prod, len(data), "bytes")
PY
