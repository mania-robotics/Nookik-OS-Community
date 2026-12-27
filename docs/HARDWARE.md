# Mini M02 · Einkaufsliste / Parts list

| Menge / Qty | Komponente / Component | Auswahl / Selection |
|---|---|---|
| 1 | [Waveshare ESP32-S3-Touch-AMOLED-1.75 Standard](https://github.com/waveshareteam/ESP32-S3-Touch-AMOLED-1.75/tree/54816190c194c3a9cf612f85063899c89b18a776) | M02, 16 MB Flash, OPI PSRAM |
| 1 | USB-Datenkabel / USB data cable | Passend zur Platine / Match the board connector |
| Optional | Lautsprecher / Speaker | Nur nach Abgleich mit dem Board-Handbuch / Verify against the board manual |

Referenzziel für die Kompilierung. Kein Hardwaretest. Für den Desktop-Test ist kein Kauf nötig. Dot, Motoren und Akku sind nicht Teil dieses Builds.

The build uses ESP32 Arduino 3.3.12 and the vendor GFX Library for Arduino 1.6.4. Find Arduino_GFX_Library.h in the [vendor examples](https://github.com/waveshareteam/ESP32-S3-Touch-AMOLED-1.75/tree/54816190c194c3a9cf612f85063899c89b18a776/examples/arduino). Copy its containing library folder with library.properties into your Arduino sketchbook libraries directory. Verify the version. Check MiniFace/pin_config.h before adapting another board.
