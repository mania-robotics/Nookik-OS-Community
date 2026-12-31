#!/bin/sh
# SPDX-License-Identifier: MPL-2.0
set -eu
cd "$(dirname "$0")/.."
python3 -B tools/nss/nss.py --check
python3 -B tools/nss/test_nss.py
python3 -B tools/nss/test_plan.py
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT
cp tools/face-data.h "$tmp/assets.h"
python3 tools/import_gate.py
python3 tests/gate45.py
for test in tests/*.cpp; do
  "${CXX:-c++}" -std=c++17 -iquote . -iquote core -iquote "$tmp" "$test" -o "$tmp/test"
  "$tmp/test"
  echo "$test OK"
done
python3 - <<'PY'
from pathlib import Path
import re
for p in Path('.').rglob('*'):
 if not p.is_file() or '.git' in p.parts:continue
 if p.suffix.lower() in {'.pem','.der','.key','.bin','.elf','.map','.wav','.php','.sql','.zip','.p12'} or p.name in {'DeviceTLS.h','WebUI.h','.env'}:raise SystemExit(str(p))
 data=p.read_bytes()
 if p.as_posix() in {'README.md','README.de.md','docs/Nookik-Mini-Installation-DE.pdf'}:
  data=re.sub(rb'https://nookik[.]com/social/forum[.]php(?=\\?\))',b'',data)
 if re.search(rb'-----BEGIN [A-Z ]*PRIVATE KEY|github_pat_[A-Za-z0-9_]{20,}|ghp_[A-Za-z0-9]{30,}|/Us[e]rs/[^/]+/|nookik[.]com/social/',data):raise SystemExit(str(p))
PY
python3 tests/voice.py
python3 -B tests/security44.py
python3 tests/textures.py
