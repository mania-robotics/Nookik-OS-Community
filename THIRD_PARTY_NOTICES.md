# Third-party notices

The root MPL applies to original project files only. Preserve existing notices in upstream files and their corresponding licenses.

| Included material | Terms and origin |
| --- | --- |
| MiniFace/es8311.c, es8311.h, es8311_reg.h | Espressif Systems (Shanghai) CO LTD, Apache-2.0. See file headers and [Apache text](LICENSES/LICENSE-ES8311.txt). |
| MiniFace/MenuFont.h | Raster glyph data derived from Bitstream Vera, copyright Bitstream, Inc. 2003. [Font permission and conditions](LICENSES/LICENSE-Vera.txt). The font is not sold separately. |
| Board pin map | Hardware configuration for Waveshare M02. [Board reference](https://github.com/waveshareteam/ESP32-S3-Touch-AMOLED-1.75/tree/54816190c194c3a9cf612f85063899c89b18a776). No claim to upstream board software. |

## Separately installed dependencies

- [GFX Library for Arduino](https://github.com/moononournation/Arduino_GFX) 1.6.4. The installed package includes an Adafruit BSD two-clause notice reproduced in [LICENSES/Arduino-GFX.txt](LICENSES/Arduino-GFX.txt). The driver sources have no consistent SPDX labeling. Review vendor additions separately before redistributing this fork.
- [Arduino-ESP32](https://github.com/espressif/arduino-esp32) 3.3.12. The project carries [LGPL 2.1](https://www.gnu.org/licenses/old-licenses/lgpl-2.1.html) terms with component-specific exceptions. SPI and Wire have LGPL notices. WiFi and Network include mixed notices. Update contains Apache notices. ESPmDNS has MIT notices. ESP_I2S, Preferences, ArduinoOTA and Hash lack decisive file-level markers in the inspected sources. Do not infer MPL coverage.
- [ESP-IDF](https://docs.espressif.com/projects/esp-idf/en/latest/esp32/COPYRIGHT.html) 5.5.5 and toolchain. Apache-2.0 is the general IDF license. Components have independent terms. The local wpa_supplicant headers flagged by the scan explicitly offer a BSD alternative to GPLv2. This observation covers those headers only. Networking, radio blobs, crypto and runtime archives must be assessed separately for binary redistribution.
- OpenSSL CLI, Python, the compiler and Arduino CLI are local build tools. Their installations are not included.

## Distribution boundary

This repository ships source only. The inventory records build inputs, not blanket license clearance. Before binary distribution review the exact linked objects, vendor permissions, corresponding source, notices and LGPL relinking obligations. Never redistribute private builds containing per-device credentials. Provide recipients of MPL executables with access to the matching covered source under MPL 2.0. See [Mozilla's FAQ](https://www.mozilla.org/en-US/MPL/2.0/FAQ/).

## Community Voice

The bilingual OS prompts and four reactions are generated from the project's own procedural source. See [provenance and permissions](docs/COMMUNITY_VOICE.md). No third-party recordings or weights are bundled.

## Project branding

docs/media/logo.svg and docs/media/mini.jpg are Nookik brand materials used to illustrate the documentation. They are excluded from the source code license. No trademark or separate reuse permission is granted here.

## Standalone installer modules

The following notices are copied from the pinned Go modules. Include them when packaging the installer and review the exact dependency set of each platform build.

- [age v1.4.0](LICENSES/age@v1.4.0.txt)
- [hpke v0.4.0](LICENSES/hpke@v0.4.0.txt)
- [x/crypto v0.62.0](LICENSES/crypto@v0.62.0.txt)
- [x/sys v0.51.0](LICENSES/sys@v0.51.0.txt)
