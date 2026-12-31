# SPDX-License-Identifier: MPL-2.0
import unittest
from types import SimpleNamespace

from bridge import Bridge
from migrate import migrate
from nss import ROOT, catalog, generate, pairs, resolve, validate


class Tests(unittest.TestCase):
    def test_catalog(self):
        self.assertEqual(generate(), (ROOT / "core/NssCatalog.h").read_text())
        self.assertEqual(len(catalog()), 19)
        for m in catalog()[7:16]:
            self.assertFalse(m["permissions"])

    def test_denials(self):
        w = catalog()[3]
        self.assertFalse(resolve(w, ["display"], w["permissions"], "touch")["ready"])
        self.assertFalse(resolve(w, w["requires"], [], "touch")["ready"])
        self.assertFalse(resolve(w, w["requires"], w["permissions"], "voice")["ready"])
        self.assertEqual(
            resolve(w, w["requires"] + ["speech"], w["permissions"], "touch")["enabled"], ["speech"]
        )
        for delta in [
            dict(script="x"),
            dict(permissions=["all"]),
            dict(interfaces=["listen"]),
            dict(requires=["display", "display"]),
            dict(legacyBit=True),
            dict(id="../../x"),
        ]:
            with self.assertRaises(ValueError):
                validate(dict(w, **delta))
        with self.assertRaises(ValueError):
            pairs([("id", 1), ("id", 2)])

    def test_old(self):
        self.assertEqual(
            migrate("S2:1:3:0:0:-|-|-|-|-|")["instances"][1]["template"], "org.nookik.dice"
        )
        self.assertEqual(
            migrate("S3:9:8:12:0:Tea|-|-|-|-|")["instances"][0]["parameters"]["minutes"], 12
        )
        self.assertEqual(
            len(migrate("S4:7:511:25:1:1|2|3|4|5|6|T|Ö|A|B|C|3|Q|X|Y|Z|")["instances"]), 9
        )
        for bad in [
            "S3:1:512:0:0:-|-|-|-|-|",
            "S4:1:4:0:1:-|Q|A|B|C|0|Q|X|Y|Z|",
            "S2:1:0:0:0:Ö|-|-|-|-|",
        ]:
            with self.assertRaises(ValueError):
                migrate(bad)

    def test_bridge(self):
        seen = []
        b = Bridge.__new__(Bridge)
        b.policy = lambda m: (["display", "emotions", "speech"], ["emotions.write", "audio.speak"])
        b.message = lambda: SimpleNamespace(expression=SimpleNamespace())
        b.expression = SimpleNamespace(publish=lambda msg: seen.append(msg.expression.expression))
        b.send(catalog()[0], "touch", "set_expression", "happy")
        m = dict(
            catalog()[0],
            id="org.example.voice",
            requires=["speech"],
            interfaces=["say"],
            permissions=["audio.speak"],
        )
        b.goal = SimpleNamespace
        b.say = SimpleNamespace(
            server_is_ready=lambda: True, send_goal_async=lambda g, **kw: seen.append(g.input)
        )
        b.send(m, "touch", "say", "Hallo")
        self.assertEqual(seen, ["happy", "Hallo"])
        with self.assertRaises(ValueError):
            b.send(m, "touch", "say", "<gesture/>")
        with self.assertRaises(PermissionError):
            b.send(catalog()[3], "touch", "listen", "")
        b.policy = lambda m: ([], [])
        with self.assertRaises(PermissionError):
            b.send(m, "touch", "say", "no")


if __name__ == "__main__":
    unittest.main()
