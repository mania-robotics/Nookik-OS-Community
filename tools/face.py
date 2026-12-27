# SPDX-License-Identifier: MPL-2.0
import os
import re
import sys
from pathlib import Path

out = Path(sys.argv[1])
with (out / "assets.h").open("w") as f:
    print("static const uint16_t bootLogo[]={58240,0},hello[]={0};", file=f)
    private = os.getenv("NOOKIK_FACE") or str(Path(__file__).with_name("face-data.h"))
    raw = Path(private).read_text() if private != "generic" else ""
    for i, (w, h) in enumerate([(143, 180), (121, 178), (104, 50), (91, 51), (105, 66)]):
        if private != "generic":
            data = re.search(r"tex%d\[\]\s*=\s*\{([0-9,\s]+)\}" % i, raw)
            if not data:
                raise ValueError("Missing texture")
            pixels = [int(x) for x in data[1].split(",") if x.strip()]
            if len(pixels) != w * h or max(pixels) > 65535:
                raise ValueError("Invalid texture")
            print("static const uint16_t tex%d[]={" % i + ",".join(map(str, pixels)) + "};", file=f)
            continue

        def pixel(x, y):
            a = x / w * 2 - 1
            b = y / h * 2 - 1
            on = (
                a * a + b * b < 0.64
                if i < 2
                else abs(b - (0.45 - a * a if i == 4 else 0)) < 0.15 and abs(a) < 0.89
            )
            return "2047" if on else "0"

        print(
            "static const uint16_t tex%d[]={" % i
            + ",".join(pixel(x, y) for y in range(h) for x in range(w))
            + "};",
            file=f,
        )
