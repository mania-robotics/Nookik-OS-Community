# SPDX-License-Identifier: MPL-2.0
"""Local-only 16 kHz audio, TLS-paired M02 and speech inference."""

import base64
import concurrent.futures
import http.client
import ipaddress
import os
import re
import secrets
import socket
import ssl
import subprocess
import tempfile
import threading
import time
import wave
from pathlib import Path

BUILD = Path(os.environ.get("NOOKIK_BUILD", Path(__file__).resolve().parents[3] / "build"))
RELEASE = BUILD / "Release121"
STREAMS = {}
POOL = concurrent.futures.ThreadPoolExecutor(max_workers=1)
MODEL = None
BRIDGE = None
STATE = "off"


def hear(pcm, lang):
    global MODEL
    import numpy as np
    from faster_whisper import WhisperModel

    if len(pcm) < 2560 or len(pcm) > 384000 or len(pcm) % 2:
        raise ValueError("length")
    audio = np.frombuffer(pcm, "<i2").astype("float32") / 32768
    if float(np.max(np.abs(audio))) < 0.003:
        raise ValueError("silence")
    if MODEL is None:
        MODEL = WhisperModel(
            str(BUILD / "whisper121"),
            device="cpu",
            compute_type="int8",
            cpu_threads=4,
            local_files_only=True,
        )
    parts, _ = MODEL.transcribe(
        audio,
        language=lang,
        beam_size=2,
        condition_on_previous_text=False,
        temperature=0,
        without_timestamps=True,
    )
    text = " ".join(
        s.text.strip() for s in parts if s.no_speech_prob < 0.8 and s.avg_logprob > -1.2
    ).strip()
    if not text:
        raise ValueError("silent")
    return text[:700]


def validate_pcm(data):
    import array

    if not 3200 <= len(data) <= 640000 or len(data) % 2:
        raise ValueError("invalid PCM length")
    samples = array.array("h", data)
    if sum(abs(v) > 100 for v in samples) < 160 or max(samples) - min(samples) < 300:
        raise ValueError("no usable signal")
    return data


def speak(text, lang):
    text = re.sub(r"[\[\]<>*#`]+", " ", text)[:240]
    try:
        r = subprocess.run(
            [str(RELEASE / "Voice121"), "de-DE" if lang == "de" else "en-US"],
            input=text.encode(),
            stdout=subprocess.PIPE,
            stderr=subprocess.DEVNULL,
            timeout=18,
            check=True,
        )
        if 1000 < len(r.stdout) <= 640000 and len(r.stdout) % 2 == 0 and any(r.stdout):
            return validate_pcm(r.stdout)
    except (OSError, subprocess.SubprocessError, ValueError):
        pass
    with tempfile.TemporaryDirectory() as td:
        name = str(Path(td) / "reply.wav")
        subprocess.run(
            [
                "/usr/bin/say",
                "-v",
                "Anna" if lang == "de" else "Samantha",
                "--file-format=WAVE",
                "--data-format=LEI16@16000",
                "-o",
                name,
            ],
            input=text.encode(),
            timeout=12,
            stderr=subprocess.DEVNULL,
            check=True,
        )
        with wave.open(name) as w:
            if w.getnchannels() != 1 or w.getframerate() != 16000 or w.getsampwidth() != 2:
                raise ValueError
            pcm = w.readframes(320000)
            if len(pcm) < 1000 or not any(pcm):
                raise ValueError
            return validate_pcm(pcm)


def dialogue(run, pcm, lang, sid, origin, ctx=None):
    text = hear(pcm, lang)
    code, result = run(
        "/chat", dict(text=text, lang=lang, session=sid, provider="local", context=ctx), origin
    )
    if code != 200:
        raise ValueError
    result["heard"] = text
    try:
        voice = speak(result["answer"], lang)
    except Exception:
        voice = b""
    return result, voice


def contexts():
    # Self-signed Mini certificates have identical names. Never merge trust stores.
    roots = [RELEASE / "trust" / "mini.pem", BUILD / "Release1213" / "trust" / "mini.pem"]
    pem = "".join(f.read_text() for f in roots if f.is_file())
    certs = re.findall(r"-----BEGIN CERTIFICATE-----.*?-----END CERTIFICATE-----", pem, re.S)
    if not certs:
        raise ValueError("missing device certificate")
    return [ssl.create_default_context(cadata=cert) for cert in dict.fromkeys(certs)]


def local_address(value):
    if not isinstance(value, str):
        raise ValueError
    if not value.strip():
        return ""
    ip = ipaddress.IPv4Address(value.strip())
    if not any(
        ip in ipaddress.ip_network(net) for net in ("192.168.0.0/16", "10.0.0.0/8", "172.16.0.0/12")
    ):
        raise ValueError
    return str(ip)


def connection(ctx, address):
    conn = http.client.HTTPSConnection("nookik.local", 443, context=ctx, timeout=4)
    if address:
        # Keep hostname verification, SNI and Host intact when bypassing mDNS.
        with socket.create_connection((address, 443), timeout=4) as raw:
            conn.sock = ctx.wrap_socket(raw, server_hostname="nookik.local")
    return conn


