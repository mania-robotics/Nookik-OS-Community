# SPDX-License-Identifier: MPL-2.0
"""Build a local review tree from the index. Never push or change the source."""

import hashlib
import shutil
import subprocess
import sys
import tempfile
import urllib.request
from pathlib import Path

root = Path(__file__).resolve().parents[1]
dest = Path(tempfile.mkdtemp(prefix="nookik-review-"))
subprocess.run(
    ["git", "checkout-index", "-a", "--prefix=" + dest.as_posix() + "/"], cwd=root, check=True
)
excluded = ["docs/media/mini.jpg", "docs/media/logo.svg", "docs/Nookik-Mini-Installation-DE.pdf"]
for name in excluded:
    (dest / name).unlink(missing_ok=True)
for name in ["README.md", "README.de.md"]:
    path = dest / name
    lines = [
        line.split(" · [Installationsanleitung")[0]
        for line in path.read_text().splitlines()
        if not line.startswith('<img src="docs/media/')
    ]
    path.write_text("\n".join(lines).lstrip() + "\n")
path = dest / "docs/INSTALL.md"
path.write_text(
    path.read_text().replace(
        "Vergleiche die Platine mit Seite 1 der [Bildanleitung](Nookik-Mini-Installation-DE.pdf).",
        "Prüfe die Modellbezeichnung auf der Platine.",
    )
)


def run(*args):
    subprocess.run(args, cwd=dest, check=True)


run("git", "init", "-q")
run("git", "add", "-f", ".")
run(sys.executable, "tools/inventory.py")
run("git", "add", "docs/sbom.cdx.json")
run(sys.executable, "tools/inventory.py", "--check")
run(sys.executable, "tools/release_check.py")
run(sys.executable, "tests/textures.py")
if any((dest / name).exists() for name in excluded):
    raise SystemExit("Excluded media found")
if len(sys.argv) > 1:
    if len(sys.argv) != 3 or sys.argv[1] != "--cache":
        raise SystemExit("Expected --cache DIRECTORY")
    cache = Path(sys.argv[2]).resolve()
    cache.mkdir(parents=True, exist_ok=True)
    name = "esptool-5.3.1.tar.gz"
    archive = cache / name
    if not archive.exists():
        url = (
            "https://files.pythonhosted.org/packages/76/ac/d2016cf6b3709d0e0166f45f84bc6e2d717757b5f59020ccb34de08d1b9b/"
            + name
        )
        with urllib.request.urlopen(url, timeout=60) as response:
            data = response.read(2000000)
    else:
        data = archive.read_bytes()
    if (
        hashlib.sha256(data).hexdigest()
        != "125781f36e6a2d08c484524a45f340694675368b5eeead9d0cb21b2034a91d98"
    ):
        raise SystemExit("Incorrect esptool source digest")
    if not archive.exists():
        with archive.open("xb") as out:
            out.write(data)
    tree = subprocess.check_output(["git", "write-tree"], cwd=dest, text=True).strip()
    run("git", "archive", "--format=zip", "-o", str(dest / "source.zip"), tree)
    with (cache / "Nookik-OS-source.zip").open("xb") as out:
        with (dest / "source.zip").open("rb") as src:
            shutil.copyfileobj(src, out)
print(dest)
