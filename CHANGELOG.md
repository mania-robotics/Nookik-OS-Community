# 12.1.3 · Mini pairing · 2027-01-02

Copy field, live status and separate device certificate stores. See tools/brain/README.md.

# 12.1.0 · Natural Voice · 2027-01-02

Local Whisper, spoken replies and temporary Mini pairing. Device acceptance pending. See tools/brain/README.md.

# 12.0.0 · AI Foundation · 2027-01-02

Local Home Brain, optional cloud text chat, paired profile context and offline fallback. See tools/brain/README.md. No device endurance or live OpenAI test.

# 11.1.1 · Long Running Stability · 2027-01-01

- Keep face gestures available outside the inbox target. Cancel incomplete contacts after faults.
- Request audio stop after four seconds without playback progress. Recheck a missing touch controller.
- Open Device → Touch diagnostics in the paired local app. The counters cover this boot.
- Time simulations cover 7, 30 and 60 days including the 32-bit millisecond wrap. Device soak testing is pending.

# 11.1.0-rc2 · Skill Studio · 2026-12-31

- Separate local and paired checkpoints, use stable payload fingerprints and reject composite local uploads.
- Exercise 48 capability combinations and six simulated ROS action scenarios. Hardware tests pending.

# 11.1.0-rc1 · Skill Studio 2.0 · 2026-12-31

- Add local editor, staged owner imports, game checkpoints and ROS reference client. Device acceptance pending.

# 11.0.0-rc1 · Nookik Skill Standard · 2026-12-31

- Add 19 module descriptors, capability checks, a paired status view and S2–S4 migration tools.
- Include optional ROS client sources. Hardware and live ROS interoperability remain unverified.

# v4.4.4 · Binary release candidate · 2026-12-27

- Align desktop labels and archive names with the firmware release. Verify VERSION in the bundled OS source archive.
- Include the centered random quiz with animated mystery box.
- Review builds only. Never share a raw device image or a personalized backup.

# v4.4.3 · Security & License Hardening · 2026-12-27

Public source preview. Provision Go from verified archives, select OpenSSL 3 on Windows, update pinned actions and package OS sources with standalone installers. The German Mac guide uses Bitstream Vera. The device runtime remains 4.4.0 and installer runtime 1.1.4. See [distribution checks](docs/DISTRIBUTION.md).

# v4.4.2 · Final Release Candidate · 2026-12-27

Private source candidate. Reproduce the menu font, verify a separate source tree without documentation artwork or private history, and track standalone installer inputs. Device runtime 4.4.0 and installer 1.1.4 remain unchanged. See [review](docs/LAUNCH.md).

# v4.4.1 · Public Launch Preparation · 2026-12-27

Private source preview. Records the facial texture grant, adds a desktop demo and a quiz example, and expands the installer inventory. Runtime remains at 4.4.0 and installer at 1.1.4. No new flash image. See [release review](docs/LAUNCH.md).

# v4.4.0 · Security & Privacy

- Re-pair after upgrading. Browser storage defaults to session scope. Online logout requests device revocation.
- Add a local privacy menu, confirmed data reset and separate Maker and Managed policies.
- Gate wireless updates on a configured EC P-256 public key. Default build uses USB only.
- Generate script hashes for both local pages. Use an encrypted Apple Archive for Mac installer builds and backups.
- See [limitations and migration](docs/PRIVACY44.md) before installation. Hardware acceptance pending.

# v4.3.2 · Compliance & GitHub

Documentation and build checks only. The firmware runtime is unchanged from 4.3.1. Adds a CycloneDX inventory, media provenance, brand guidance and coordinated reporting instructions. Pinned action revisions, CLI version and board driver path. Permits the exact forum link in approved documentation. Hardware validation and binary redistribution review remain open.

# v4.3.1 · Random news reader

The optional news view now shows a newspaper icon, scrollable text, source and one Back button. The public build provides the view only. Feed transport remains separate.

# v4.3.0 · Language Sync

Source preview for the Mini M02. Signed language packages can be handed to the paired local interface. Verify and confirm on the local network. Failed signature checks preserve the installed package. Interrupted transfers restart after power loss.

German and English remain available offline. Additional languages require compatible packs. Voice clips are separate. No device images, service adapter or private key are distributed. Hardware validation is pending.

## Earlier milestones

- 4.2 introduced the NK42 language package format and local installation.
- 4.0.4 added German and English switching.
- 4.0.1–4.0.3 introduced Community Voice and expressive sounds.
- 4.0 separated the portable runtime from board and service adapters.

[Windows, Linux and macOS installer with encrypted flash backup](docs/INSTALL.md) · tools/mini.py · 4.4.0

## Installer 1.0 · 2026-12-27

Local graphical USB assistant for the Mini M02, verified encrypted backup, device identity checks and post-write verification. Firmware remains at 4.4.0.

## Installer 1.1 · 2026-12-27

Standalone OS packaging sources, local device TLS generation and age backup verification. Internal binaries excluded.

## Installer 1.1.4 · 2026-12-27

Adaptive 512–64 KiB USB reads at 115200 baud, ROM fallback, device checks and full flash comparison before password entry. Added cross-platform simulation for cancellation, device swaps, verification failure, ROM failure and failed writes. Firmware remains at 4.4.0.
