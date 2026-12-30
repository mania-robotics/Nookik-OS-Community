# SPDX-License-Identifier: MPL-2.0
import hashlib
import runpy
import tempfile
from pathlib import Path

check = runpy.run_path("tools/import_gate.py")["check"]
with tempfile.TemporaryDirectory() as d:
    p = Path(d)
    (p / "vendor45").mkdir()
    (p / "vendor45/demo.h").write_bytes(b"demo")
    (p / "terms").write_bytes(b"terms")
    row = dict(
        path="vendor45/demo.h",
        sha256=hashlib.sha256(b"demo").hexdigest(),
        repository="https://example.org/demo",
        commit="1" * 40,
        changes="none",
        copyright="Test",
        package="OS",
        terms="terms",
        termsSha256=hashlib.sha256(b"terms").hexdigest(),
    )
    for license in ("MIT", "Apache-2.0"):
        check(p, [dict(row, license=license)])
    for rows in ([], [row], [dict(row, license="MIT", sha256="0" * 64)]):
        try:
            check(p, rows)
        except (ValueError, KeyError):
            continue
        raise AssertionError("Invalid provenance")
print("Import checks OK")
