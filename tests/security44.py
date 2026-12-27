# SPDX-License-Identifier: MPL-2.0
"""Offline checks with disposable keys and synthetic input only."""

import os
import subprocess
import sys
import tempfile
from pathlib import Path

sys.path.insert(0, "tools")
from security44 import policy

with tempfile.TemporaryDirectory() as d:
    p = Path(d)
    os.environ.pop("NOOKIK_OTA_PUBLIC_KEY", None)
    os.environ["NOOKIK_PROFILE"] = "maker"
    policy(p)
    assert "hasOTA44=false" in (p / "Policy44.h").read_text()
    os.environ["NOOKIK_PROFILE"] = "managed"
    try:
        policy(p)
    except ValueError:
        pass
    else:
        raise AssertionError("managed build accepted missing key")
    secret = p / "sign.pem"
    pub = p / "sign.pub"
    subprocess.run(
        [
            "openssl",
            "genpkey",
            "-algorithm",
            "EC",
            "-pkeyopt",
            "ec_paramgen_curve:prime256v1",
            "-out",
            secret,
        ],
        check=True,
    )
    secret.chmod(0o600)
    subprocess.run(["openssl", "pkey", "-in", secret, "-pubout", "-out", pub], check=True)
    os.environ["NOOKIK_OTA_PUBLIC_KEY"] = str(pub)
    policy(p)
    assert "hasOTA44=true" in (p / "Policy44.h").read_text()
    app = p / "test.bin"
    der = subprocess.check_output(["openssl", "pkey", "-pubin", "-in", pub, "-outform", "DER"])
    app.write_bytes(b"\xe9" + bytes(1024) + der)
    subprocess.run([sys.executable, "tools/sign-ota.py", app, secret, pub], check=True)
    signed = (p / "test.signed.bin").read_bytes()
    signature = signed[-512:]
    assert signed[:-512] == app.read_bytes()
    sig = p / "test.sig"
    sig.write_bytes(signature[: signature[1] + 2])
    for data, expected in [(app.read_bytes(), True), (app.read_bytes() + b"x", False)]:
        result = subprocess.run(
            ["openssl", "dgst", "-sha256", "-verify", pub, "-signature", sig],
            input=data,
            capture_output=True,
        )
        assert (result.returncode == 0) == expected
print("Profile and signature checks OK")
