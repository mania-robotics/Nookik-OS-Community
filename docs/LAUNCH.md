# Mania Robotics · Nookik OS 4.4.4

**Öffentliche Quellcode-Vorschau vom 27.12.2026 · Mini M02.** Rechteinhaber ist Heiko Mania. Diese Version dokumentiert den Quellstand. Die Random-Quizansicht zeigt die animierte Fragezeichenbox. Der Installer bleibt bei 1.1.4.

## Vom ersten Bild zum eigenen Quiz

1. Im Projektordner mit Python 3, C++17 und einer POSIX-Shell `sh tools/desktop.sh stroke tickle > face.ppm` ausführen. Alternativ die [fünf Sekunden lange Simulation](media/preview.mp4) ansehen. Sie zeigt die gerenderte Reaktion auf Streicheln und Kitzeln ohne echte Hardware.
2. Im [Quizbeispiel](../tests/quiz_example.cpp) die richtige Antwort von 1 auf 2 ändern und die Tests entsprechend anpassen. Mit `sh tools/check.sh` prüfen. Das Beispiel demonstriert die Punktevergabe im gemeinsamen Kern. Es installiert keinen Skill auf dem Gerät.
3. Vor dem ersten Flashen [Board](HARDWARE.md) prüfen und der [Anleitung](INSTALL.md) folgen. Gerätesicherung privat aufbewahren.

```mermaid
flowchart TD
  A[Desktop] --> C[Gemeinsamer Kern]
  B[Mini M02] --> C
  C --> D[Emotionen und Gesicht]
  C --> E[SkillRuntime]
  B --> F[Lokale Bedienung]
```

[Portierung](PORTING.md) · [Datenschutz](PRIVACY44.md) · [Lizenzregister](COMPLIANCE.md)

See [source delivery and remaining binary checks](DISTRIBUTION.md).

## Prüfumfang

Der Quellstand enthält den portablen Kern, den Mini-Port, den Simulator und den Installer-Quellcode. Die Tests simulieren USB-Zugriffe. Prüfe vor dem Flashen die genaue Boardvariante. Für Hinweise zur Weitergabe siehe [Lizenzregister](COMPLIANCE.md).

## Schrift und Abhängigkeiten

Mit Python 3.12, ReportLab 4.4.9 und Pillow 13.0.0 prüft `python3 tools/check_font.py` zuerst die Prüfsumme von VeraBd.ttf und den Lizenztext. Das Skript rendert die Zeichen 32 bis 255 in 20 und 28 Pixeln und vergleicht die vollständige Ausgabe mit MiniFace/MenuFont.h. Die installierte Schrift bleibt unverändert.

`python3 tools/source_candidate.py` erzeugt aus dem Git-Index ein separates temporäres Prüfverzeichnis, entfernt die drei nicht freigegebenen Dokumentationsmedien und ihre Verweise, baut das Inventar neu und prüft die Links. Die fünf esptool-Archivprüfsummen stammen aus tools/standalone/tools.json. Änderungen an Go-Modulen müssen auch bei der Paketierung und in den Lizenztexten nachvollzogen werden. Die automatischen Installertests simulieren Gerätezugriffe. Reale Tests an Windows, Linux und macOS sowie die Prüfung der externen Abhängigkeiten stehen separat aus.
