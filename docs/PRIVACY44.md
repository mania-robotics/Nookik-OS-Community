# Nookik OS 4.4.0 · Sicherheit und Datenschutz

## Am Mini

1. Aktualisiere zunächst per USB und prüfe den neuen Zertifikatsfingerabdruck. Geräte mit älterer Firmware prüfen die neue OTA-Signatur noch nicht. Alte Browserkopplungen werden beim Wechsel von 4.3 nicht übernommen.
2. Unter https://nookik.local den angezeigten Code eingeben. Standard ist die Sitzung des Browsers. Browser mit Sitzungswiederherstellung können diese wiederherstellen. „Auf diesem Gerät merken“ nur auf eigenen Geräten aktivieren. Eine neue Kopplung ersetzt die vorherige.
3. „Hier abmelden“ löscht den lokalen Zugang und fordert beim erreichbaren Mini den Widerruf an. Bei Verbindungsfehlern zusätzlich unter Einstellungen → Funk-Update → Datenschutz → Kopplung löschen widerrufen. Browserdaten auch auf anderen Geräten manuell entfernen.
4. Zum Weitergeben unter Datenschutz die Werkseinstellungen wählen. Zwei Sekunden warten, dann bewusst „Jetzt löschen“ antippen. Die Stromversorgung bis zum Neustart sicherstellen. Der Mini löscht NVS einschließlich WLAN und beider Build-Profile sowie SPIFFS und Crash-Daten auf der M02-Partitionierung. Ein dunkelroter Bildschirm weist auf einen Speicherfehler hin. Bei nicht abgeschlossenem Reset das Gerät nicht weitergeben.
5. Cloud-Konto, externe Backups, der gerätespezifische TLS-Schlüssel im Firmware-Image und ältere App-Partitionen bleiben erhalten. Vor einem Eigentümerwechsel auch serverseitig entkoppeln und mit frisch erzeugten Geräteschlüsseln vollständig neu provisionieren. Keine Garantie einer forensischen Löschung.

## Mac

Die Mac-Installationshilfe legt Build und Flash-Sicherung in einem passwortgeschützten Apple-Archiv Mini.aar ab. Vor dem Flashen werden Sicherung und App probeweise entpackt und bytegenau verglichen. Das Passwort kann nicht wiederhergestellt werden. Für Apple Archive liegen die Daten und kurzzeitig auch das Passwort in einem nur für den Benutzer zugänglichen temporären Verzeichnis. Bei normalem Ende wird es entfernt. Bei Stromausfall können Reste zurückbleiben. FileVault verwenden. Die Datei backup.sha256 enthält den Vergleichswert für backup.bin. Der Archivtest ersetzt keinen Wiederherstellungstest am Gerät. Ein direktes tools/build.sh erzeugt weiterhin ein privates temporäres Verzeichnis. Verwende dafür ein geschütztes Laufwerk.

## Profiles and signed application updates

| Build | Wireless updates | New local language imports |
|---|---|---|
| maker, default | USB only without key. Signed OTA when provisioned. | Signed or trusted manual file |
| managed | Requires an OTA public key at build time | Signed handoff only |

These are software profiles, not a production certification. Existing settings and installed language data are preserved during ordinary upgrades. Provision managed devices from a clean state.

### Owner setup on a trusted workstation

Use an independent key pair per device or controlled deployment. Keep firmware, language and TLS keys separate. Do not copy the same device build to multiple robots. Store private keys outside source control, preferably encrypted offline. Use the existing key when updating. Losing the signing key requires physical recovery.

Example for a new identity on an encrypted volume. The directory must not already exist. Stop on any error.

```sh
set -e
umask 077
keys="$HOME/Nookik-M02-update-keys"
mkdir "$keys"
openssl genpkey -algorithm EC -pkeyopt ec_paramgen_curve:prime256v1 -aes-256-cbc -out "$keys/sign.pem"
openssl pkey -in "$keys/sign.pem" -pubout -out "$keys/verify.pub"
export NOOKIK_PROFILE=managed
export NOOKIK_OTA_PUBLIC_KEY="$keys/verify.pub"
sh tools/build.sh
```

Only the public key goes into the firmware. Keep the whole output private. Install the initial image over USB. For subsequent updates build again with the same profile and verification key. Replace APP_DIR below with the printed private build directory.

```sh
python3 tools/sign-ota.py "APP_DIR/build/MiniFace.ino.bin" "$keys/sign.pem" "$keys/verify.pub"
```

Use the .signed.bin application with the Arduino ESP32 3.3.12 OTA uploader in the local three-minute window. Never use a merged flash image for OTA. The updater uses ArduinoOTA setSignature and Update with UPDATE_SIGN, SHA-256 and ECDSA P-256. A successful update changes the freshly generated TLS certificate. Compare its fingerprint with the local build log.

This does not enforce secure boot, hardware flash encryption, anti-rollback or a signed USB boot chain. No eFuses are programmed. Test signed update acceptance, rejection of modified images, reset, browser revocation and backup restoration on dedicated hardware before deployment. Do not post passwords or diagnostics containing private data.

[Windows, Linux and macOS installer with encrypted flash backup](INSTALL.md) · tools/mini.py · 4.4.0
