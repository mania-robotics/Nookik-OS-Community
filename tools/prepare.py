# SPDX-License-Identifier: MPL-2.0
import gzip
import hashlib
import os
import shutil
import subprocess
import sys
import tempfile
from pathlib import Path

from security44 import policy

out = Path(sys.argv[1]).resolve()
if out.exists():
    raise SystemExit("Use a new private build directory")

root = Path(__file__).resolve().parents[1]
shutil.copytree(root / "MiniFace", out)
shutil.copytree(root / "core", out, dirs_exist_ok=True)

policy(out)
plugin = os.getenv("NOOKIK_EXTENSION")
if plugin:
    shutil.copyfile(Path(plugin).resolve(strict=True), out / "ExtensionConfig.h")
else:
    (out / "ExtensionConfig.h").write_text("inline void configureExtension(nookik::Runtime&){}\n")
with tempfile.TemporaryDirectory() as tmp:

    def run(*a):
        return subprocess.check_output(["openssl", *a], cwd=tmp)

    run(
        "req",
        "-x509",
        "-newkey",
        "ec",
        "-pkeyopt",
        "ec_paramgen_curve:prime256v1",
        "-nodes",
        "-keyout",
        "key",
        "-out",
        "cert",
        "-days",
        "365",
        "-subj",
        "/CN=nookik.local",
        "-addext",
        "subjectAltName=DNS:nookik.local",
    )
    fp = hashlib.sha256(run("x509", "-in", "cert", "-outform", "DER")).hexdigest().upper()
    (out / "DeviceTLS.h").write_text(
        "#pragma once\n"
        + "".join(
            "static const char " + n + 'Pem[]=R"TLS(' + (Path(tmp) / n).read_text() + ')TLS";\n'
            for n in ("cert", "key")
        )
    )
    (out / "DeviceTLS.h").chmod(0o600)
    print("SHA256", fp)
raw = gzip.compress((root / "tools/local.html").read_bytes(), mtime=0)
(out / "WebUI.h").write_text(
    '#pragma once\nconstexpr char tlsLabel[]="TLS  '
    + bytes.fromhex(fp[:16]).hex(" ").upper()
    + '";\nconst unsigned char webUI[]={'
    + ",".join(map(str, raw))
    + "};\n"
)
subprocess.run([sys.executable, str(root / "tools/face.py"), str(out)], check=True)
with tempfile.TemporaryDirectory() as voice_tmp:
    voice = os.getenv("NOOKIK_VOICE")
    if not voice:
        voice = voice_tmp
        subprocess.run([sys.executable, str(root / "tools/community.py"), voice], check=True)
    if not os.getenv("NOOKIK_VOICE"):
        import json

        expected = json.loads((root / "tools/voice45.json").read_text())
        actual = {
            p.name: hashlib.sha256(p.read_bytes()).hexdigest() for p in Path(voice).glob("*.wav")
        }
        if actual != expected or len(actual) != 34:
            raise ValueError("Community voice manifest mismatch")
    subprocess.run(
        [sys.executable, str(root / "tools/voice.py"), voice, str(out)]
        + ([] if os.getenv("NOOKIK_VOICE") else ["--community"]),
        check=True,
    )
subprocess.run([sys.executable, str(root / "tools/language.py"), str(out)], check=True)
