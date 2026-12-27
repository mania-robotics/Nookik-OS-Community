# SPDX-License-Identifier: MPL-2.0
"""Local graphical Mini installer. No network listener outside loopback."""

import json
import os
import re
import secrets
import subprocess
import sys
import threading
import time
import webbrowser
from http.server import BaseHTTPRequestHandler, ThreadingHTTPServer
from pathlib import Path

import mini

ROOT = mini.ROOT
private = "--private" in sys.argv
token = secrets.token_urlsafe(32)
state = dict(
    stage="idle",
    ports=[],
    backup="",
    error="",
    edition="Private · Managed" if private else "OS · Maker",
)
decision = threading.Event()
approved = False
last = time.monotonic()
busy = {"scan", "probe", "compile", "backup", "confirm", "write", "verify"}


def configure():
    paths = []
    if sys.platform == "darwin":
        paths = [
            "/opt/homebrew/opt/openssl@3/bin",
            "/usr/local/opt/openssl@3/bin",
            "/Applications/Arduino IDE.app/Contents/Resources/app/lib/backend/resources",
            "/opt/homebrew/bin",
            "/usr/local/bin",
        ]
    elif os.name == "nt":
        base = Path(os.environ["ProgramFiles"])
        paths = [
            str(base / "OpenSSL-Win64/bin"),
            str(base / "Git/usr/bin"),
            str(base / "Arduino IDE/resources/app/lib/backend/resources"),
        ]
    os.environ["PATH"] = os.pathsep.join(paths + [os.environ["PATH"]])
    for key in ("NOOKIK_EXTENSION", "NOOKIK_FACE", "NOOKIK_VOICE", "NOOKIK_OTA_PUBLIC_KEY"):
        os.environ.pop(key, None)
    os.environ["NOOKIK_PROFILE"] = "managed" if private else "maker"
    pub = ROOT.parent / ".nookik-signing" / ("ota44-pr.pub" if private else "ota44-os.pub")
    if private or (
        ROOT.name == "Nookik-OS"
        and (ROOT.parent / "Nookik-Social-Private").is_dir()
        and pub.is_file()
    ):
        os.environ["NOOKIK_OTA_PUBLIC_KEY"] = str(pub)


def progress(stage):
    state.update(stage=stage)


def confirm(path):
    global approved
    approved = False
    decision.clear()
    state.update(backup=str(path), stage="confirm")
    return decision.wait(300) and approved


def ports(text):
    return sorted(
        {
            row.split()[0]
            for row in text.splitlines()
            if row.strip() and re.fullmatch(mini.PORT, row.split()[0])
        }
    )


def worker(port="", password=""):
    try:
        if private and not (
            (ROOT.parent / "Nookik-Social-Private/prepare.py").is_file()
            and Path(os.environ["NOOKIK_OTA_PUBLIC_KEY"]).is_file()
        ):
            raise SystemExit("Private sources or key missing")
        cli = mini.check_tools()
        available = ports(mini.run(cli, "board", "list", read=True))
        if not port:
            state.update(stage="ready", ports=available)
            return
        mini.require(port in available, "Device changed")
        mini.install(cli, port, private, lambda: password, confirm, progress)
    except (Exception, SystemExit) as exc:
        msg = str(exc) if isinstance(exc, SystemExit) else type(exc).__name__
        state.update(
            error=state["stage"] + " · " + msg, stage="cancel" if msg == "Cancelled" else "error"
        )


def action(d):
    global approved, last
    last = time.monotonic()
    op = d.get("action")
    stage = state["stage"]
    if op == "status":
        return
    if op in ("yes", "no") and stage == "confirm":
        approved = op == "yes"
        progress("write" if approved else "canceling")
        decision.set()
        return
    if stage in busy or stage == "canceling":
        raise ValueError()
    if op == "quit":
        progress("quit")
        return
    if op == "scan":
        state.update(stage="scan", error="", ports=[], backup="")
        args = ()
    elif (
        op == "prepare"
        and stage == "ready"
        and d.get("model") is True
        and d.get("port") in state["ports"]
        and isinstance(d.get("pw"), str)
        and 12 <= len(d["pw"]) <= 256
    ):
        state.update(stage="probe", port=d["port"])
        args = (d["port"], d["pw"])
    else:
        raise ValueError()
    threading.Thread(target=worker, args=args).start()


api_lock = threading.Lock()


class Handler(BaseHTTPRequestHandler):
    def log_message(self, *args):
        pass

    def reply(self, data, mime):
        self.send_response(200)
        self.send_header("Content-Type", mime + "; charset=utf-8")
        self.send_header("Cache-Control", "no-store")
        self.send_header("Referrer-Policy", "no-referrer")
        self.send_header(
            "Content-Security-Policy",
            "default-src 'none'; script-src 'self'; style-src 'self'; connect-src 'self'; frame-ancestors 'none'; base-uri 'none'; form-action 'none'",
        )
        self.send_header("X-Content-Type-Options", "nosniff")
        self.end_headers()
        self.wfile.write(data)

    def do_GET(self):
        files = {
            "/": ("installer.html", "text/html"),
            "/app.js": ("installer.js", "text/javascript"),
            "/app.css": ("installer.css", "text/css"),
        }
        if self.headers.get("Host") != self.server.host or self.path not in files:
            return self.send_error(404)
        name, mime = files[self.path]
        self.reply((ROOT / "tools" / name).read_bytes(), mime)

    def do_POST(self):
        if (
            self.path != "/api"
            or self.headers.get("Host") != self.server.host
            or self.headers.get("Origin") != "http://" + self.server.host
            or self.headers.get("X-Session") != token
        ):
            return self.send_error(403)
        try:
            n = int(self.headers["Content-Length"] or "0")
            if not 0 < n <= 4096:
                raise ValueError()
            d = json.loads(self.rfile.read(n))
            if not isinstance(d, dict):
                raise ValueError()
            with api_lock:
                action(d)
        except (ValueError, TypeError):
            return self.send_error(400)
        self.reply(json.dumps(state).encode(), "application/json")


class Local(ThreadingHTTPServer):
    def get_request(self):
        sock, addr = super().get_request()
        sock.settimeout(3)
        return sock, addr


if __name__ == "__main__":
    os.umask(0o077)
    configure()
    with Local(("127.0.0.1", 0), Handler) as server:
        server.host = "127.0.0.1:" + str(server.server_port)
        server.timeout = 1
        url = "http://" + server.host + "/#" + token

        def launch():
            if sys.platform == "darwin":
                opened = (
                    subprocess.run(["/usr/bin/open", url], stderr=subprocess.DEVNULL).returncode
                    == 0
                )
            else:
                opened = webbrowser.open(url)
            if not opened and sys.stdout.isatty():
                print("Nur hier im Browser öffnen, Link nicht teilen:", url, flush=True)

        threading.Thread(target=launch, daemon=True).start()
        while state["stage"] != "quit" and (
            state["stage"] in busy or time.monotonic() - last < 120
        ):
            server.handle_request()
