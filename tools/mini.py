# SPDX-License-Identifier: MPL-2.0
"""Interactive Mini M02 installer for Windows, Linux and macOS."""

import argparse
import getpass
import os
import re
import shutil
import subprocess
import sys
import tempfile
from pathlib import Path

from pyrage import passphrase

ROOT = Path(__file__).resolve().parents[1]
FQBN = "esp32:esp32:esp32s3:PSRAM=opi,CDCOnBoot=cdc,FlashSize=16M,PartitionScheme=custom"
PARTS = [
    ("0x0", "MiniFace.ino.bootloader.bin"),
    ("0x8000", "MiniFace.ino.partitions.bin"),
    ("0xe000", "boot_app0.bin"),
    ("0x10000", "MiniFace.ino.bin"),
]
SIZE = 16 * 1024 * 1024


def require(test, reason):
    if not test:
        raise SystemExit(reason)


def run(*args, read=False, **kw):
    return subprocess.run(
        list(map(str, args)),
        check=True,
        stdout=subprocess.PIPE if read else None,
        text=True,
        errors="replace",
        **kw,
    ).stdout


def save_verified(data, target, pw):
    require(len(data) == SIZE, "Backup size mismatch")
    with target.open("xb") as file:
        file.write(passphrase.encrypt(data, pw))
    require(passphrase.decrypt(target.read_bytes(), pw) == data, "Backup verification failed")


def prepare(folder, private=False):
    script = (
        ROOT.parent / "Nookik-Social-Private" / "prepare.py"
        if private
        else ROOT / "tools" / "prepare.py"
    )
    require(script.is_file(), "Private extension unavailable")
    run(
        sys.executable,
        "-B",
        "-X",
        "utf8",
        script,
        folder / "MiniFace",
        env=dict(os.environ, PYTHONUTF8="1", PYTHONDONTWRITEBYTECODE="1"),
    )
    for name in ("DeviceTLS.h", "WebUI.h", "Policy44.h"):
        require((folder / "MiniFace" / name).is_file(), name + " missing")


def main():
    os.umask(0o077)
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("action", choices=["check", "test", "build", "install", "unpack"])
    parser.add_argument("--port")
    parser.add_argument("--private", action="store_true")
    parser.add_argument("--file", type=Path)
    opt = parser.parse_args()
    require(sys.version_info >= (3, 10), "Python 3.10+ required")
    if opt.action == "unpack":
        require(opt.file and opt.file.is_file(), "--file <backup.bin.age>")
        data = passphrase.decrypt(opt.file.read_bytes(), getpass.getpass("Passwort: "))
        require(len(data) == SIZE, "Incorrect backup size")
        with opt.file.with_suffix("").open("xb") as stream:
            stream.write(data)
        print("Unencrypted copy created. Keep private.")
        return
    check_ssl()
    if opt.action == "test":
        with tempfile.TemporaryDirectory() as d:
            folder = Path(d)
            prepare(folder, opt.private)
            save_verified(bytes(SIZE), folder / "test.age", "disposable test only")
        print("Preparation and encrypted round-trip OK")
        return
    cli = check_tools()
    if opt.action == "check":
        run(cli, "board", "list")
        return
    if opt.action == "build":
        folder = Path(tempfile.mkdtemp(prefix="nk44-"))
        print("Private build:", folder, flush=True)
        prepare(folder, opt.private)
        run(
            cli,
            "compile",
            "--build-property",
            "compiler.cpp.extra_flags=-DUPDATE_SIGN",
            "--fqbn",
            FQBN,
            "--build-path",
            folder / "build",
            folder / "MiniFace",
        )
        return

    def password():
        pw = getpass.getpass("Backup password (12+): ")
        require(
            len(pw) >= 12 and pw == getpass.getpass("Repeat password: "),
            "Password mismatch or too short",
        )
        return pw

    def confirm(target):
        print("Verified backup:", target)
        return input("Replace firmware? Type INSTALL: ") == "INSTALL"

    require(
        input("Waveshare ESP32-S3-Touch-AMOLED-1.75 Standard? Type M02: ") == "M02", "Cancelled"
    )
    install(cli, opt.port, opt.private, password, confirm, print)


