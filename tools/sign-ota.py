# SPDX-License-Identifier: MPL-2.0
"""Sign a local M02 app for Arduino ESP32 3.3.12. Inputs stay on this machine."""

import os
import subprocess
import sys
import tempfile
from pathlib import Path

os.umask(0o077)
if len(sys.argv) != 4:
    sys.exit("sign-ota.py APP.bin KEY.pem PUBLIC.pub")
app, private, public = map(Path, sys.argv[1:])
if os.name != "nt" and private.stat().st_mode & 0o077:
    sys.exit("Restrict private key permissions first")
data = app.read_bytes()
if not data.startswith(b"\xe9") or len(data) < 1024 or len(data) + 512 > 0x700000:
    sys.exit("Expected a single application image")
pub = subprocess.check_output(["openssl", "pkey", "-pubin", "-in", public, "-outform", "DER"])
if (
    len(pub) != 91
    or not pub.startswith(bytes.fromhex("3059301306072a8648ce3d020106082a8648ce3d030107034200"))
    or pub not in data
):
    sys.exit("Missing matching P-256 update key in application")
sig = subprocess.check_output(["openssl", "dgst", "-sha256", "-sign", private], input=data)
with tempfile.TemporaryDirectory() as d:
    path = Path(d) / "sig"
    path.write_bytes(sig)
    subprocess.run(
        ["openssl", "dgst", "-sha256", "-verify", public, "-signature", path],
        input=data,
        check=True,
    )
out = app.with_suffix(".signed.bin")
with out.open("xb") as stream:
    stream.write(data + sig.ljust(512, b"\0"))
print(out)
