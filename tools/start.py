# SPDX-License-Identifier: MPL-2.0
"""Bootstrap into a per-user environment outside the firmware tree."""

import os
import subprocess
import sys
import venv
from pathlib import Path

if sys.version_info < (3, 10):
    sys.exit("Python 3.12 installieren.")
base = Path.home() / (".nookik-installer-" + sys.implementation.cache_tag)
tools = Path(__file__).resolve().parent
python = base / ("Scripts/python.exe" if os.name == "nt" else "bin/python")
if not python.exists():
    venv.create(base, with_pip=True)
run = [str(python), "-I", "-B"]
subprocess.run(
    run
    + [
        "-m",
        "pip",
        "install",
        "--disable-pip-version-check",
        "--require-hashes",
        "--only-binary=:all:",
        "-r",
        str(tools / "installer-requirements.txt"),
    ],
    check=True,
)
subprocess.run(
    [str(python), "-E", "-s", "-B", "-X", "utf8", str(tools / "installer.py"), *sys.argv[1:]],
    check=True,
)
