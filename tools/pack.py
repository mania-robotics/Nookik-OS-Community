# SPDX-License-Identifier: MPL-2.0
"""python3 tools/pack.py input.json output.nklang"""

import hashlib
import json
import re
import sys
import textwrap
from pathlib import Path

base = Path(__file__).parent
keys = sorted(json.loads((base / "english.json").read_text()))
cards = json.loads((base / "quiz.en.json").read_text())


def encode(doc):
    code = doc["code"]
    if not re.fullmatch("[a-z]{2}", code) or code in ("de", "en"):
        raise ValueError("language")
    if set(doc["text"]) - set(keys) or len(doc["quiz"]) != 40:
        raise ValueError("keys or quiz")
    schema = "NK42" + json.dumps(keys, ensure_ascii=False) + json.dumps(cards, ensure_ascii=False)
    buf = hashlib.sha256(schema.encode()).digest()[:16] + code.encode()
    values = [doc["text"].get(k, "") for k in keys]
    for cat, q, opts in doc["quiz"]:
        if len(opts) != 3:
            raise ValueError("options")
        lines = textwrap.wrap(q, 24)
        if len(lines) > 3:
            raise ValueError(q)
        values.extend([cat, "\n".join(lines), *opts])
    for i, v in enumerate(values):
        if len(v.encode()) > 400 or any(
            (ord(c) < 32 and not (i >= len(keys) and c == "\n")) or ord(c) > 255 or c in '<&%"\\'
            for c in v
        ):
            raise ValueError(v)
        buf += v.encode() + b"\0"
    if len(buf) > 12256:
        raise ValueError("size")
    return buf + hashlib.sha256(buf).digest()


if __name__ == "__main__":
    Path(sys.argv[2]).write_bytes(encode(json.loads(Path(sys.argv[1]).read_text())))
