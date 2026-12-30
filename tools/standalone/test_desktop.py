# SPDX-License-Identifier: MPL-2.0
"""Run the standalone Go tests with inert fixture data and no USB access."""

import shutil
import subprocess
import sys
import tempfile
from pathlib import Path

with tempfile.TemporaryDirectory() as work:
    dest = Path(work)
    for source in Path(__file__).resolve().parent.iterdir():
        if source.suffix in {".go", ".sum", ".mod", ".css", ".js", ".html"}:
            shutil.copyfile(source, dest / source.name)
    bundle = dest / "bundle"
    bundle.mkdir()
    # Synthetic test storage only. No ESP boot header, firmware or keys.
    payload = bytearray(2096)
    payload[23] = 1
    for start, tag, length in [
        (32, b"NK_KEY_11", 400),
        (520, b"NK_CRT_11", 1024),
        (1600, b"NK_TLS_11", 28),
    ]:
        payload[start : start + length] = tag.ljust(length, b"~")
    payload[1] = 1
    payload[28:32] = (2016).to_bytes(4, "little")
    (bundle / "app.tpl").write_bytes(payload)
    for name in ("MiniFace.ino.bootloader.bin", "MiniFace.ino.partitions.bin", "boot_app0.bin"):
        (bundle / name).write_bytes(b"fixture")
    for args in (["mod", "download"], ["mod", "verify"], ["test", "-count=1", "-v", "."]):
        subprocess.run(["go", *args], cwd=dest, check=True)

# The existing standalone workflow also checks the portable successor on its native OS.
if sys.platform in ("win32", "linux"):
    script = Path(__file__).resolve().parents[1] / "portable12" / "test_native.py"
    if script.is_file():
        subprocess.run([sys.executable, script], check=True)
