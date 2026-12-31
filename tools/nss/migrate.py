# SPDX-License-Identifier: MPL-2.0
"""Offline, non-destructive S2/S3/S4 to NSS instance conversion."""

import json
import re
import sys
from pathlib import Path

from nss import catalog


def migrate(wire):
    if not isinstance(wire, str) or len(wire.encode()) > 720 or not wire.endswith("|"):
        raise ValueError("packet")
    v, rev, bits, mins, ans, data = wire.split(":", 5)

    def num(s, width, limit):
        if not re.fullmatch("[0-9]{1," + str(width) + "}", s) or int(s) > limit:
            raise ValueError("integer")
        return int(s)

    if v not in ("S2", "S3", "S4"):
        raise ValueError("version")
    rev = num(rev, 9, 999999999)
    mask = num(bits, 3, 15 if v == "S2" else 511)
    minutes = num(mins, 3, 120)
    answer = num(ans, 1, 3)
    if not rev or bool(mask & 8) != bool(minutes) or bool(mask & 4) != bool(answer):
        raise ValueError("mask")
    parts = data[:-1].split("|")

    def field(limit):
        if not parts:
            raise ValueError("truncated")
        s = parts.pop(0)
        if (
            not s
            or len(s.encode()) > limit
            or any(
                not (32 <= ord(c) <= 126 or v == "S4" and 161 <= ord(c) <= 255 and ord(c) != 173)
                for c in s
            )
        ):
            raise ValueError("text")
        return s

    wheel = [field(12) for _ in range(6)] if mask & 256 else []
    title = field(17)

    def item(a):
        if a == 0 and answer:
            raise ValueError("answer")
        return dict(question=field(27), options=[field(17) for _ in range(3)], answer=a)

    quiz = [item(answer)]
    while parts:
        if len(quiz) >= 5 or not answer:
            raise ValueError("quiz")
        quiz.append(item(num(parts.pop(0), 1, 3)))
    payload = {
        4: dict(questions=quiz),
        8: dict(title=title, minutes=minutes),
        256: dict(labels=wheel),
    }
    return dict(
        specVersion="1.0",
        revision=rev,
        source=v,
        instances=[
            dict(template=m["id"], parameters=payload.get(m["legacyBit"], {}))
            for m in catalog()
            if mask & m.get("legacyBit", 0)
        ],
    )


if __name__ == "__main__":
    print(
        json.dumps(migrate(Path(sys.argv[1]).read_bytes().decode()), ensure_ascii=False, indent=2)
    )
