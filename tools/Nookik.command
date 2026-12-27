#!/bin/sh
cd "$(dirname "$0")" || exit 1
export PATH="/opt/homebrew/bin:/usr/local/bin:$PATH"
if command -v python3.12 >/dev/null; then py=python3.12; else py=python3; fi
"$py" -I start.py "$@" || { echo "Bitte docs/INSTALL.md prüfen. Enter zum Schließen."; read -r line; exit 1; }
