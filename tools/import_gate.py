# SPDX-License-Identifier: MPL-2.0
"""Only declared imports below vendor45. Run on a source or staged distribution."""

import hashlib
import json
import re
from pathlib import Path


def check(root, rows):
    root = root.resolve()
    seen = set()
    for r in rows:
        path = r["path"]
        for k in ("repository", "copyright", "changes", "package"):
            if not r[k].strip():
                raise ValueError(k)
        if r["license"] not in ("MIT", "Apache-2.0") or not re.fullmatch(
            "[a-f0-9]{40}", r["commit"]
        ):
            raise ValueError(path)
        if not path.startswith("vendor45/") or path in seen:
            raise ValueError(path)
        seen.add(path)
        for key, digest in [("path", "sha256"), ("terms", "termsSha256")] + (
            [("notice", "noticeSha256")] if r.get("notice") else []
        ):
            p = root / r[key]
            if (
                not p.resolve().is_relative_to(root)
                or p.is_symlink()
                or hashlib.sha256(p.read_bytes()).hexdigest() != r[digest]
            ):
                raise ValueError(key)
    if seen != {
        p.relative_to(root).as_posix() for p in (root / "vendor45").rglob("*") if p.is_file()
    }:
        raise ValueError("Unlisted import")


if __name__ == "__main__":
    check(Path.cwd(), json.loads(Path("tools/imports45.json").read_text()))
