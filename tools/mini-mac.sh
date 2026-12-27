#!/bin/bash
# SPDX-License-Identifier: MPL-2.0
set -euo pipefail
umask 077
cd "$(dirname "$0")/.."
fail(){ echo "$1" >&2; exit 1; }
cli="/Applications/Arduino IDE.app/Contents/Resources/app/lib/backend/resources/arduino-cli"
tool="$HOME/Library/Arduino15/packages/esp32/tools/esptool_py/5.3.1/esptool"
lib="$HOME/Documents/Arduino/libraries/GFX_Library_for_Arduino"
echo "Nookik OS 4.4.4  |  Mini M02"
[[ -x "$cli" ]] || fail "Arduino IDE 2 in Programme installieren."
if [[ ${1:-} == setup ]]; then
 "$cli" core update-index
 "$cli" core install esp32:esp32@3.3.12
 exit
fi
[[ -x "$tool" ]] || fail "ESP32-Paket oder esptool 5.3.1 fehlt."
grep -q '^version=1\.6\.4' "$lib/library.properties" || fail "GFX 1.6.4 fehlt."
export PATH="/opt/homebrew/opt/python@3.12/libexec/bin:/usr/local/opt/python@3.12/libexec/bin:$PATH"
python3 -c 'import sys; assert sys.version_info >= (3,10)' || fail "Python ab 3.10 installieren."
export PATH="/opt/homebrew/opt/openssl@3/bin:/usr/local/opt/openssl@3/bin:$PATH"
[[ $(openssl version) == OpenSSL\ 3* ]] || fail "OpenSSL 3 fehlt."
[[ -x /usr/bin/aa ]] || fail "Apple Archive fehlt."
echo "Werkzeuge bereit."
[[ ${1:-} != check ]] || exit 0
[[ $# == 0 ]] || fail "Unbekannte Option."
echo "Nur das M02 per USB anschließen."
shopt -s nullglob
ports=(/dev/cu.usbmodem*)
[[ ${#ports[@]} == 1 ]] || fail "Genau ein USB-Modem erforderlich."
esp(){ "$tool" --chip esp32s3 --port "${ports[0]}" "$@"; }
info=$(esp flash-id)
echo "$info"
grep -qi 'flash size: 16MB' <<<"$info" || fail "16 MB nicht bestätigt."
read -r -p "Waveshare ESP32-S3-Touch-AMOLED-1.75 Standard geprüft? M02 eingeben: " answer
[[ $answer == M02 ]] || exit 1
work=$(mktemp -d "$HOME/Nookik-Mini-XXXXXXXX")
echo "Privater Ordner: $work"
vault="$work/Mini.aar"
tmp=$(mktemp -d)
trap 'cd /; rm -rf -- "$tmp"' EXIT
trap 'exit 1' INT TERM HUP
work="$tmp/files"
mkdir "$work"
export ARDUINO_CLI="$cli" TMPDIR="$work/"
sh tools/build.sh | tee "$work/build.log"
build=$(sed -n '1s/^Private device build: //p' "$work/build.log")/build
cd "$build"
for f in MiniFace.ino.bootloader.bin MiniFace.ino.partitions.bin boot_app0.bin MiniFace.ino.bin; do [[ -s $f ]] || fail "Build unvollständig."; done
esp read-flash 0 0x1000000 "$work/backup.bin"
[[ $(stat -f%z "$work/backup.bin") == 16777216 ]] || fail "Sicherung unvollständig."
shasum -a 256 "$work/backup.bin" | cut -d' ' -f1 > "$work/backup.sha256"
read -rs -p "Neues Passwort für Sicherung (mindestens 12 Zeichen): " pass
echo
read -rs -p "Passwort wiederholen: " again
echo
[[ ${#pass} -ge 12 && "$pass" == "$again" ]] || fail "Passwort prüfen."
unset again
printf '%s' "$pass" > "$tmp/password"
unset pass
/usr/bin/aa archive -d "$work" -o "$vault" -password "$tmp/password"
mkdir "$tmp/verify"
/usr/bin/aa extract -i "$vault" -d "$tmp/verify" -password "$tmp/password"
rm -f "$tmp/password"
cmp "$work/backup.bin" "$tmp/verify/backup.bin"
cmp "$build/MiniFace.ino.bin" "$tmp/verify/${build#"$work"/}/MiniFace.ino.bin"
echo "Sicherung gespeichert. Bestehende Firmware wird ersetzt."
read -r -p "Zum Schreiben INSTALLIEREN eingeben: " answer
[[ $answer == INSTALLIEREN ]] || exit 1
esp write-flash --flash-mode dio --flash-freq 80m --flash-size 16MB 0x0 MiniFace.ino.bootloader.bin 0x8000 MiniFace.ino.partitions.bin 0xe000 boot_app0.bin 0x10000 MiniFace.ino.bin
echo "Übertragung beendet. Display prüfen."
