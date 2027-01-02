# SPDX-License-Identifier: MPL-2.0
"""Loopback-only text gateway. No command execution or transcript persistence."""

import datetime
import http.client
import json
import mimetypes
import os
import re
import secrets
import sys
import threading
import time
from http.server import BaseHTTPRequestHandler, ThreadingHTTPServer
from pathlib import Path
from urllib.parse import urlsplit

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
import natural121  # noqa: E402

VIRTUAL = HERE.parents[2] / "nookik-web/public/virtual"
HOST = "127.0.0.1:18920"
BASE = "http://" + HOST
ORIGINS = {BASE, "https://nookik.local", "http://127.0.0.1:18921"}
CODE = secrets.token_urlsafe(12)
LOCK = threading.Lock()
PROBE_LOCK = threading.Lock()
HISTORY = {}
LIMIT = max(0, min(10000, int(os.getenv("NOOKIK_CENTS", "0"))))
LEDGER = Path.home() / ".nookik-home-brain"
MODEL = "qwen3:4b"
CLOUD = "gpt-4.1-mini"
PROMPT = """You are Nookik, a warm, playful companion robot. Reply in 1-3 short sentences.
You only chat. Never claim access to devices, reminders, news or tools, or pretend actions happened.
Do not give medical dosing advice. You are AI, not human. Do not foster dependency.
Give only the direct answer without analysis. Adapt warmth and tone to provided profile if available. Do not mention numeric values unless asked."""


def provider(cloud, messages):
    if cloud:
        c = http.client.HTTPSConnection("api.openai.com", timeout=45)
        path = "/v1/responses"
        data = dict(model=CLOUD, input=messages, store=False, max_output_tokens=220)
        headers = {"Authorization": "Bearer " + os.environ["OPENAI_API_KEY"]}
    else:
        c = http.client.HTTPConnection("127.0.0.1", 11434, timeout=45)
        path = "/api/chat"
        data = dict(
            model=MODEL,
            messages=[
                dict(
                    role="system",
                    content=messages[0]["content"]
                    + " Return a JSON object with answer containing your reply, never repeat the question.",
                ),
                *messages[1:],
            ],
            format={
                "type": "object",
                "properties": {"answer": {"type": "string"}},
                "required": ["answer"],
                "additionalProperties": False,
            },
            stream=False,
            think=False,
            options={"num_ctx": 4096, "num_predict": 220},
        )
        headers = {}
    try:
        c.request(
            "POST", path, json.dumps(data).encode(), {"Content-Type": "application/json", **headers}
        )
        r = c.getresponse()
        if r.status != 200:
            raise ValueError
        x = json.loads(r.read(300000))
        if cloud:
            answer = " ".join(
                p["text"]
                for item in x["output"]
                if item["type"] == "message"
                for p in item["content"]
                if p["type"] == "output_text"
            )
            return answer, x["usage"]["input_tokens"], x["usage"]["output_tokens"]
        answer = json.loads(x["message"]["content"])["answer"]
        if answer.strip() == messages[-1]["content"].strip() or re.search(
            r"(?i)/no_think|<think|</think|^okay, the user|^the user", answer
        ):
            raise ValueError
        return answer, x.get("prompt_eval_count", 0), x.get("eval_count", 0)
    finally:
        c.close()


def ledger(new=None):
    month = datetime.date.today().strftime("%Y-%m")
    f = LEDGER / (month + ".json")
    if new is not None:
        LEDGER.mkdir(mode=0o700, parents=True, exist_ok=True)
        tmp = LEDGER / secrets.token_hex(16)
        tmp.write_text(json.dumps(new))
        tmp.replace(f)
    used = json.loads(f.read_text()) if f.exists() else 0
    if type(used) is not int or used < 0:
        raise ValueError
    return used


def clean():
    for k in list(HISTORY):
        if time.monotonic() - HISTORY[k][0] >= 900:
            del HISTORY[k]


