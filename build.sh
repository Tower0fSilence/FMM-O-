#!/bin/sh
# SPDX-License-Identifier: MPL-2.0
# FMM-O))): build through fm1-base (base/ submodule locally, ../fm1-base on this machine).
#   ./build.sh [--release X.Y] [--rfm1] [--web] ...
set -e
cd "$(dirname "$0")"
if [ -d base/tools ]; then
  exec python3 base/tools/build.py app "$@"
else
  exec python3 ../fm1-base/tools/build.py app "$@"
fi