def check_ssl():
    require(shutil.which("openssl"), "OpenSSL 3 missing from PATH")
    require("OpenSSL 3" in run("openssl", "version", read=True), "OpenSSL 3 required")


def check_tools():
    check_ssl()
    cli = os.environ.get("ARDUINO_CLI", "arduino-cli")
    require(shutil.which(cli), "Add arduino-cli to PATH")
    require(
        re.search(r"esp32:esp32\s+3\.3\.12\b", run(cli, "core", "list", read=True)),
        "Install esp32:esp32@3.3.12",
    )
    require(
        re.search(r"GFX Library for Arduino\s+1\.6\.4\b", run(cli, "lib", "list", read=True)),
        "Install Waveshare GFX 1.6.4",
    )
    return cli


PORT = r"COM[1-9][0-9]*|/dev/(ttyACM|ttyUSB)[0-9]+|/dev/cu\.usb(modem|serial)[A-Za-z0-9_.-]*"


def install(cli, port, private, password, confirm, progress):
    require(port and re.fullmatch(PORT, port), "Specify --port")
    progress("probe")
    base = {
        "win32": Path.home() / "AppData/Local/Arduino15",
        "darwin": Path.home() / "Library/Arduino15",
    }.get(sys.platform, Path.home() / ".arduino15")
    tool = (
        Path(os.environ.get("ARDUINO_DIRECTORIES_DATA", base))
        / "packages/esp32/tools/esptool_py/5.3.1"
        / ("esptool.exe" if os.name == "nt" else "esptool")
    )
    require(tool.is_file(), "Missing esptool 5.3.1 in Arduino15")

    def esp(*args, **kw):
        return run(tool, "--chip", "esp32s3", "--port", port, *args, **kw)

    def identity():
        info = esp("flash-id", read=True)
        require(re.search(r"flash size:\s*16MB", info, re.I), "16 MB not confirmed")
        mac = re.search(r"MAC:\s*([0-9a-f]{2}(?::[0-9a-f]{2}){5})\b", info, re.I)
        require(mac, "Device ID missing")
        return mac[1].lower()

    device = identity()
    progress("compile")
    with tempfile.TemporaryDirectory(prefix="nk44-") as d:
        folder = Path(d)
        prepare(folder, private)
        build = folder / "build"
        run(
            cli,
            "compile",
            "--build-property",
            "compiler.cpp.extra_flags=-DUPDATE_SIGN",
            "--fqbn",
            FQBN,
            "--build-path",
            build,
            folder / "MiniFace",
        )
        for _, name in PARTS:
            require((build / name).stat().st_size > 0, "Incomplete build")
        progress("backup")
        require(identity() == device, "Device changed")
        backup = folder / "backup.bin"
        esp("read-flash", "0", hex(SIZE), backup)
        pw = password()
        target = Path(tempfile.mkdtemp(prefix="Nookik-", dir=Path.home())) / "backup.bin.age"
        save_verified(backup.read_bytes(), target, pw)
        del pw
        require(confirm(target), "Cancelled")
        progress("write")
        require(identity() == device, "Device changed")
        esp(
            "write-flash",
            "--flash-mode",
            "dio",
            "--flash-freq",
            "80m",
            "--flash-size",
            "16MB",
            *[x for off, n in PARTS for x in (off, build / n)],
        )
        progress("verify")
        esp(
            "verify-flash",
            "--flash-mode",
            "dio",
            "--flash-freq",
            "80m",
            "--flash-size",
            "16MB",
            *[x for off, n in PARTS for x in (off, build / n)],
        )
        progress("done")


if __name__ == "__main__":
    main()
