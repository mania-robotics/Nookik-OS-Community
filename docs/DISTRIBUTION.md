# Weitergabe von Nookik OS 4.4.3

Diese Version stellt den Quellcode bereit. Beachte beim Bau eigener Pakete die Bedingungen der eingebundenen Komponenten. Geräteabbilder und Schlüssel gehören nicht in öffentliche Downloads.

## Quellstand und Nachweise

1. Im unveränderten Checkout `python3 tools/inventory.py --check` ausführen. Für jeden Build einen neuen Cache anlegen und die in [STANDALONE](STANDALONE.md) genannten fünf Werkzeuge hineinlegen.
2. `python3 tools/source_candidate.py --cache "$CACHE"` erzeugt Nookik-OS-source.zip aus dem Git-Index ohne Historie, Logo, Produktbild und PDF. Der Export enthält das aktualisierte Inventar, die Lizenz und Bauanleitungen. Das Skript bezieht das [esptool-Quellarchiv](https://pypi.org/project/esptool/5.3.1/#files) oder prüft eine vorhandene Kopie gegen die fest hinterlegte SHA-256-Summe.
3. Firmware und Installer aus demselben Stand bauen. Das OS-Paket prüft die Installerdateien gegen das Quellarchiv, legt beide Quellarchive bei und nennt die Fundstellen in START.txt. Die Zuordnung zum erzeugten Firmware-Image separat anhand von Buildprotokoll und Prüfsummen nachweisen. Nur vertrauenswürdige lokale Buildverzeichnisse verwenden.
4. Vor externer Verteilung die vollständigen Quellen und Bauskripte der tatsächlich eingebetteten esptool-Abhängigkeiten sowie Firmware-Bibliotheken abgleichen. Das Python-Quellarchiv allein belegt den Inhalt der vorkompilierten Helfer nicht. Keine automatische Freigabe durch den Export.

## Externe Komponenten

| Bestandteil | Nachweis und Grenze |
| --- | --- |
| Arduino ESP32 3.3.12 | [Lizenztext](../LICENSES/Arduino-ESP32-3.3.12.txt) aus [dem Release](https://github.com/espressif/arduino-esp32/blob/3.3.12/LICENSE.md). Einzelhinweise beachten. Für statisch verknüpfte LGPL-Anteile Quellen, Änderungen und eine geeignete Möglichkeit zum erneuten Linken bereitstellen. |
| ESP-IDF 5.5.5 | [Grundlizenz](../LICENSES/ESP-IDF-5.5.5.txt) aus [dem Release](https://github.com/espressif/esp-idf/blob/v5.5.5/LICENSE). Funkbibliotheken, Toolchain und Einzelkomponenten anhand der konkreten Binärdateien prüfen. 82 Archivnamen stimmen mit der Referenz-Map überein. Für 20 fehlen lokale Quellheader im [Inventar](DEPENDENCIES.md). |
| GFX 1.6.4 | [Adafruit-Hinweis](../LICENSES/Arduino-GFX.txt) stimmt mit der lokal installierten Fassung überein. Die Zuordnung der Herstelleränderungen ist offen. |
| esptool 5.3.1 | [GPL-Text](../LICENSES/esptool-5.3.1.txt) aus dem verifizierten Quellarchiv. Originale Lizenz und README des jeweiligen Helfers zusätzlich im Paket. |
| Go und Module | Die vier [Lizenztexte](../THIRD_PARTY_NOTICES.md) stimmen mit dem Modulcache überein. Bei Versionswechseln Buildinformationen und Hinweise je Ziel neu vergleichen. |
| Dokumentation | Logo, Produktbild und PDF laut Projektinhaber mit ChatGPT erstellt. Die Mac-Anleitung verwendet jetzt Vera und Vera Bold samt Lizenzseite. Die Herkunftsangabe erteilt keine pauschale Markenlizenz. |