def run(op, d, origin):
    clean()
    sid = d.get("session")
    if not isinstance(sid, str) or not re.fullmatch("[a-zA-Z0-9-]{24,64}", sid):
        return 400, {}
    key = (origin, sid)
    if op == "/clear":
        HISTORY.pop(key, None)
        return 200, {}
    text = d.get("text")
    mode = d.get("provider")
    if (
        mode not in ("local", "cloud")
        or not isinstance(text, str)
        or not 1 <= len(text.strip()) <= 700
    ):
        return 400, {}
    cloud = mode == "cloud"
    if cloud and (not LIMIT or not os.getenv("OPENAI_API_KEY") or d.get("consent") is not True):
        return 403, {}
    ctx = d.get("context")
    prompt = PROMPT + (" Reply in English." if d.get("lang") == "en" else " Antworte auf Deutsch.")
    if ctx is not None:
        if not isinstance(ctx, dict) or set(ctx) != {"traits", "feelings"}:
            return 400, {}
        for field, n in (("traits", 8), ("feelings", 6)):
            v = ctx[field]
            if (
                not isinstance(v, list)
                or len(v) != n
                or any(type(i) is not int or not 0 <= i <= 100 for i in v)
            ):
                return 400, {}
        prompt += (
            " Play, curiosity, talk, initiative, humor, care, movement, attention (0-100): "
            + str(ctx["traits"])
            + ". Mood indicators (second is energy): "
            + str(ctx["feelings"])
        )
    now = time.monotonic()
    start, previous, items = HISTORY.get(key, (now, None, []))
    if previous != (mode, ctx is not None):
        start, items = now, []
    if len(HISTORY) >= 32 and key not in HISTORY:
        return 429, {}
    items = items[-8:] + [dict(role="user", content=text)]
    messages = [dict(role="system", content=prompt), *items]
    used = ledger()
    if cloud:
        # units 1/10 micro-USD. Bound input by UTF-8 bytes + role framing.
        reserve = 4 * (len(json.dumps(messages).encode()) + 512) + 16 * 220
        if used + reserve > LIMIT * 100000:
            return 429, {}
        ledger(used + reserve)
    answer, inp, out = provider(cloud, messages)
    if not isinstance(answer, str) or not answer.strip():
        raise ValueError
    answer = answer.strip()[:1600]
    if cloud:
        used = ledger(used + 4 * inp + 16 * out)
    HISTORY[key] = (
        start,
        (mode, ctx is not None),
        items + [dict(role="assistant", content=answer)],
    )
    return 200, dict(
        answer=answer,
        model=CLOUD if cloud else MODEL,
        ms=round(1000 * (time.monotonic() - now)),
        tokens=inp + out,
        used=round(used / 1e7, 6),
        limit=LIMIT / 100,
    )


