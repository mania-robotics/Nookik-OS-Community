# SPDX-License-Identifier: MPL-2.0
import runpy
import tempfile
import wave
from pathlib import Path

install = runpy.run_path("tools/voice.py")["install"]
with tempfile.TemporaryDirectory() as folder:
    base = Path(folder)
    out = base / "out"
    out.mkdir()
    (out / "assets.h").write_text("hello[]={0}")
    for name in ("hello", "tickle", "stroke"):
        with wave.open(str(base / (name + ".wav")), "wb") as w:
            w.setparams((1, 2, 16000, 0, "NONE", ""))
            w.writeframes(bytes([0, 128, 1, 0]))
    install(base, out)
    assert (out / "assets.h").read_text() == "hello[]={32768,1}"
    assert (out / "Clips31.h").read_text().count("-32768,1") == 2
    with wave.open(str(base / "stroke.wav"), "wb") as w:
        w.setparams((1, 2, 8000, 0, "NONE", ""))
        w.writeframes(bytes(10))
    try:
        install(base, out)
        raise AssertionError("Invalid sample rate accepted")
    except ValueError:
        pass
    print("Voice pack checks OK")

synth = runpy.run_path("tools/community.py")
with tempfile.TemporaryDirectory() as folder:
    base = Path(folder)
    synth["generate"](base)
    seen = set()
    for name in synth["LINES"]:
        with wave.open(str(base / (name + ".wav")), "rb") as w:
            assert (w.getframerate(), w.getnchannels(), w.getsampwidth()) == (16000, 1, 2)
            assert 12000 < w.getnframes() < 80000
            pcm = w.readframes(w.getnframes())
            assert pcm == synth["render"](synth["LINES"][name])
            seen.add(pcm)
        for style in ("joy", "curious", "tired", "sad"):
            with wave.open(str(base / (name + "_" + style + ".wav")), "rb") as w:
                count = w.getnframes()
                assert 12000 < count < 80000
                if style == "joy":
                    assert count < len(pcm) // 2
                if style == "tired":
                    assert count > len(pcm) // 2
                seen.add(w.readframes(count))
    for name in synth["REACTIONS"]:
        with wave.open(str(base / (name + ".wav")), "rb") as w:
            assert 5000 < w.getnframes() < 30000
            seen.add(w.readframes(w.getnframes()))
    assert len(seen) == 34
    (base / "assets.h").write_text("hello[]={0}")
    install(base, base, community=True)
    assert "voiceBank[9][3]" in (base / "Clips31.h").read_text()
    print("Default German voice OK")
