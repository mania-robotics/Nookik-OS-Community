# SPDX-License-Identifier: MPL-2.0
"""Build a non-flashable template from a local, unsigned ESP32 app."""

import hashlib
import re
import sys
from pathlib import Path

src = Path(sys.argv[1])
dest = Path("bundle")
dest.mkdir(exist_ok=True)
data = (src / "MiniFace.ino.bin").read_bytes()
if data[0] != 233 or data[23] != 1 or hashlib.sha256(data[:-32]).digest() != data[-32:]:
    raise ValueError("Invalid app digest")
for pattern, mark in [
    (
        rb"-----BEGIN (?:PRIVATE) KEY-----\n[A-Za-z0-9+/=\n]+-----END PRIVATE KEY-----\n",
        b"NK_KEY_11",
    ),
    (rb"-----BEGIN CERTIFICATE-----\n[A-Za-z0-9+/=\n]+-----END CERTIFICATE-----\n", b"NK_CRT_11"),
    (rb"TLS  [0-9A-F ]{23}", b"NK_TLS_11"),
]:
    matches = list(re.finditer(pattern + b"(?=\x00)", data))
    if len(matches) != 1:
        raise ValueError("Unexpected TLS layout")
    m = matches[0]
    data = data[: m.start()] + mark.ljust(len(m[0]), b"~") + data[m.end() :]
if re.search(rb"PRIVATE KEY-----\n[A-Za-z0-9+/]{20}", data):
    raise ValueError("Unexpected key")
data = re.sub(rb"/Us[e]rs/[^/\x00]+/", lambda m: m[0][:7] + b"x" * (len(m[0]) - 8) + b"/", data)
(dest / "app.tpl").write_bytes(data[:-32] + bytes(32))
for name in ["MiniFace.ino.bootloader.bin", "MiniFace.ino.partitions.bin", "boot_app0.bin"]:
    (dest / name).write_bytes((src / name).read_bytes())
