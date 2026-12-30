# SPDX-License-Identifier: MPL-2.0
"""Build standalone archives in a temporary copy of this module."""

import hashlib
import json
import os
import plistlib
import subprocess
import sys
import tarfile
import tempfile
import zipfile
from pathlib import Path


def run(*a, **kw):
    subprocess.run(a, check=True, **kw)


cache, out = map(lambda x: Path(x).resolve(), sys.argv[1:3])
edition = sys.argv[3]
assert edition in ["OS", "Private"]
out.mkdir(parents=True, exist_ok=True)
run("go", "test", "-count=1", ".")


def goenv(k):
    return Path(subprocess.check_output(["go", "env", k], text=True).strip())


modules = goenv("GOMODCACHE")
licenses = [goenv("GOROOT") / "LICENSE"]
for item in subprocess.check_output(["go", "list", "-m", "all"], text=True).splitlines()[1:]:
    path = modules / item.replace(" ", "@") / "LICENSE"
    if path.exists():
        licenses.append(path)
for file, expected in json.loads(Path("tools.json").read_text()).items():
    archive = cache / file
    if hashlib.sha256(archive.read_bytes()).hexdigest() != expected:
        raise ValueError("Unexpected helper archive digest")
    platform = file.split("5.3.1-")[1].split(".")[0]
    system, arch = platform.split("-")
    target = {"macos": "darwin"}.get(system, system)
    arch = {"aarch64": "arm64"}.get(arch, arch)
    suffix = ".exe" if system == "windows" else ""
    name = "Nookik-" + edition + "-4.4.4-Installer-1.1.4-" + platform
    with tempfile.TemporaryDirectory() as tmp:
        base = Path(tmp) / name
        base.mkdir()
        if edition == "OS":
            source = cache / "Nookik-OS-source.zip"
            with zipfile.ZipFile(source) as src:
                if src.read("VERSION").strip() != b"4.4.4":
                    raise ValueError("Unexpected OS source version")
                for local in Path(".").iterdir():
                    if local.is_file() and local.suffix in {
                        ".go",
                        ".mod",
                        ".sum",
                        ".html",
                        ".js",
                        ".css",
                        ".py",
                        ".json",
                        ".txt",
                    }:
                        if local.read_bytes() != src.read("tools/standalone/" + local.name):
                            raise ValueError("Source mismatch: " + local.name)
                for notice in ("LICENSE", "THIRD_PARTY_NOTICES.md"):
                    (base / notice).write_bytes(src.read(notice))
                src.getinfo("MiniFace/MiniFace.ino")
            sdist = cache / "esptool-5.3.1.tar.gz"
            if (
                hashlib.sha256(sdist.read_bytes()).hexdigest()
                != "125781f36e6a2d08c484524a45f340694675368b5eeead9d0cb21b2034a91d98"
            ):
                raise ValueError("Incorrect esptool source digest")
            for item in (source, sdist):
                (base / item.name).write_bytes(item.read_bytes())
        bindir = base
        if system == "macos":
            app = base / ("Nookik " + edition + ".app")
            bindir = app / "Contents/MacOS"
            bindir.mkdir(parents=True)
            (app / "Contents/Info.plist").write_bytes(
                plistlib.dumps(
                    dict(
                        CFBundleName="Nookik " + edition,
                        CFBundleIdentifier="com.nookik.install." + edition.lower(),
                        CFBundleVersion="1.1.4",
                        CFBundleShortVersionString="1.1.4",
                        CFBundleExecutable="Nookik",
                        CFBundlePackageType="APPL",
                        LSMinimumSystemVersion="13.0",
                    )
                )
            )
        helper = bindir / ("esptool" + suffix)
        for part, dst in [
            (helper.name, helper),
            ("LICENSE", base / "esptool-LICENSE.txt"),
            ("README.md", base / "esptool-README.md"),
        ]:
            key = "esptool-" + platform + "/" + part
            if suffix:
                with zipfile.ZipFile(archive) as z:
                    content = z.read(key)
            else:
                with tarfile.open(archive) as z:
                    content = z.extractfile(key).read()
            dst.write_bytes(content)
        helper.chmod(0o755)
        digest = hashlib.sha256(helper.read_bytes()).hexdigest()
        exe = bindir / ("Nookik" + suffix)
        run(
            "go",
            "build",
            "-trimpath",
            "-buildvcs=false",
            "-ldflags",
            f"-s -w -X main.edition={edition} -X main.toolHash={digest}",
            "-o",
            exe,
            ".",
            env=dict(os.environ, GOARCH=arch, GOOS=target, CGO_ENABLED="0"),
        )
        if system == "macos" and sys.platform == "darwin":
            run("codesign", "--force", "--sign", "-", app)
            run("codesign", "--verify", "--strict", app)
            assert hashlib.sha256(helper.read_bytes()).hexdigest() == digest
            if arch == "arm64" and os.uname().machine == "arm64":
                run(exe, "--check")
        (base / "START.txt").write_text(
            "Nookik "
            + edition
            + " · Installer 1.1.4 · Mini M02 · Firmware 4.4.4\n"
            + Path("START.txt").read_text()
        )
        if edition == "OS":
            with (base / "START.txt").open("a", encoding="utf-8") as notice:
                notice.write(
                    "\nNookik OS · MPL 2.0 · Lizenz in LICENSE. Quellcode und Bauanleitung in Nookik-OS-source.zip unter docs/STANDALONE.md. esptool-Quellen in esptool-5.3.1.tar.gz. Nur interne Prüfung. Keine externe Binärfreigabe.\n"
                )
        (base / "LICENSES.txt").write_text(
            "\n\n".join(p.parent.name + "\n" + p.read_text() for p in licenses)
            + "\n\nEspressif esptool 5.3.1 · "
            + file
            + "\nhttps://github.com/espressif/esptool/tree/v5.3.1\n"
        )
        if system == "linux":
            with tarfile.open(out / (name + ".tar.gz"), "w:gz") as z:
                z.add(base, arcname=name)
        else:
            with zipfile.ZipFile(out / (name + ".zip"), "w", zipfile.ZIP_DEFLATED) as z:
                for p in base.rglob("*"):
                    if p.is_file():
                        z.write(p, p.relative_to(base.parent))
        print(name, flush=True)
