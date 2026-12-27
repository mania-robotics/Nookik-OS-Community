# SPDX-License-Identifier: MPL-2.0
"""Import user-owned PCM outside the public source tree."""

import struct
import sys
import wave
from pathlib import Path


def clip(path):
    with wave.open(str(path), "rb") as wav:
        count = wav.getnframes()
        if (wav.getframerate(), wav.getnchannels(), wav.getsampwidth()) != (16000, 1, 2):
            raise ValueError(f"{path.name}: expected 16 kHz, mono, signed 16-bit PCM")
        if not 1 <= count <= 160000:
            raise ValueError(f"{path.name}: expected nonempty clip of at most 10 seconds")
        data = wav.readframes(count)
        if len(data) != count * 2:
            raise ValueError("Truncated WAV")
        return ",".join(str(x[0]) for x in struct.iter_unpack("<h", data))


def install(folder, out, community=False):
    if folder.resolve().is_relative_to(Path(__file__).resolve().parents[1]):
        raise ValueError("Keep voice packs outside the source tree")
    stroke, tickle = [clip(folder / (k + ".wav")) for k in ("stroke", "tickle")]
    greeting = folder / "hello.wav"
    if greeting.exists():
        p = out / "assets.h"
        data = p.read_text()
        if data.count("hello[]={0}") != 1:
            raise ValueError("Expected the public build placeholder")
        p.write_text(
            data.replace(
                "hello[]={0}",
                "hello[]={"
                + ",".join(str(int(v) % 65536) for v in clip(greeting).split(","))
                + "}",
            )
        )
    (out / "Clips31.h").write_text(
        "static const int16_t stroke31[]={" + stroke + "},tickle31[]={" + tickle + "};\n"
    )

    if community:
        with (out / "Clips31.h").open("a") as h:
            print("#define COMMUNITY_VOICE_11 1", file=h)
            rows = []
            styles = ["joy", "curious", "tired", "sad"]
            for style in styles + ["en_" + k for k in styles] + ["en"]:
                row = []
                for key in ("hello", "stroke", "tickle"):
                    name = key + "_" + style
                    data = clip(folder / (name + ".wav"))
                    print("static const int16_t " + name + "[]={" + data + "};", file=h)
                    row.append("{" + name + ",sizeof(" + name + ")/2}")
                rows.append("{" + ",".join(row) + "}")
            print("struct ToneClip {const int16_t* data; size_t count;};", file=h)
            print("static const ToneClip voiceBank[9][3]={" + ",".join(rows) + "};", file=h)

            entries = []
            for name in ("laugh", "hmm", "yawn", "sigh"):
                data = clip(folder / (name + ".wav"))
                print("static const int16_t fx_" + name + "[]={" + data + "};", file=h)
                entries.append("{fx_" + name + ",sizeof(fx_" + name + ")/2}")
            print("static const ToneClip fxBank[]={" + ",".join(entries) + "};", file=h)


if __name__ == "__main__":
    install(Path(sys.argv[1]), Path(sys.argv[2]), "--community" in sys.argv)
