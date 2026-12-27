# SPDX-License-Identifier: MPL-2.0
"""Generate device policy and session-aware pages for either firmware build."""

import base64
import hashlib
import os
import re
import subprocess
from pathlib import Path


def policy(out):
    profile = os.environ.get("NOOKIK_PROFILE", "maker")
    if profile not in ("maker", "managed"):
        raise ValueError("Expected maker or managed")
    source = os.environ.get("NOOKIK_OTA_PUBLIC_KEY")
    if profile == "managed" and not source:
        raise ValueError("Managed profile requires an OTA public key")
    key = b""
    if source:
        key = subprocess.check_output(
            ["openssl", "pkey", "-pubin", "-in", source, "-outform", "DER"]
        )
        if len(key) != 91 or not key.startswith(
            bytes.fromhex("3059301306072a8648ce3d020106082a8648ce3d030107034200")
        ):
            raise ValueError("Expected an EC P-256 public key")
    (out / "Policy44.h").write_text(
        "#pragma once\nconstexpr bool managed44="
        + str(profile == "managed").lower()
        + ";\n"
        + "constexpr bool hasOTA44="
        + str(bool(key)).lower()
        + ";\n"
        + "constexpr uint8_t otaPublic44[]={"
        + (",".join(map(str, key)) or "0")
        + "};\n"
    )


def page(html, english):
    remember = "Remember this browser" if english else "Auf diesem Gerät merken"
    edits = [
        (
            '<form><label for="pin">',
            '<form><label><input id="remember44" type="checkbox"> '
            + remember
            + '</label><label for="pin">',
        ),
        (
            "let key=localStorage.getItem('nookik-v1')||''",
            """localStorage.removeItem('nookik-v1');
let key=sessionStorage.getItem('nk44')||localStorage.getItem('nk44')||''""",
        ),
        (
            "key='';state=null;localStorage.removeItem('nookik-v1');",
            "key='';state=null;sessionStorage.removeItem('nk44');localStorage.removeItem('nk44');$('#remember44').checked=false;",
        ),
        (
            "localStorage.setItem('nookik-v1',key);",
            "localStorage.removeItem('nk44');sessionStorage.removeItem('nk44');($('#remember44').checked?localStorage:sessionStorage).setItem('nk44',key);",
        ),
        (
            "$('#forget').onclick=()=>{if(!count)pairing()};",
            """$('#forget').onclick=async()=>{
 if(count)return
 try{await request('revoke44')}finally{pairing(document.documentElement.lang==='de'?'Lokal abgemeldet. Bei Offline-Gerät auch am Mini entkoppeln.':'Signed out locally. If offline, revoke on Mini too.')}
};""",
        ),
    ]
    for old, new in edits:
        assert html.count(old) == 1, old
        html = html.replace(old, new)
    # Allow a slow first TLS connection on the S3. Never replay a write.
    html = html.replace("setTimeout(()=>ac.abort(),7000)", "setTimeout(()=>ac.abort(),20000)")
    html = html.replace("if(!document.hidden&&key&&!count&&!editing&&!$('#controls').hidden)remote(0)",
                        "if(!document.hidden&&key&&!count&&!editing&&!$('#controls').hidden"
                        "&&!document.querySelector('nookik-quiz').classList.contains('off52'))remote(0)")
    tools = Path(__file__).parent
    css = (tools / "app52.css").read_text()
    script = (tools / "app52.js").read_text()
    html = html.replace("</head>", "<style>" + css + "</style></head>")
    html = html.replace("</script>", "\n" + script + "\n</script>")
    scripts = re.findall(r"<script>(.*?)</script>", html, re.S)
    assert len(scripts) == 1
    digest = base64.b64encode(
        hashlib.sha256(scripts[0].replace("\r\n", "\n").encode()).digest()
    ).decode()
    return html, digest