def bridge(stop, token, run, lock, address="", stores=None):
    global STATE
    session = secrets.token_hex(16)
    stores = stores or contexts()
    current = 0
    failures = 0
    turn = None
    data = bytearray()
    deadline = time.monotonic() + 1800
    future = None
    sent = 0
    audio = b""
    flag = "0"
    conn = None
    while not stop.is_set() and time.monotonic() < deadline:
        try:
            if conn is None:
                conn = connection(stores[current], address)
            block = audio[sent : sent + 8192]
            final = "1" if block and sent + len(block) == len(audio) else flag
            conn.request(
                "POST",
                "/voice121",
                block,
                {"X-Voice": token, "X-Turn": str(turn or 0), "X-End": final},
            )
            r = conn.getresponse()
            if stop.is_set():
                break
            failures = 0
            if r.status == 401:
                STATE = "pair"
                break
            if r.status != 200:
                raise ValueError
            seq, phase, en = map(int, r.getheader("X-State").split(","))
            raw = r.read(8193)
            if len(raw) > 8192 or phase not in range(6):
                raise ValueError
            if stop.is_set():
                break
            if seq != turn:
                turn = seq
                data.clear()
                future = None
                sent = 0
                audio = b""
                flag = "0"
            else:
                sent += len(block)
            if phase in (1, 2, 3) and len(data) + len(raw) <= 384000:
                data.extend(raw)
            if phase or STATE != "voice-error":
                STATE = ["ready", "listening", "sending", "thinking", "playing", "playing"][phase]
            if phase == 3 and future is None and not audio and flag != "2":

                def process(pcm, lang):
                    if not lock.acquire(timeout=3):
                        raise ValueError
                    try:
                        return dialogue(run, pcm, lang, session, "mini121")[1]
                    finally:
                        lock.release()

                future = POOL.submit(process, bytes(data), "en" if en else "de")
                data.clear()
            if future and future.done():
                try:
                    audio = future.result()
                except Exception:
                    audio = b""
                future = None
                if not audio:
                    flag = "2"
                    STATE = "voice-error"
            stop.wait(0.01 if phase == 2 or sent < len(audio) else 0.08 if phase else 0.45)
        except Exception as exc:
            if conn:
                conn.close()
            conn = None
            if stop.is_set():
                break
            if isinstance(exc, ssl.SSLCertVerificationError):
                failures += 1
                if failures >= len(stores):
                    STATE = "certificate"
                    break
                current = (current + 1) % len(stores)
                continue
            if isinstance(exc, socket.gaierror):
                STATE = "dns"
            elif isinstance(exc, ssl.SSLError):
                STATE = "tls"
            elif isinstance(exc, (ValueError, AttributeError)):
                STATE = "protocol"
            elif isinstance(exc, TimeoutError):
                STATE = "timeout"
            else:
                STATE = "unreachable"
            data.clear()
            audio = b""
            future = None
            flag = "2"
            stop.wait(1)
    if conn:
        conn.close()
    if not stop.is_set() and STATE not in ("pair", "certificate"):
        STATE = "expired"


def dispatch(run, lock, d, origin, local):
    global BRIDGE, STATE
    op = d.get("op")
    if op == "probe":
        if not local:
            return 403, {}
        lang = "en" if d.get("lang") == "en" else "de"
        phrase = (
            "Hello, I am Nookik. Can you hear me?"
            if lang == "en"
            else "Hallo, ich bin Nookik. Hörst du mich?"
        )
        try:
            pcm = speak(phrase, lang)
        except (OSError, ValueError, EOFError, subprocess.SubprocessError, wave.Error):
            pcm = b""
        return 200, dict(audio=base64.b64encode(pcm).decode(), ms=len(pcm) // 32, phrase=phrase)
    if op in ("link", "unlink", "status"):
        if not local:
            return 403, {}
        if op == "link":
            code = d.get("code", "")
            if not re.fullmatch("[a-f0-9]{32}", code):
                return 400, {}
            try:
                address = local_address(d.get("address", ""))
            except ValueError:
                return 422, {}
            try:
                stores = contexts()
            except (OSError, ValueError):
                return 409, {}
            if BRIDGE:
                BRIDGE.set()
            BRIDGE = threading.Event()
            STATE = "connecting"
            threading.Thread(
                target=bridge, args=(BRIDGE, code, run, lock, address, stores), daemon=True
            ).start()
        if op == "unlink":
            if BRIDGE:
                BRIDGE.set()
            STATE = "off"
        return 200, {"state": STATE, "pairing1213": True}
    sid = d.get("session", "")
    if not isinstance(sid, str) or not re.fullmatch("[a-zA-Z0-9-]{24,64}", sid):
        return 400, {}
    key = (origin, sid)
    clean()
    if op == "cancel":
        STREAMS.pop(key, None)
        return 200, {}
    if op == "part":
        chunk = base64.b64decode(d["pcm"], validate=True)
        if len(chunk) > 5100 or len(chunk) % 2:
            return 400, {}
        if key not in STREAMS and len(STREAMS) >= 6:
            return 429, {}
        start, buffer, index = STREAMS.get(key, (time.monotonic(), bytearray(), 0))
        if d.get("index") != index or len(buffer) + len(chunk) > 384000:
            return 409, {}
        buffer.extend(chunk)
        STREAMS[key] = (start, buffer, index + 1)
        return 200, {}
    if op != "finish" or key not in STREAMS:
        return 400, {}
    _, audio, count = STREAMS.pop(key)
    if count != d.get("index"):
        return 409, {}
    result, voice = dialogue(
        run, bytes(audio), "en" if d.get("lang") == "en" else "de", sid, origin, d.get("context")
    )
    result["audio"] = base64.b64encode(voice).decode()
    return 200, result


def clean():
    for key in list(STREAMS):
        if time.monotonic() - STREAMS[key][0] > 30:
            del STREAMS[key]
