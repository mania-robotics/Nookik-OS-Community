# SPDX-License-Identifier: MPL-2.0
"""Build a second local web page and the device dictionary. No network calls."""

import gzip
import hashlib
import json
import re
import sys
from pathlib import Path

from security44 import page

here = Path(__file__).parent
out = Path(sys.argv[1])
words = json.loads((here / "english.json").read_text())
cards = json.loads((here / "quiz.en.json").read_text())
assert len(cards) == 40


def quote(s):
    return json.dumps(s, ensure_ascii=False)


def local_page(html):
    original = json.loads(html.split("const bank=")[1].splitlines()[0])
    assert [r[3] for r in original] == [r[3] for r in cards]
    html = re.sub("const bank=.*", lambda _: "const bank=" + quote(cards), html)
    table = {k.strip(): v.strip() for k, v in words.items()}

    def replace(m):
        key = m[0].strip()
        return m[0].replace(key, table[key]) if key in table else m[0]

    html = re.sub(r"""(?<=[>"'`])[^<>"'`{}$\n]{1,400}(?=[<"'`$])""", replace, html)
    html = html.replace(
        "if(phone){remote(n);return}",
        """if(phone){
    if(n===45&&window.speechSynthesis){
      if(speechSynthesis.speaking){speechSynthesis.cancel();return}
      const [,q,a]=bank[state[1]];read=true;speak(q+' '+a.join('. '));return
    }
    window.speechSynthesis?.cancel();remote(n);return
   }""",
    )
    if "new SpeechSynthesisUtterance(r.answer)" not in html:
        html = html.replace(
            "hint.textContent=audio&&!r.spoken?",
            """if(audio&&!r.spoken&&window.speechSynthesis){
        const msg=new SpeechSynthesisUtterance(r.answer);msg.lang='en-GB'
        speechSynthesis.cancel();speechSynthesis.speak(msg);hint.textContent=''
        }else hint.textContent=audio&&!r.spoken?""",
        ).replace(
            "$('#stop18').onclick=()=>send('stop')",
            "$('#stop18').onclick=()=>{window.speechSynthesis?.cancel();send('stop')}",
        )
    html = html.replace("/*map42*/[]", quote([words[k] for k in sorted(words)])).replace(
        "const bank=", "const bank=globalThis.bank42="
    )
    html = html.replace(
        ".lang='en-GB'",
        ".lang=document.documentElement.lang==='en'?'en-GB':document.documentElement.lang",
    )
    return (
        html.replace('lang="de"', 'lang="en"')
        .replace(" von ", " of ")
        .replace(" richtig.", " correct.")
        .replace("de-DE", "en-GB")
    )


ui = out / "WebUI.h"
data = ui.read_text().split("webUI[]={")[1].split("}")[0]
html = gzip.decompress(bytes(map(int, re.findall(r"\d+", data)))).decode()
prefix44 = ui.read_text().split("const unsigned char webUI[]=")[0]
assert "webUI[]=" not in prefix44
de, dehash = page(html, False)
en, enhash = page(local_page(html), True)
with ui.open("w") as f:
    f.write(prefix44)
    for name, text, digest in [("webUI", de, dehash), ("webEN", en, enhash)]:
        f.write(
            "const unsigned char "
            + name
            + "[]={"
            + ",".join(map(str, gzip.compress(text.encode(), mtime=0)))
            + "};\n"
        )
        f.write("constexpr char " + name + 'Hash[]="' + digest + '";\n')
if len(sys.argv) > 2:
    raise SystemExit(0)

with (out / "Language.h").open("w") as f:
    print('#pragma once\n#include "QuizBank.h"\n#define NOOKIK_LANGUAGE 1', file=f)
    print("namespace Quiz {static const Card englishCards[40]={", file=f)
    for cat, text, answers, key in cards:
        print(
            "{"
            + quote(cat)
            + ","
            + quote(text)
            + ",{"
            + ",".join(map(quote, answers))
            + "},"
            + str(key)
            + "},",
            file=f,
        )
    print("};}", file=f)
    schema = hashlib.sha256(("NK42" + quote(sorted(words)) + quote(cards)).encode()).digest()[:16]
    print(
        "constexpr unsigned packWords="
        + str(len(words))
        + ";\nconstexpr uint8_t packSchema[]={"
        + ",".join(map(str, schema))
        + "};",
        file=f,
    )
    print('#include "Pack42.h"', file=f)
    print("inline const char* localText(const char* s){if(!englishVoice||!s)return s;", file=f)
    print("static const char* const entries[][2]={", file=f)
    for k, v in sorted(words.items()):
        print("{" + quote(k) + "," + quote(v) + "},", file=f)
    print(
        """};
    int left=0,right=sizeof(entries)/sizeof(entries[0]);
    while(left<right){
      int mid=(left+right)/2;
      int cmp=strcmp(s,entries[mid][0]);
      if(!cmp)return Pack42::text(mid,entries[mid][1]);
      if(cmp<0)right=mid;else left=mid+1;
    }
    return s;
    }""",
        file=f,
    )
