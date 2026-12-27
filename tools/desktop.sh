#!/bin/sh
# SPDX-License-Identifier: MPL-2.0
set -eu
cd "$(dirname "$0")/.."
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT
python3 tools/face.py "$tmp"
"${CXX:-c++}" -std=c++17 -Icore -I"$tmp" ports/desktop/main.cpp -o "$tmp/desktop"
"$tmp/desktop" "$@"
