# SPDX-License-Identifier: MPL-2.0
"""Compile a complete NSS template plan to a bounded S4 packet. No transport."""

import sys
from pathlib import Path

from migrate import migrate
from nss import catalog, load, validate


def bind(manifest):
    m = validate(manifest)
    ref = next((x for x in catalog()[7:16] if x["template"] == m.get("template")), None)
    if (
        not ref
        or m.get("components")
        or m.get("interfaces")
        or m["permissions"]
        or m["optional"]
        or set(m["requires"]) != set(ref["requires"])
        or set(m["triggers"]) != set(ref["triggers"])
    ):
        raise ValueError("not representable by a fixed M02 template")
    if m["id"].startswith("org.nookik.") and m != ref:
        raise ValueError("reserved namespace")
    return ref["id"]


def compile_plan(plan):
    if (
        set(plan) - {"revision", "specVersion", "instances", "source"}
        or plan.get("specVersion") != "1.0"
    ):
        raise ValueError("plan")
    rev = plan["revision"]
    if (
        type(rev) is not int
        or not 1 <= rev <= 999999999
        or type(plan["instances"]) is not list
        or len(plan["instances"]) > 9
    ):
        raise ValueError("revision or count")
    byid = {m["id"]: m["legacyBit"] for m in catalog()[7:16]}

    def number(v):
        if type(v) is not int:
            raise ValueError("number")
        return str(v)

    def text(v):
        if type(v) is not str or "|" in v:
            raise ValueError("delimiter")
        return v

    mask = 0
    minutes = answer = "0"
    title = "-"
    quiz = ["-"] * 4
    extra = []
    wheel = []
    for item in plan["instances"]:
        if set(item) != {"template", "parameters"}:
            raise ValueError("fields")
        bit = byid[item["template"]]
        if mask & bit:
            raise ValueError("duplicate template")
        mask |= bit
        p = item["parameters"]
        if bit == 8:
            minutes = number(p["minutes"])
            title = text(p["title"])
        elif bit == 256:
            wheel = [text(x) for x in p["labels"]]
        elif bit == 4:
            for i, q in enumerate(p["questions"]):
                data = [text(q["question"])] + [text(x) for x in q["options"]]
                if len(data) != 4:
                    raise ValueError("options")
                if i == 0:
                    quiz = data
                    answer = number(q["answer"])
                else:
                    extra.extend([number(q["answer"])] + data)
    packet = f"S4:{rev}:{mask}:{minutes}:{answer}:" + "|".join(wheel + [title] + quiz + extra) + "|"
    # Parsing back also rejects unrepresentable fields, excess bytes and invalid UTF-8 ranges.
    if migrate(packet)["instances"] != sorted(plan["instances"], key=lambda x: byid[x["template"]]):
        raise ValueError("lossy encoding")
    return packet


if __name__ == "__main__":
    plan = load(Path(sys.argv[1]))
    sys.stdout.write(compile_plan(plan))
