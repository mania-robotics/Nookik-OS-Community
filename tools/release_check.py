# SPDX-License-Identifier: MPL-2.0
"""Check all tracked files, including those ignored by later rules."""

import re
import subprocess
from pathlib import Path

subprocess.run(["python3", "tools/import_gate.py"], check=True)

patterns = [
    rb"-----BEGIN [A-Z ]*PRIVATE KEY",
    rb"(?:gh[pousr]_|github_pat_|sk-proj-)[a-zA-Z0-9_-]{20,}",
    rb"AKIA[A-Z0-9]{16}",
    rb"(?i)(?:api[_-]?key|password|access_token|wifi_pass)\s*[:=]\s*['\"][^'\"\n]{8,}['\"]",
]
allowed = set(
    "README.md README.de.md LICENSE SECURITY.md THIRD_PARTY_NOTICES.md CONTRIBUTING.md ROADMAP.md CHANGELOG.md VERSION .gitignore .gitattributes".split()
)
folders = set(".github core ports tests MiniFace tools docs LICENSES".split())
for name in subprocess.check_output(["git", "ls-files", "-z"]).decode().split("\0"):
    if not name:
        continue
    path = Path(name)
    if path.parts[0] not in folders and name not in allowed:
        raise SystemExit("Unexpected path: " + name)
    if (
        "bundle" in path.parts
        or path.suffix.lower() in {".tpl", ".exe", ".gz"}
        or path.is_symlink()
        or path.suffix.lower()
        in {
            ".age",
            ".aar",
            ".pub",
            ".pem",
            ".key",
            ".p12",
            ".pfx",
            ".der",
            ".bin",
            ".elf",
            ".map",
            ".log",
            ".php",
            ".sql",
            ".zip",
            ".wav",
            ".sig",
            ".nklang",
            ".crt",
            ".cer",
        }
        or path.name in {"Policy44.h", "Full.h", "Connector.h", "ExtensionConfig.h", "DeviceTLS.h"}
        or path.name.startswith(".env")
    ):
        raise SystemExit("Forbidden file: " + name)
    data = path.read_bytes()
    if any(re.search(pattern, data) for pattern in patterns):
        raise SystemExit("Review possible credential in " + name)
    if path.suffix == ".md":
        for href in re.findall(r"\]\(([^)#]+)\)", data.decode()):
            if "://" not in href and not (path.parent / href).is_file():
                raise SystemExit("Broken link: " + href)
print("Tracked files and local Markdown links OK")
