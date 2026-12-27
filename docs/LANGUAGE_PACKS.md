# Language packs · 4.1 / 4.2

4.1 defines a shared lookup table with English fallback. 4.2 adds one local import slot. The two built-in languages are always available. No filesystem formatting or partition migration.

Pair with nookik.local, then open Sprache / Language under volume. Choose a trusted .nklang file, press Install and keep the tab open. Wait for the reload and language selection. Switch to Deutsch or English before removing the pack. To replace a pack, select another file and confirm. If storage is full, switch to a built-in language, remove the old pack and try again. Never erase device settings to install a language.

The package covers text and 40 fixed quiz cards. No voice model, executable code, remote feed changes or fonts are installed. Speech clips use English for optional languages. Browser speech depends on the platform. On the local page the paired browser retrieves the dictionary after login. English remains available while loading and for untranslated content. This is separate from Social.

Build with Python 3.10+ using `python3 tools/pack.py French42.json Nookik-fr-4.2.nklang`. The external source contains code (two lowercase letters), text (keys from tools/english.json), and quiz (40 category/question/three-option arrays in original order). The correct answer indices never change. Omit a key or use an empty string for fallback. Use Latin-1 characters encoded as UTF-8. Avoid markup, format directives and control characters.

Wire layout: first 16 bytes of the SHA-256 schema digest, two language bytes, sorted dictionary values followed by five fields per card, each zero terminated, then the SHA-256 digest of the preceding bytes. The schema covers keys and the English quiz. Rebuild packs after schema changes. The device accepts up to 12 KiB, subject to available NVS capacity. Upload uses ordered chunks via authenticated /v1. The digest checks corruption, not authorship. No public store or signing infrastructure is included. Only install packs from trusted sources.
