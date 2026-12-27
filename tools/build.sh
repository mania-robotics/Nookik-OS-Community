#!/bin/sh
# SPDX-License-Identifier: MPL-2.0
set -eu
umask 077
cd "$(dirname "$0")/.."
dest=$(mktemp -d)
echo "Private device build: $dest"
python3 tools/prepare.py "$dest/MiniFace"
"${ARDUINO_CLI:-arduino-cli}" compile --build-property compiler.cpp.extra_flags=-DUPDATE_SIGN --fqbn esp32:esp32:esp32s3:PSRAM=opi,CDCOnBoot=cdc,FlashSize=16M,PartitionScheme=custom --build-path "$dest/build" "$dest/MiniFace"
