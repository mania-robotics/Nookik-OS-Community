# SPDX-License-Identifier: MPL-2.0
import hashlib
import json
import shutil
import sys
import tarfile
import urllib.request
import zipfile
from pathlib import Path

src = Path(__file__).resolve().parent
cache, dest = map(Path, sys.argv[1:3])
key = sys.argv[3]
cache.mkdir(exist_ok=True)
dest.mkdir(exist_ok=False)


def checked(item):
    p = cache / item["file"]
    if not p.exists():
        with urllib.request.urlopen(item["url"], timeout=120) as r:
            p.write_bytes(r.read())
    if hashlib.sha256(p.read_bytes()).hexdigest() != item["sha256"]:
        raise ValueError(p)
    return p


with tarfile.open(checked(json.loads((src / (key + ".runtime.json")).read_text()))) as tf:
    tf.extractall(
        dest,
        members=[
            m
            for m in tf
            if "/share/" not in m.name
            and "/site-packages/" not in m.name
            and "/bin/pip" not in m.name
            and "/ensurepip/" not in m.name
            and "/idlelib/" not in m.name
            and "/tkinter/" not in m.name
            and "/tcl/" not in m.name
        ],
        filter="data",
    )
site = dest / "packages"
for row in json.loads((src / (key + ".lock.json")).read_text()):
    if row["name"].lower() in {
        "macholib",
        "altgraph",
        "pyinstaller",
        "pyinstaller-hooks-contrib",
        "setuptools",
        "packaging",
        "pefile",
        "pywin32-ctypes",
    }:
        continue
    p = checked(row)
    if p.suffix == ".whl":
        with zipfile.ZipFile(p) as z:
            z.extractall(site)
    elif row["name"] == "esptool":
        with tarfile.open(p) as tf:
            tf.extractall(
                dest,
                members=[m for m in tf if m.name.startswith("esptool-5.3.1/esptool/")],
                filter="data",
            )
        shutil.move(dest / "esptool-5.3.1/esptool", site / "esptool")
(dest / "run.py").write_text(
    """import sys
from pathlib import Path
sys.path.insert(0,str(Path(__file__).resolve().parent/'packages'))
import esptool
esptool._main()
""",
    newline="\n",
)
# The serial helper has no Berkeley DB dependency.
if key.startswith("linux-"):
    for ext in (dest / "python/lib/python3.12/lib-dynload").glob("_dbm.*.so"):
        ext.unlink()

# Resolve MSVC through the installed system runtime, never the redistributable DLLs.
if key == "windows-amd64":
    for name in ("vcruntime140.dll", "vcruntime140_1.dll"):
        (dest / "python" / name).unlink()
