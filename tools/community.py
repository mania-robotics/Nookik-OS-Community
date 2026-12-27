# SPDX-License-Identifier: MPL-2.0
"""Community Voice DE/EN 1.2. Original source-filter synthesis, no voice samples."""

import math
import random
import struct
import sys
import wave
from pathlib import Path

RATE = 16000
# F1, F2, F3 in Hz, relative level, unvoiced fraction.
PHONES = {
    "a": (810, 1370, 2780, 1, 0),
    "e": (550, 1960, 2820, 0.85, 0),
    "i": (315, 2470, 3180, 0.85, 0),
    "I": (425, 2170, 2950, 0.85, 0),
    "o": (420, 890, 2690, 1, 0),
    "u": (340, 790, 2460, 0.95, 0),
    "oe": (440, 1590, 2310, 1, 0),
    "@": (520, 1560, 2580, 0.72, 0),
    "l": (370, 1270, 3010, 0.63, 0),
    "n": (280, 1610, 2640, 0.53, 0),
    "b": (255, 930, 2100, 0.32, 0.07),
    "d": (290, 1710, 2750, 0.35, 0.1),
    "z": (390, 4330, 5900, 0.46, 0.65),
    "h": (820, 1490, 2970, 0.47, 1),
    "s": (4150, 5630, 6700, 0.44, 1),
    "sh": (2350, 3320, 4400, 0.51, 1),
    "ch": (3040, 4010, 5400, 0.37, 1),
    "k": (1660, 2400, 3650, 0.58, 1),
    "t": (3370, 4760, 6250, 0.62, 1),
    "m": (270, 1100, 2480, 0.62, 0),
    "th": (2850, 4700, 6200, 0.48, 0.74),
    "r": (450, 1290, 1660, 0.75, 0),
    "g": (310, 1680, 2350, 0.4, 0.12),
    "ae": (725, 1760, 2650, 0.96, 0),
    "ah": (685, 1170, 2520, 0.92, 0.25),
    "air": (650, 1290, 2650, 0.6, 0.94),
    "_": (440, 1440, 2700, 0, 1),
}
# Each token carries duration in ms and pitch target in Hz.
LINES = {
    # Hallo! Ich bin Nookik.
    "hello": "h85:188 a120:220 l78:242 o210:262 _155:202 I81:218 ch80:220 b48:207 I86:204 n60:191 _36:190 n80:201 u164:247 _38:220 k24:220 I119:176 _40:169 k33:165",
    # Schön, dass du da bist.
    "stroke": "sh145:188 oe245:235 n103:210 _100:194 d68:193 a95:195 s88:201 d68:205 u157:228 _36:222 d51:215 a195:243 b85:198 I110:169 s101:159 t27:155",
    # Ha ha ha, das kitzelt!
    "tickle": "h90:208 a118:277 _66:232 h80:240 a130:313 _65:248 h88:245 a154:266 _139:213 d50:198 a97:217 s82:222 _40:234 k29:234 I119:276 _32:243 t20:247 s85:236 @82:199 l81:180 _28:169 t30:163",
    # English phrases use independent stress and timing.
    "hello_en": "h72:192 @80:205 l76:222 o156:256 u62:243 _145:195 a93:211 I61:199 m69:191 n68:210 u166:249 _33:216 k26:205 I112:172 _28:162 k28:161",
    "stroke_en": "a70:205 I56:214 m60:209 _25:192 g42:194 l62:219 ae173:254 d43:220 _60:212 i58:216 u95:207 r51:204 h78:215 i174:233 @62:187 r90:166",
    "tickle_en": "h64:240 a83:302 ah46:255 _59:232 h54:254 a106:315 ah58:236 _104:196 th60:196 ae135:236 t32:209 _31:196 t34:210 I130:263 _31:233 k32:221 @75:198 l79:183 z87:166",
}

REACTIONS = {
    "laugh": "air79:217 h53:231 a82:311 ah39:280 _43:258 h58:266 a90:327 ah56:262 _72:235 h61:249 a74:277 ah88:187 air87:152",
    "hmm": "m111:168 m145:194 _68:192 h41:196 @102:217 m143:309 m57:302",
    "yawn": "air176:141 ah154:151 a190:217 ah237:208 o173:157 u136:134 m134:122 air118:112",
    "sigh": "air109:199 ah123:189 ah164:149 @84:127 air205:112",
}

