# Security

Run only on trusted local networks. The development TLS key is compiled into a private image and can be recovered by anyone with a copy. Generate a fresh build for each device. Verify the certificate fingerprint out of band. Do not trust a changed certificate without verification. Provisioned wireless updates require signed application images. USB flashing, rollback protection and hardware secure boot are separate concerns. See [the security guide](docs/PRIVACY44.md).

Use GitHub private vulnerability reporting if enabled. Do not post secrets, recordings or device logs in public issues. If a key has been shared, replace it and re-establish trust.

## Sicherheitsmeldungen / Reporting

Für technische Sicherheitsmeldungen die private Meldefunktion unter Security verwenden, falls verfügbar. Andernfalls zunächst beim Projektverantwortlichen einen vertraulichen Kontaktweg erfragen. Keine Zugangsdaten, PINs, persönlichen Nachrichten, Backups oder Details zu ungeklärten Sicherheitsproblemen ins Forum oder in öffentliche Issues stellen.

Report privately using the repository Security tab when enabled. Otherwise request a confidential channel from the maintainer first. Include version, board, impact and sanitized observations. Do not attach full device logs, images or credentials. Only the current main preview is evaluated. There is no guaranteed support period for older versions.

## Vor dem Test / Before testing

- Nur ein vertrauenswürdiges Gerät koppeln. Der Browser speichert den Geräteschlüssel standardmäßig für die Sitzung. Dauerhafte Speicherung ist optional. Bei einem Gerätewechsel die Kopplung am Mini widerrufen und die lokalen Browserdaten löschen.
- Keep Mini.aar and any extracted backup.bin on protected local storage. A size check does not demonstrate successful recovery. Retain a protected backup until recovery has been tested.
- Die Signaturprüfung für Sprachpakete ist keine Firmware-Signaturprüfung. Manuelle Pakete nur aus vertrauenswürdiger Quelle importieren. OTA nur kurzzeitig im eigenen Netz aktivieren.
- Review boot protection, encrypted storage, update authenticity and key lifecycle before hardware distribution. Never change irreversible security settings on a customer device during testing.
- CI builds must use disposable runners without production secrets. Do not upload build directories or binaries as artifacts. Review dependency updates and workflow permissions before merging.

[Windows, Linux and macOS installer with encrypted flash backup](docs/INSTALL.md) · tools/mini.py · 4.4.0
