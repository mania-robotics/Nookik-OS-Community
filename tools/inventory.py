# SPDX-License-Identifier: MPL-2.0
"""Generate a deterministic M02 source and build-input inventory from the Git index."""

import hashlib
import json
import re
import subprocess
import sys
from pathlib import Path

subprocess.run(["python3", "tools/import_gate.py"], check=True)

target = Path("docs/sbom.cdx.json")
version = Path("VERSION").read_text().strip()
items = []


def add(name, kind, ref, description, v=None):
    item = {"type": kind, "bom-ref": ref, "name": name, "description": description}
    if v:
        item["version"] = v
    items.append(item)
    return item


for name, v, evidence in re.findall(
    r"^\| ([^|]+?) \| ([^|]+?) \| ([^|]+?) \|$", Path("docs/DEPENDENCIES.md").read_text(), re.M
):
    if name in ("Arduino input", "Archive"):
        continue
    archive = name.endswith(".a")
    add(
        name,
        "library",
        "input:" + name,
        ("Map reference only. " if archive else "Arduino build input. ")
        + v
        + ". Header evidence: "
        + evidence,
        "5.5.5" if v == "IDF bundle" else None if v == "toolchain/core" else v,
    )
add("ESP-IDF", "framework", "sdk", "M02 reference SDK b774170ff46", "5.5.5")
add("arduino-cli", "application", "cli", "CI compiler frontend", "1.6.0")
for name, digest in re.findall(
    r"uses: ([\w/-]+)@([a-f0-9]{40})", Path(".github/workflows/check.yml").read_text()
):
    if not any(x["name"] == name for x in items):
        add(name, "application", "ci:" + name, "GitHub Action", digest)
for name in sorted(subprocess.check_output(["git", "ls-files", "-z"]).decode().split("\0")):
    if not name or name == target.as_posix():
        continue
    data = Path(name).read_bytes()
    item = add(name, "file", "file:" + name, "Repository file")
    item["hashes"] = [{"alg": "SHA-256", "content": hashlib.sha256(data).hexdigest()}]
    license_id = re.search(rb"SPDX-License-Identifier: (Apache-2\.0|MPL-2\.0)", data[:512])
    if license_id and name != "tools/face-data.h":
        item["licenses"] = [{"license": {"id": license_id[1].decode()}}]
gomod = Path("tools/standalone/go.mod").read_text()
for name, v in re.findall(r"^\s*(?:require )?([\w./-]+) v([0-9.]+)", gomod, re.M):
    add(name, "library", "go:" + name, "Standalone installer module", v)
add(
    "Go",
    "application",
    "tool:go",
    "Installer module Go directive",
    re.search(r"^go ([0-9.]+)", gomod, re.M)[1],
)
pins = json.loads(Path("tools/standalone/tools.json").read_text())
for filename, sha in sorted(pins.items()):
    version_match = re.fullmatch(r"esptool-v([0-9.]+)-.+", filename)
    if not version_match or not re.fullmatch(r"[a-f0-9]{64}", sha):
        raise ValueError(filename)
    add("esptool", "application", "archive:" + filename, filename, version_match[1])["hashes"] = [
        {"alg": "SHA-256", "content": sha}
    ]
for package, v in re.findall(
    r"^([a-zA-Z0-9_-]+)==([0-9.]+)", Path("tools/installer-requirements.txt").read_text(), re.M
):
    component = add(package, "library", "pip:" + package, "Portable installer", v)
    if package == "pyrage":
        component["licenses"] = [{"license": {"id": "MIT"}}]
refs = [x["bom-ref"] for x in items]
assert len(refs) == len(set(refs))
assert {"input:esp32", "input:GFX_Library_for_Arduino", "input:core.a"} <= set(refs)
bom = {
    "bomFormat": "CycloneDX",
    "specVersion": "1.5",
    "version": 1,
    "metadata": {
        "component": {
            "type": "firmware",
            "name": "Nookik OS",
            "version": version,
            "bom-ref": "nookik-os",
        }
    },
    "components": items,
}
result = json.dumps(bom, indent=2, ensure_ascii=False) + "\n"
if sys.argv[1:] == ["--check"]:
    if target.read_text() != result:
        raise SystemExit("Inventory outdated. Stage new paths and rerun python3 tools/inventory.py")
else:
    target.write_text(result)
print(len(items), "components,", sum(i["type"] == "file" for i in items), "files")
