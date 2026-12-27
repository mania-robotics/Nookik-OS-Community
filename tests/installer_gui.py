# SPDX-License-Identifier: MPL-2.0
import http.client
import os
import sys
import tempfile
import threading
import unittest
from pathlib import Path
from unittest.mock import patch

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
import installer as gui
import mini


class Tests(unittest.TestCase):
    def test_ports(self):
        self.assertEqual(
            gui.ports(
                "COM7 USB\n/dev/ttyACM0 unknown\n/dev/cu.usbmodem12 USB\n/dev/cu.Bluetooth USB\nCOM1x"
            ),
            ["/dev/cu.usbmodem12", "/dev/ttyACM0", "COM7"],
        )

    def test_http(self):
        with gui.Local(("127.0.0.1", 0), gui.Handler) as s:
            s.host = "127.0.0.1:" + str(s.server_port)
            for key, origin, status in [
                ("bad", "http://" + s.host, 403),
                (gui.token, "https://invalid.example", 403),
                (gui.token, "http://" + s.host, 200),
            ]:
                t = threading.Thread(target=s.handle_request)
                t.start()
                c = http.client.HTTPConnection(s.host, timeout=4)
                c.request(
                    "POST", "/api", '{"action":"status"}', {"X-Session": key, "Origin": origin}
                )
                res = c.getresponse()
                self.assertEqual(res.status, status)
                res.read()
                c.close()
                t.join()

    def test_order(self):
        for case in ("cancel", "swap", "short", "ok", "private"):
            with tempfile.TemporaryDirectory() as d:
                home = Path(d)
                tool = (
                    home
                    / "packages/esp32/tools/esptool_py/5.3.1"
                    / ("esptool.exe" if os.name == "nt" else "esptool")
                )
                tool.parent.mkdir(parents=True)
                tool.touch()
                log = []

                def run(cmd, *a, **kw):
                    if a[0] == "compile":
                        build = a[-2]
                        build.mkdir()
                        for _, name in mini.PARTS:
                            (build / name).write_bytes(b"test")
                        return
                    log.append(a[4])
                    if a[4] == "flash-id":
                        suffix = "ff" if case == "swap" and len(log) > 3 else "00"
                        return "MAC: 12:34:56:78:90:" + suffix + "\nDetected flash size: 16MB"
                    if a[4] == "read-flash":
                        a[-1].write_bytes(bytes(1 if case == "short" else mini.SIZE))

                def confirm(path):
                    self.assertTrue(path.is_file())
                    return case != "cancel"

                with (
                    patch.dict(os.environ, ARDUINO_DIRECTORIES_DATA=d),
                    patch.object(Path, "home", return_value=home),
                    patch.object(mini, "prepare") as prep,
                    patch.object(mini, "run", run),
                ):
                    try:
                        mini.install(
                            "cli",
                            "COM7",
                            case == "private",
                            lambda: "example only",
                            confirm,
                            gui.progress,
                        )
                    except SystemExit as exc:
                        self.assertEqual(
                            str(exc),
                            {
                                "swap": "Device changed",
                                "short": "Backup size mismatch",
                                "cancel": "Cancelled",
                            }[case],
                        )
                    self.assertEqual(prep.call_args.args[1], case == "private")
                    if case in ("ok", "private"):
                        self.assertEqual(log[-2:], ["write-flash", "verify-flash"])
                    else:
                        self.assertNotIn("write-flash", log)


if __name__ == "__main__":
    unittest.main()
