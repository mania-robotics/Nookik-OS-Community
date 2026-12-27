# Language Sync 4.3

The open firmware accepts a signed local handoff over the existing authenticated HTTPS connection. A catalogue links to https://nookik.local/#nk43= followed by base64 package data, a dot and the lowercase hexadecimal DER signature. The device verifies ECDSA P-256 with SHA-256 using the release public key in MiniFace/LanguageSync.h before saving. Local installation requires confirmation. Manual unsigned imports are available only in the Maker profile.

The optional authenticated transport supplies revision, language, byte offset, hex payload and final hex signature separated by colons. Transfer progress survives connection loss in RAM, not power loss. A restart downloads an unfinished transfer from the beginning. A bad signature leaves the current pack in use. The proprietary service adapter is excluded from this source distribution. A new publisher must provision its own release key and keep the private key outside source control.
