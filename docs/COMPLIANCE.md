# Nookik OS 4.4.4 · Herkunft und Lizenzen / Provenance and licensing

**DE** · Dies ist eine Quellcode-Vorschau. Die [MPL 2.0](../LICENSE) gilt für den entsprechend gekennzeichneten Projektcode. Abweichende Hinweise bleiben erhalten. Die [Lizenzübersicht](../THIRD_PARTY_NOTICES.md) und die [Komponentenliste](DEPENDENCIES.md) unterscheiden mitgelieferte Dateien und externe Build-Eingaben. Nookik Social und die privaten Stimmen gehören nicht zu diesem Paket.

**EN** · This source preview covers original code under MPL 2.0. Preserve file-specific notices. External build inputs retain their own terms. Neither proprietary Social services nor private recordings are included.

## Quellenregister / Source register

| Path | Origin and evidence | Scope |
|---|---|---|
| MiniFace/es8311.c, es8311.h, es8311_reg.h | Espressif Systems, SPDX headers | [Apache 2.0](../LICENSES/LICENSE-ES8311.txt) |
| MiniFace/MenuFont.h | Bitstream Vera raster glyphs identified by file header | [Font terms](../LICENSES/LICENSE-Vera.txt). VeraBd.ttf from ReportLab 4.4.9. [Reproduction](LAUNCH.md) verified byte for byte. |
| tools/face-data.h | Five facial textures. Project owner identifies ChatGPT, November 2026. | Heiko Mania authorized all five textures under [MPL 2.0](../LICENSE) on 2026-12-27. See fingerprints below. |
| Not included · docs/media/logo.svg, docs/media/mini.jpg | Project owner identifies ChatGPT, November 2026. | Project branding. See [brand guidance](BRAND.md). |
| Not included · docs/Nookik-Mini-Installation-DE.pdf | ChatGPT-assisted manual per project owner, including OS renderer screenshots. Rebuilt with Bitstream Vera and an embedded font notice. Uses the facial textures above. | Documentation. No additional permission for independent extraction of branding or artwork. |
| tools/community.py | [Community Voice 1.2](COMMUNITY_VOICE.md), procedural generation in DE and EN | MPL 2.0 source. External recordings supplied by users are outside this inventory. |

Die Angaben zu ChatGPT stammen vom Projektinhaber. Generierungsprotokolle, Ausgangsbilder und damalige Nutzungsbedingungen sind nicht im Repository hinterlegt. Vor öffentlicher Freigabe prüfen und Belege separat aufbewahren. The attribution is owner-reported, not independent evidence of exclusive rights.

## Build and release review

- [Machine-readable inventory](sbom.cdx.json) covers the repository, named build inputs and linker references from the recorded M02 build. Regenerate with `python3 tools/inventory.py`. Check with `python3 tools/inventory.py --check`. Source hashes exclude the inventory itself. No complete binary dependency graph is claimed.
- [Waveshare GFX 1.6.4](https://github.com/waveshareteam/ESP32-S3-Touch-AMOLED-1.75/tree/54816190c194c3a9cf612f85063899c89b18a776/examples/arduino/libraries/GFX_Library_for_Arduino) includes license.txt. Its Git blob 7492e93a134119acae08098a6f7fe1e81d1b3122 matches [the copy here](../LICENSES/Arduino-GFX.txt). The match covers that notice, not all vendor additions. The header scan left 208 files unclassified.
- Before a binary release, regenerate the inventory from the actual linked build. Resolve unclassified drivers, SDK and toolchain terms. Review applicable source, relinking and notice requirements. Retain the matching source revision and build instructions. Never distribute device builds containing credentials.
- Vor der Gerätefreigabe sind außerdem Installation, Wiederherstellung und Updates am M02 zu testen. No hardware certification or legal clearance is implied.

The portable installer downloads [pyrage 1.3.0](https://pypi.org/project/pyrage/1.3.0/) separately (MIT per package metadata). It is not linked into the firmware.

## Mania Robotics · © 2026 Heiko Mania

Heiko Mania hat die fünf Gesichtsgrafiken am 27.12.2026 unter MPL 2.0 freigegeben. Diese Freigabe umfasst ausschließlich die fünf Texturen. Für Logo, Produktbild und PDF gelten die separaten Angaben oben.

SHA-256 over RGB565 values in array order, two bytes per pixel, little endian.

| Texture | SHA-256 |
| --- | --- |
| tex0 | 696718937892cdee9aca6533dbb49859c6b501b81eff15c6a87d6102293ac539 |
| tex1 | 47eda3db6e02293adb0097d1d7469ca78a08ab68621d48bc13c03c4fa11db9b1 |
| tex2 | 80cbf71f57ca5c75c922a39b4124a85cddeece0aea7ac1d7b61b03b382f52bb2 |
| tex3 | 7e203e5d92874a6412daa6d033789b014246999857bcfa45de256fb9874fbabf |
| tex4 | cb8ffbe6625656f7185bc7c94cea202b54b21df8b2530ad8a71d24bf0b373a72 |
