# SPDX-License-Identifier: MPL-2.0
"""Exercise the shared installer with a synthetic template, never a serial port."""

import hashlib
import os
import platform
import shutil
import subprocess
import sys
import tempfile
from pathlib import Path

src = Path(__file__).resolve().parent
arch = {"x86_64": "amd64", "amd64": "amd64", "aarch64": "arm64", "arm64": "arm64"}
target = (
    {"win32": "windows", "linux": "linux"}[sys.platform] + "-" + arch[platform.machine().lower()]
)


def sha(data):
    return hashlib.sha256(data).hexdigest()


def digest(root):
    rows = []
    for path in root.rglob("*"):
        if path.is_symlink():
            if not path.resolve(strict=True).is_relative_to(root):
                raise ValueError(path)
            row = "L" + sha(path.readlink().as_posix().encode())
        elif path.is_file():
            row = "F" + sha(path.read_bytes())
        else:
            continue
        rows.append(row + " " + path.relative_to(root).as_posix() + chr(0))
    return sha("".join(sorted(rows)).encode())


def run(*args, **kw):
    subprocess.run(args, check=True, timeout=300, **kw)


with tempfile.TemporaryDirectory() as work:
    wd = Path(work)
    for p in (src.parent / "standalone").iterdir():
        if p.suffix in {".go", ".sum", ".mod", ".css", ".js", ".html"}:
            shutil.copyfile(p, wd / p.name)
    for p in src.glob("*.go"):
        shutil.copyfile(p, wd / p.name)
    bundle = wd / "bundle"
    bundle.mkdir()
    payload = bytearray(2096)
    payload[23] = payload[1] = 1
    payload[28:32] = (2016).to_bytes(4, "little")
    for start, tag, length in [
        (32, b"NK_KEY_11", 400),
        (520, b"NK_CRT_11", 1024),
        (1600, b"NK_TLS_11", 28),
    ]:
        payload[start : start + length] = tag.ljust(length, b"~")
    (bundle / "app.tpl").write_bytes(payload)
    for n in ("MiniFace.ino.bootloader.bin", "MiniFace.ino.partitions.bin", "boot_app0.bin"):
        (bundle / n).write_bytes(b"fixture")
    run("go", "test", "-count=1", "-v", ".", cwd=wd)
    usb = wd / "usb"
    run(
        sys.executable,
        src / "runtime.py",
        os.getenv("NOOKIK_CACHE", str(wd / "cache")),
        usb,
        target,
    )
    # Installer 1.2.1 distribution policy, before executing the shared helper.
    for path in usb.rglob("*"):
        name = path.name.lower()
        if name.startswith(("vcruntime", "msvcp140")) and name.endswith(".dll"):
            raise RuntimeError("Microsoft runtime must be installed separately")
        if target.startswith("linux") and name.startswith("_dbm.") and name.endswith(".so"):
            raise RuntimeError("Unexpected database extension")
    if not (usb / "packages" / "esptool" / "__init__.py").is_file():
        raise RuntimeError("Missing esptool source")
    expected = digest(usb)
    print("Runtime SHA256", expected, flush=True)
    reference = {
        "linux-amd64": "25f83092f6d00bc17043e9f9e731191227f60c24f791d819d51b163b7a1e6877",
        "linux-arm64": "38fd3a2eb2a64e2317279a08ae729ea3a9e8f5fab361b883c537413d508ff396",
        "windows-amd64": "3e0801f5a112fc4db5ae66173843753f2163d0a109d7619f4fe9caa450b9b1df",
    }
    if expected != reference[target]:
        raise RuntimeError("Runtime differs from packaged USB helper")
    exe = wd / ("Nookik.exe" if os.name == "nt" else "Nookik")
    run(
        "go",
        "build",
        "-trimpath",
        "-buildvcs=false",
        "-ldflags",
        "-s -w -X main.edition=Fixture -X main.toolHash=" + expected,
        "-o",
        exe,
        ".",
        cwd=wd,
    )
    run(exe, "--check", cwd=wd)
    if digest(usb) != expected:
        raise RuntimeError("Helper wrote into the installation directory")
    (usb / "unexpected").write_bytes(b"fixture")
    if subprocess.run([exe, "--check"], cwd=wd, capture_output=True, timeout=60).returncode == 0:
        raise RuntimeError("Unexpected file accepted")
    print(target, "runtime, template and integrity checks passed")
