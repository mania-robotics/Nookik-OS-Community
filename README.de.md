# Nookik OS 11.1.0-rc1

[Skill-Standard und Migration](docs/nss/README.md) · NSS 1.0 RC

Ein Begleiter für den ESP32-S3 Mini M02. Probiere Streicheln und Kitzeln im Desktop-Simulator aus.

[English](README.md) · [Simulation ansehen](docs/media/preview.mp4) · [Erster Skill](tests/quiz_example.cpp) · [Freigabestand](docs/LAUNCH.md)

**Mania Robotics** · © 2026 Heiko Mania · [MPL 2.0](LICENSE) · [Details](docs/COMPLIANCE.md)

**Öffentliche Quellcode-Vorschau.** Mit der [Installationsanleitung](docs/INSTALL.md) erstellst du deine eigene Firmware. Fertige Firmware und Installationspakete sind hier nicht enthalten. [Installer selbst bauen](docs/STANDALONE.md).

[Sicherheit und Datenschutz](docs/PRIVACY44.md) · Nach dem Update bitte neu koppeln. Standardmäßig ist nur USB aktiv. Funk-Updates erfordern einen eingerichteten Firmware-Prüfschlüssel.

**Quellcode-Vorschau · Mini M02**  ·  [Lizenz und Herkunft](docs/COMPLIANCE.md) · [Stückliste](docs/sbom.cdx.json) · [Sicherheit](SECURITY.md)

Für Tests im eigenen WLAN. Die Anleitung erzeugt eine individuelle Firmware samt Schlüssel. Gib weder das Image noch die Sicherung weiter. Das OS enthält keinen Social-Dienst.

[Windows · Linux · macOS](docs/INSTALL.md)

Fragen zur Installation, zur Hardware oder zu Skills? Im [Forum von Nookik Social](https://nookik.com/social/forum.php) kannst du nach Lösungen suchen und deine Frage stellen.

[English](README.md) · [Hardware](docs/HARDWARE.md) · [Entwicklungsplan](ROADMAP.md)

Nookik reagiert auf Streicheln und Kitzeln. Seine Stimmung beeinflusst den Gesichtsausdruck. Uhr, Quiz und persönliche Routinen laufen lokal. Für die freien Funktionen brauchst du kein Social-Konto.


Das Bild zeigt ein Produktkonzept mit optionalem Körper. Der Referenzbuild unterstützt das Displaymodul M02. Die Hardwareabnahme steht aus.

## Ohne Roboter ausprobieren

Entpacke den Quellcode. Öffne ein Terminal im Ordner mit dieser Datei. Für den Test brauchst du Python ab 3.10 und einen C++17-Compiler.

```sh
sh tools/check.sh
sh tools/desktop.sh stroke tickle > face.ppm
```

Öffne face.ppm mit einem Bildbetrachter. Das Einzelbild zeigt die Ausgabe des Renderers.

## Für den Mini bauen

1. Gleiche die genaue Platine mit der [Einkaufsliste](docs/HARDWARE.md) ab. Installiere Arduino CLI, OpenSSL 3 und die dort verlinkte GFX-Bibliothek.
2. Installiere den ESP32-Kern mit `arduino-cli core install esp32:esp32@3.3.12`.
3. Starte `sh tools/build.sh`. Das Skript meldet den temporären Build-Ordner und den Zertifikatsfingerabdruck. Es flasht kein Gerät.
4. Bewahre das Ergebnis privat auf. Jeder Build enthält einen eigenen TLS-Schlüssel. Prüfe vor dem Flashen Platine, Partitionen und Sicherung. Verwende für Tests ein Ersatzgerät.

## Sprachen und Grenzen

Unter https://nookik.local kannst du nach der Kopplung Deutsch oder Englisch wählen. Bestätige eine [signierte Sprachübergabe](docs/LANGUAGE_SYNC.md) im lokalen Netz. Importiere unsignierte Dateien nur aus eigener vertrauenswürdiger Quelle. Eigene Sprachaufnahmen bleiben getrennt.

Die proprietäre Social-Anbindung fehlt im OS-Build. Einzelne Menüpunkte sind daher inaktiv. Für eigene Boards gibt es den [Portierungsleitfaden](docs/PORTING.md).

[Mozilla Public License 2.0](LICENSE) · [Drittanbieter und Medien](THIRD_PARTY_NOTICES.md) · [Sicherheit](SECURITY.md)
