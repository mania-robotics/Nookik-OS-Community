# SPDX-License-Identifier: MPL-2.0
import unittest

from compile_plan import bind, compile_plan
from migrate import migrate
from nss import DOC, catalog, load


class Plan(unittest.TestCase):
    def test_roundtrip(self):
        p = load(DOC / "example-plan.json")
        self.assertEqual(migrate(compile_plan(p))["instances"], p["instances"])
        for wire in ("S2:1:0:0:0:-|-|-|-|-|", "S4:7:511:25:1:1|2|3|4|5|6|T|Ö|A|B|C|3|Q|X|Y|Z|"):
            self.assertEqual(compile_plan(migrate(wire)), wire.replace("S2:", "S4:"))
        for bad in ["a|b", "ü" * 9, "<\n>", ""]:
            p["instances"][1]["parameters"]["title"] = bad
            with self.assertRaises(ValueError):
                compile_plan(p)

    def test_grants(self):
        m = dict(catalog()[10], id="org.example.tea", name="Tea timer")
        self.assertEqual(bind(m), "org.nookik.timer")
        for bad in [
            dict(permissions=["microphone.listen"]),
            dict(triggers=["touch"]),
            dict(requires=[]),
            dict(id="org.nookik.dice"),
        ]:
            with self.assertRaises(ValueError):
                bind(dict(m, **bad))


if __name__ == "__main__":
    unittest.main()