class Handler(BaseHTTPRequestHandler):
    def log_message(self, *args):
        pass

    def setup(self):
        super().setup()
        self.connection.settimeout(8)

    def reply(self, status, data, mime="application/json"):
        if isinstance(data, dict):
            data = json.dumps(data).encode()
        self.send_response(status)
        self.send_header("Cache-Control", "no-store")
        self.send_header("X-Frame-Options", "DENY")
        self.send_header("X-Content-Type-Options", "nosniff")
        self.send_header("Referrer-Policy", "no-referrer")
        self.send_header(
            "Content-Security-Policy",
            "default-src 'self'; style-src 'self' 'unsafe-inline'; frame-ancestors 'none'; base-uri 'none'; form-action 'none'",
        )
        origin = self.headers.get("Origin")
        if origin in ORIGINS:
            self.send_header("Access-Control-Allow-Origin", origin)
            self.send_header("Access-Control-Allow-Headers", "X-Brain, Content-Type")
            self.send_header("Access-Control-Allow-Methods", "POST")
        self.send_header("Content-Type", mime)
        self.send_header("Content-Length", str(len(data)))
        self.end_headers()
        self.wfile.write(data)

    def do_GET(self):
        if self.headers.get("Host") != HOST:
            return self.reply(403, {})
        path = urlsplit(self.path).path
        if path == "/":
            return self.reply(
                200,
                (HERE / "index.html")
                .read_text()
                .replace("PAIR_CODE", CODE)
                .replace("CLOUD_STATE", "On" if LIMIT and os.getenv("OPENAI_API_KEY") else "Off")
                .encode(),
                "text/html; charset=utf-8",
            )
        if path in ["/client.js", "/start.js", "/voice121.js"]:
            return self.reply(200, (HERE / path[1:]).read_bytes(), "text/javascript")
        return self.reply(404, {})

    def do_OPTIONS(self):
        self.reply(200 if self.headers.get("Origin") in ORIGINS else 403, {})

    def do_POST(self):
        origin = self.headers.get("Origin")
        if (
            self.headers.get("Host") != HOST
            or origin not in ORIGINS
            or self.path not in ("/chat", "/clear", "/voice121")
        ):
            return self.reply(403, {})
        if not secrets.compare_digest(
            self.headers.get("X-Brain", "").encode(), ("local" if origin == BASE else CODE).encode()
        ):
            return self.reply(401, {})
        try:
            n = int(self.headers.get("Content-Length", 0))
            if not 0 < n <= 8192 or self.headers.get("Content-Type") != "application/json":
                raise ValueError
            d = json.loads(self.rfile.read(n))
            if not isinstance(d, dict):
                raise ValueError
        except (ValueError, TypeError):
            return self.reply(400, {})
        # A local tone test must remain usable during a cold Whisper start.
        independent = (
            self.path == "/voice121" and origin == BASE and d.get("op") in ("probe", "status")
        )
        guard = PROBE_LOCK if independent else LOCK
        if not guard.acquire(timeout=0 if independent else 5):
            return self.reply(429, {})
        try:
            try:
                result = (
                    natural121.dispatch(run, LOCK, d, origin, origin == BASE)
                    if self.path == "/voice121"
                    else run(self.path, d, origin)
                )
            except Exception:
                result = (503, {})
        finally:
            guard.release()
        self.reply(*result)


class Server(ThreadingHTTPServer):
    def service_actions(self):
        if LOCK.acquire(False):
            try:
                clean()
                natural121.clean()
            finally:
                LOCK.release()


class Preview(Handler):
    def do_GET(self):
        if self.headers.get("Host") != "127.0.0.1:18921":
            return self.reply(403, {})
        path = urlsplit(self.path).path
        if path == "/virtual/":
            path += "index.html"
        public = VIRTUAL.parent
        f = (public / path.lstrip("/")).resolve()
        if not (
            f.is_relative_to(public.resolve())
            and re.fullmatch(r"/[A-Za-z0-9_./-]+", path)
            and ".." not in path
            and f.is_file()
            and (
                path
                in {
                    "/virtual/m02.bin",
                    "/virtual/m02.json",
                    "/virtual/intro-defaults.json",
                    "/virtual/index.html",
                    "/virtual/safe804.html",
                }
                or f.suffix.lower()
                in {
                    ".js",
                    ".css",
                    ".svg",
                    ".wasm",
                    ".png",
                    ".jpg",
                    ".webp",
                    ".wav",
                    ".mp3",
                    ".woff2",
                    ".mjs",
                }
            )
        ):
            return self.reply(404, {})
        data = f.read_bytes()
        self.send_response(200)
        self.send_header(
            "Content-Type", mimetypes.guess_type(str(f))[0] or "application/octet-stream"
        )
        self.send_header("X-Content-Type-Options", "nosniff")
        self.send_header("Cache-Control", "no-store")
        self.send_header("Content-Length", str(len(data)))
        self.end_headers()
        self.wfile.write(data)

    def do_POST(self):
        self.reply(403, {})


if __name__ == "__main__":
    os.umask(0o077)
    server = Server(("127.0.0.1", 18920), Handler)
    if VIRTUAL.is_dir():
        preview = ThreadingHTTPServer(("127.0.0.1", 18921), Preview)
        threading.Thread(target=preview.serve_forever, daemon=True).start()
    server.serve_forever()
