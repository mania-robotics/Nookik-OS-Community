# SPDX-License-Identifier: MPL-2.0
import hashlib
import re
from pathlib import Path

header = Path("tools/face-data.h").read_text()
register = Path("docs/COMPLIANCE.md").read_text()
textures = re.findall(r"tex(\d+)\[\]\s*=\s*\{([0-9,\s]+)\}", header)
if sorted(i for i, _ in textures) != list("01234"):
    raise SystemExit("Check texture set")
for i, values in textures:
    pixels = b"".join(int(n).to_bytes(2, "little") for n in re.findall(r"\d+", values))
    digest = hashlib.sha256(pixels).hexdigest()
    if f"| tex{i} | {digest} |" not in register:
        raise SystemExit(f"Review provenance of tex{i}")
print("Five registered textures OK")
