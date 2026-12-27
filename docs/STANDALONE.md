# Nookik Installer 1.1.4 · Mini M02

Die internen Testpakete enthalten den Assistenten, das USB-Werkzeug und eine Firmwarevorlage für 4.4.0. Das GitHub-Quellarchiv enthält keine ausführbaren Programme, Schlüssel oder Firmwareabbilder. Python, Go, Arduino IDE und Arduino CLI sind auf dem Zielrechner nicht erforderlich. Benötigt werden ein aktueller Desktopbrowser und Zugriff auf den seriellen USB-Anschluss.

| Ziel | Paketkennung | Start nach dem Entpacken |
| --- | --- | --- |
| Windows x64 | windows-amd64 | Nookik.exe |
| macOS Apple Silicon | macos-arm64 | Nookik OS.app |
| macOS Intel | macos-amd64 | Nookik OS.app |
| Linux x64 | linux-amd64 | Nookik |
| Linux ARM64 | linux-aarch64 | Nookik |

Das Archiv vollständig entpacken und alle Dateien zusammenlassen. Systemschutz aktiviert lassen. Die internen Pakete sind ohne verifiziertes Herausgeberzertifikat und ohne Apple-Notarisierung gebaut. Eine Sicherheitsrichtlinie kann den Start verhindern. Der Assistent öffnet den Standardbrowser über eine lokale Adresse. Die [Anleitung zur älteren Quellversion](INSTALL.md) gilt nur für die separaten Python-Starter. Unter Linux die Rechte für die serielle Schnittstelle prüfen. Bei abweichendem Board, Flash-Verschlüsselung oder Secure Boot stoppen.

## Sicherung über USB oder einen Hub

1. Schließe nur den Mini an, beende serielle Monitore und wähle den neu erschienenen Anschluss. Bestätige das Modell und klicke auf **Mini auslesen**.
2. Lass das Kabel angeschlossen. Der Installer verwendet 115.200 Baud und liest 32 Blöcke mit je 512 KiB. Bei Fehlern halbiert er die betroffenen Blöcke bis auf 64 KiB und versucht bei Bedarf den ROM-Bootloader. Er prüft die Gerätekennung und vergleicht alle 16 MiB mit dem Flash.
3. Sobald **16 MB ausgelesen** erscheint, hast du 20 Minuten, um das Passwort zweimal einzugeben und **Sicherung verschlüsseln** zu wählen. Der Installer entschlüsselt die Datei zur Kontrolle und vergleicht sie byteweise.
4. Prüfe bei **Sicherung geprüft** den Anschluss und den Speicherort. Erst **Jetzt installieren** startet die Übertragung. Ohne Bestätigung innerhalb von fünf Minuten bleibt die Firmware unverändert. Unterbrich die Verbindung erst nach Abschluss. Bei einem Schreibfehler wird nicht automatisch erneut geschrieben.

Vor jedem Schreiben erzeugt der Assistent eine gerätespezifische TLS-Identität, prüft das verschlüsselte Backup und fragt erneut nach. Der Assistent benötigt für das Backup ein Passwort mit mindestens zwölf Zeichen. Sichere die angezeigte Datei und das Passwort getrennt. Temporäre Klartextdaten können nach einem Absturz verbleiben. Der Installer unterstützt keine automatische Rücksicherung. Nach der Installation Browser neu koppeln. Der Assistent prüft die geschriebenen Flash-Bereiche. Funktion und Anzeige des Geräts separat kontrollieren.

## Regression tests

Run `python3 tools/standalone/test_desktop.py` from the repository root with Go and Python installed. Tests use synthetic data in a temporary directory, with no device attached.

## Maintainer build

Only build in a disposable copy of tools/standalone. Use a fresh unsigned M02 application from the matching OS source build with its three supporting images. The template step removes the original PEM pair and fingerprint, and invalidates the image digest. Never distribute this intermediate file. The program generates a new P-256 key, a one-year certificate and a matching display fingerprint locally, then recomputes the ESP image checksum and SHA-256 digest. This is a USB provisioning path. It does not create signed OTA packages.

Use a Mac with Go 1.27.5, Python 3.12 and codesign. Put the five original [Espressif 5.3.1 assets](https://github.com/espressif/esptool/releases/tag/v5.3.1) named in tools.json into a separate cache. Their SHA-256 values come from the Arduino ESP32 package index. Set BUILD to the build directory, CACHE to the asset cache and OUT to a separate private output folder.

Prepare a separate source cache first. From the clean OS repository root run `python3 tools/source_candidate.py --cache "$CACHE"`. It verifies the source snapshot and the esptool source download. Return to the disposable module directory. See [distribution checks](DISTRIBUTION.md).

~~~sh
python3 template.py "$BUILD"
go mod download
go mod verify
go test -count=1 .
python3 package.py "$CACHE" "$OUT" OS
~~~

Run the packaged executable with --check for an offline integrity and personalization check without USB activity. Before external distribution, review all third-party notices, corresponding source availability for esptool and its dependencies, board testing, code signing and notarization. Use internal packages only until review is complete.