# Duration, pitch centre, pitch range, final glide, peak level.
STYLES = {
    "neutral": (1, 200, 1, 0, 1),
    "joy": (0.91, 225, 1.18, 12, 1.04),
    "curious": (1.02, 202, 0.88, 85, 1),
    "tired": (1.28, 166, 0.51, -29, 0.91),
    "sad": (1.13, 184, 0.82, -51, 0.93),
}


def render(line, style="neutral"):
    tempo, centre, span, glide, level = STYLES[style]
    rnd = random.Random(401)
    phones = []
    for token in ("_55:185 " + line + " _95:165").split():
        symbol = token.rstrip("0123456789:")
        duration, pitch = map(int, token[len(symbol) :].split(":"))
        phones.append((symbol, duration * 16, pitch))
    end = sum(n for _, n, _ in phones[:-1])
    elapsed = 0
    for i, (sym, length, pitch) in enumerate(phones):
        elapsed += length
        t = min(1, elapsed / end)
        contour = max(0, (t - 0.68) / 0.32) if style == "curious" else t * t
        hz = centre + span * (pitch - 200) + glide * contour
        if style == "joy":
            hz += 17 * math.sin(5 * math.pi * t)
        if style == "sad":
            hz += 4 * math.sin(14 * math.pi * t)
        stretch = tempo if PHONES[sym][4] < 0.5 or sym == "_" else 1
        phones[i] = (sym, round(length * stretch), max(105, min(385, hz)))
    samples = []
    phase = 0.0
    history = [[0.0, 0.0] for _ in range(3)]
    for index, (sym, length, pitch) in enumerate(phones):
        form = PHONES[sym]
        prev, _, start = phones[max(0, index - 1)]
        after = phones[min(index + 1, len(phones) - 1)][0]
        for j in range(length):
            u = j / length
            f = start + (pitch - start) * (1 - math.cos(math.pi * u)) / 2
            # Slow drift, small fluctuations and a breathier release.
            time_s = len(samples) / RATE
            f *= 1 + 0.009 * math.sin(31 * time_s) + 0.016 * math.sin(11 * time_s)
            phase = (phase + f / RATE) % 1
            noise = rnd.uniform(-1, 1)
            pulse = (math.exp(-phase * 13) - 1 / 13) * 2.8
            x = (1 - form[4]) * (pulse + (0.028 + 0.065 * u**3) * noise) + form[4] * noise
            edge = min(1, j / 80, (length - j) / 96)
            if sym in ("air", "ah"):
                edge *= 0.45 + 0.55 * math.sin(math.pi * u)
            if sym in ("k", "t"):
                edge *= math.exp(-u * 3)
            if form[4] >= 0.5:
                edge *= 0.49
            if sym in ("b", "d"):
                edge *= 0.28
                if j > length - 155:
                    x = noise * (1.8 if sym == "d" else 1.1)
                    edge = 0.9
            y = 0.0
            neighbor = prev if u < 0.5 else after
            blend = 0.5 * max(0, 1 - min(j, length - j) / 410)
            if neighbor in ("d", "b") and u < 0.5:
                blend = 0.9 * max(0, 1 - j / 640)
            if PHONES[neighbor][4] >= 0.5 or form[4] >= 0.5:
                blend = 0
            for k, (bw, gain) in enumerate(((95, 1), (135, 0.58), (205, 0.28))):
                freq = form[k] + blend * (PHONES[neighbor][k] - form[k])
                r = math.exp(-math.pi * (bw + 590 * form[4]) / RATE)
                angle = math.tau * freq / RATE
                a, b = history[k]
                value = (1 - r) * x * math.sin(angle) + r * (2 * math.cos(angle) * a - r * b)
                history[k] = [value, a]
                y += value * gain
            samples.append(math.tanh(4.0 * y * edge * form[3]))
    gain = 27600 * level / max(map(abs, samples))
    return struct.pack("<%dh" % len(samples), *(round(s * gain) for s in samples))


def generate(dest):
    dest.mkdir(parents=True, exist_ok=True)
    for name, line in REACTIONS.items():
        with wave.open(str(dest / (name + ".wav")), "wb") as w:
            w.setparams((1, 2, RATE, 0, "NONE", ""))
            w.writeframes(render(line))
    for style in STYLES:
        write_style(dest, style)


def write_style(dest, style):
    for name, line in LINES.items():
        if style != "neutral":
            name += "_" + style
        with wave.open(str(dest / (name + ".wav")), "wb") as w:
            w.setparams((1, 2, RATE, 0, "NONE", ""))
            w.writeframes(render(line, style))


if __name__ == "__main__":
    generate(Path(sys.argv[1]))
