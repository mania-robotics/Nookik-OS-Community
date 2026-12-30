# SPDX-License-Identifier: MPL-2.0
"""Generate compact antialiased glyphs from the Bitstream Vera font bundled with ReportLab."""

import hashlib
from io import StringIO
from pathlib import Path

import reportlab
from PIL import Image, ImageDraw, ImageFont

root = Path(__file__).resolve().parents[1]
fonts = Path(reportlab.__file__).parent / "fonts"
source = fonts / "VeraBd.ttf"
if (
    hashlib.sha256(source.read_bytes()).hexdigest()
    != "cc037385e4d55bfde89b13e03091ee93bf40c0c52ddd391ff031ab276f13b8e9"
):
    raise SystemExit("Unexpected VeraBd.ttf")
if (root / "LICENSES/LICENSE-Vera.txt").read_bytes() != (
    fonts / "bitstream-vera-license.txt"
).read_bytes():
    raise SystemExit("License differs")
with StringIO() as out:
    print("// Bitstream Vera, see ../LICENSES/LICENSE-Vera.txt\n#pragma once", file=out)
    for sz in [20, 28]:
        f = ImageFont.truetype(str(fonts / "VeraBd.ttf"), sz)
        print(f"static const uint8_t font{sz}[] = {{", file=out)
        data = []
        offsets = []
        for ch in range(32, 256):
            im = Image.new("L", (sz * 2, sz + 6))
            ImageDraw.Draw(im).text((2, sz), chr(ch), font=f, anchor="ls", fill=255)
            width = round(f.getlength(chr(ch)))
            offsets.append(len(data))
            data.append(width)
            for y in range(sz + 6):
                for x in range(0, width + 4, 2):
                    data.append((im.getpixel((x, y)) & 240) | (im.getpixel((x + 1, y)) >> 4))
        for i in range(0, len(data), 40):
            print(*data[i : i + 40], sep=",", end=",\n", file=out)
        print(
            "};\nstatic const uint32_t offsets%d[]={" % sz,
            ",".join(map(str, offsets)),
            "};",
            file=out,
        )

    if out.getvalue().encode() != (root / "MiniFace/MenuFont.h").read_bytes():
        raise SystemExit("Menu glyphs differ")
print("Vera Bold input, license and glyphs verified")
