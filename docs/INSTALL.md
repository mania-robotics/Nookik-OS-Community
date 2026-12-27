# Mini M02 über USB installieren

Nur für Waveshare ESP32-S3-Touch-AMOLED-1.75 Standard mit 16 MB Flash. Prüfe die Modellbezeichnung auf der Platine. Bei abweichendem Modell, Secure Boot oder Flash-Verschlüsselung hier stoppen. Die Modellabfrage ersetzt keine Sichtprüfung.

[Installer 1.1.4 ohne vorherige Python- oder Arduino-Einrichtung](STANDALONE.md)

## Grafischer Installer 1.0

Lade das gesamte Projekt herunter und entpacke es. Die Startdateien brauchen die übrigen Ordner. Der Assistent öffnet sich im Standardbrowser dieses Computers. Der lokale Dienst lauscht nur auf 127.0.0.1. Lass das Startfenster geöffnet und teile den lokalen Link nicht.

| System | Startdatei im Ordner tools |
| --- | --- |
| Windows x64 | Nookik.cmd doppelklicken |
| macOS | Nookik.command doppelklicken |
| Ubuntu | Nookik.sh als Programm ausführen |

Voraussetzungen sind Python 3.12 mit venv, OpenSSL 3, Arduino CLI, ESP32-Core 3.3.12 und Waveshare GFX 1.6.4. Falls sie fehlen, folge den Abschnitten 1 und 2 unten. Die Python-Umgebung und pyrage richtet der Starter selbst ein. Beim ersten Start ist Internet nötig. Fehlen Ausführungsrechte nach dem Entpacken, starte im Projektordner mit `sh tools/Nookik.sh` oder `sh tools/Nookik.command`. Keine Systemschutzfunktionen deaktivieren.

1. Mini verbinden, **Erneut suchen** wählen und den passenden USB-Anschluss auswählen. Modell auf der Platine prüfen und bestätigen.
2. Neues Sicherungspasswort zweimal eingeben und **Sicherung erstellen** wählen. Das Board kann beim Auslesen neu starten. Der Installer erstellt den Build, liest den Flash und prüft das verschlüsselte Backup. Das Passwort sicher verwahren.
3. Pfad der Sicherung und Anschluss prüfen. Erst **Jetzt installieren** schreibt die Firmware. Bei Abbruch oder nach fünf Minuten ohne Bestätigung bleibt die bisherige Firmware erhalten. Während der Übertragung niemals das Kabel abziehen.
4. Nach **Installation geprüft** Display und Touch kontrollieren, Browser erneut koppeln und **Beenden** wählen. Bei Prüffehlern Backup behalten. Die Bestätigung prüft Flash-Inhalte, keine Displayfunktionen.

## 1 · Werkzeuge

Installiere [Python 3.12](https://www.python.org/downloads/), [Arduino CLI 1.6.0](https://github.com/arduino/arduino-cli/releases/tag/v1.6.0) und OpenSSL 3. Öffne ein Terminal im entpackten Nookik-OS-Ordner. Dort müssen MiniFace und tools liegen. Nutze ein verschlüsseltes lokales Laufwerk ohne Cloud-Synchronisierung.

### Windows 10/11 x64 · PowerShell

Installiere Git für Windows mit OpenSSL und füge den Ordner mit arduino-cli.exe zum Benutzer-PATH hinzu. Bei Standardinstallation von Git gelten diese Befehle.

~~~powershell
$env:Path = "C:\Program Files\Git\usr\bin;$env:Path"
py -3.12 -m venv "$HOME\nookik-venv"
$env:Path = "$HOME\nookik-venv\Scripts;$env:Path"
~~~

### Linux · Ubuntu 24.04 x64

~~~sh
sudo apt install python3-venv openssl
python3 -m venv "$HOME/nookik-venv"
. "$HOME/nookik-venv/bin/activate"
~~~

Bei fehlendem Zugriff auf den seriellen Port prüfe die Gruppe mit ls -l /dev/ttyACM0. Gehört er dialout, nutze sudo usermod -aG dialout "$USER" und melde dich neu an. Aktiviere die Umgebung danach erneut. Starte den Installer als normaler Benutzer.

### macOS · Terminal mit Homebrew

~~~sh
brew install python@3.12 openssl@3
export PATH="$(brew --prefix openssl@3)/bin:$PATH"
python3.12 -m venv "$HOME/nookik-venv"
. "$HOME/nookik-venv/bin/activate"
~~~

## 2 · Ab hier auf allen Systemen gleich

~~~sh
openssl version
python -m pip install --only-binary=:all: --require-hashes -r tools/installer-requirements.txt
python tools/mini.py test
arduino-cli core update-index
arduino-cli core install esp32:esp32@3.3.12
arduino-cli config get directories.user
~~~

Der Test bereitet die Firmware vor und vergleicht 16 MB Testdaten nach Verschlüsselung und Entschlüsselung. Lade das [Waveshare-Archiv](https://github.com/waveshareteam/ESP32-S3-Touch-AMOLED-1.75/archive/54816190c194c3a9cf612f85063899c89b18a776.zip) herunter. Entpacke es und kopiere aus examples/arduino/libraries den gesamten Ordner GFX_Library_for_Arduino (1.6.4) in den Unterordner libraries des angezeigten Benutzerverzeichnisses. Falls der Pfad leer bleibt, prüfe die Ausgabe von arduino-cli config dump. Keine vorhandene Bibliothek überschreiben.

## 3 · Anschluss prüfen und installieren

Schließe serielle Monitore. Führe diesen Befehl einmal ohne und einmal mit angeschlossenem Board aus.

~~~sh
python tools/mini.py check
~~~

Wähle nur den neu hinzugekommenen Port. Ersetze den Beispielport in genau einer Zeile.

| System | Befehl |
| --- | --- |
| Windows | `python tools/mini.py install --port COM5` |
| Linux | `python tools/mini.py install --port /dev/ttyACM0` |
| macOS | `python tools/mini.py install --port /dev/cu.usbmodem11301` |

Bei abweichendem Arduino-Datenordner setze ARDUINO_DIRECTORIES_DATA auf das Verzeichnis mit packages. Bestätige das Modell mit M02. Wähle ein eigenes langes Sicherungspasswort (mindestens 12 Zeichen) und verwahre es getrennt. Erst nach erfolgreichem Backup und Eingabe von INSTALL beginnt der Schreibvorgang. Kabel bis zum Abschluss angeschlossen lassen. Prüfe Display und Touch, kopple den Browser neu und vergleiche den Zertifikatsfingerabdruck. Der Standardbuild erlaubt nur USB-Updates.

## 4 · Sicherung

Unter deinem Benutzerordner liegt Nookik-…/backup.bin.age. Kopiere die verschlüsselte Datei auf einen zweiten Datenträger. Ein vergessenes Passwort ist nicht wiederherstellbar. Der Befehl unten erzeugt eine sensible Klartextkopie daneben, ohne das Gerät zu beschreiben. Ersetze den Pfad und schütze die Kopie. Eine Wiederherstellung am Gerät wurde nicht getestet.

~~~sh
python tools/mini.py unpack --file "Pfad/backup.bin.age"
~~~

Das separate Mac-Skript verwendet das Apple-Format Mini.aar. Für den Wechsel zwischen Betriebssystemen verwende von Anfang an mini.py. Temporäre Klartextdaten können nach Abbrüchen zurückbleiben. Der optionale Befehl build lässt den privaten Build im angezeigten Ordner liegen. Stelle unter Windows per NTFS-Berechtigungen sicher, dass nur dein Konto auf Schlüssel, Arbeitsordner und Sicherungen zugreifen kann.
