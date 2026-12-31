# Nookik OS 11.1.0-rc1

[Skill standard and migration guide](docs/nss/README.md) · NSS 1.0 RC

A companion for the ESP32-S3 Mini M02. Try stroking and tickling the face in the desktop renderer.

[Deutsch](README.de.md) · [Watch the simulation](docs/media/preview.mp4) · [First skill](tests/quiz_example.cpp) · [Launch checklist](docs/LAUNCH.md)

**Mania Robotics** · © 2026 Heiko Mania · [MPL 2.0](LICENSE) · [Details](docs/COMPLIANCE.md)

**Public source preview.** Build from source using the [installation guide](docs/INSTALL.md). No prebuilt firmware or installer downloads are included. [Standalone installer source and build steps](docs/STANDALONE.md).

[Security and privacy guide](docs/PRIVACY44.md) · Pair again after upgrading. Default builds use USB only. Wireless updates require an explicitly configured firmware verification key.

**Source preview · Mini M02**  ·  [Licensing and provenance](docs/COMPLIANCE.md) · [SBOM](docs/sbom.cdx.json) · [Security](SECURITY.md)

For evaluation on a trusted network. Keep the device-specific image and flash backup private. The Social service is separate.

[Windows · Linux · macOS](docs/INSTALL.md)

Questions about installation, hardware or skills? Search the [Nookik Social forum](https://nookik.com/social/forum.php) or ask the community.

[Deutsch](README.de.md) · [Hardware](docs/HARDWARE.md) · [Release notes](CHANGELOG.md) · [Roadmap](ROADMAP.md) · [Contributing](CONTRIBUTING.md)

A small ESP32-S3 companion that responds to touch, remembers routines and changes expression with its emotional state. Try the desktop renderer before buying hardware. German and English are built in. Version 4.3 adds a [signed language handoff](docs/LANGUAGE_SYNC.md) with local confirmation.


*Product concept with optional body. The M02 target covers the display module. This source preview has not been validated on hardware.*

## Try it on macOS or Linux

With Python 3.10+ and a C++17 compiler, run these commands from the repository root.

```sh
sh tools/check.sh
sh tools/desktop.sh stroke tickle > face.ppm
```

Open face.ppm in an image viewer. This renders a single frame without connecting a device.

See [Porting and extension contract](docs/PORTING.md) for the shared C++17 runtime, desktop renderer and optional adapters.

## What runs locally

The face renderer, emotion and behaviour models, local memory, daily routines, clock, quiz, touch gestures and skill rotation run on the device. The paired HTTPS interface at `https://nookik.local` provides local controls. Wi-Fi can be used for time synchronisation, local control and signed OTA updates on provisioned builds.

This edition uses the same five AI-generated facial textures as the private build. Set NOOKIK_FACE=generic to use geometric shapes instead. No original voice recordings, startup logo, production TLS credentials or proprietary service code are bundled. The [German and English Community Voice 1.2](docs/COMMUNITY_VOICE.md) is synthesized locally during the build. Nookik Social is a separate proprietary service. Its API transport, family exchange, cloud skills, feed downloads, remote weather, news and broadcasts are disabled here. Some inherited menu entries and settings are inactive. Local controls share a hostname with the product firmware. Use one device at a time on the same network. Device preferences use a separate namespace.

## Build a private test image

Use a trusted workstation with Python 3.10+, OpenSSL 3, a C++17 compiler and Arduino CLI. The reference build uses ESP32 Arduino 3.3.12 and the board vendor's GFX Library for Arduino 1.6.4. Install the ESP32 core and copy only the GFX library from the [pinned Waveshare examples](https://github.com/waveshareteam/ESP32-S3-Touch-AMOLED-1.75/tree/54816190c194c3a9cf612f85063899c89b18a776/examples/arduino) into the Arduino sketchbook libraries directory. Check library.properties for the version. The generic library may lack the board driver.

```sh
arduino-cli core install esp32:esp32@3.3.12
sh tools/check.sh
sh tools/build.sh
```

Set ARDUINO_CLI to the full executable path if needed. The script creates an isolated temporary directory and prints the TLS fingerprint. It generates assets, compresses the editable HTML and creates a new local certificate and key. Compile through the script, since the source tree intentionally lacks these generated headers. The output is specific to one device. Never upload the build directory or firmware image. Remove the private build directory when finished. Rebuilding changes the fingerprint.

The build targets 16 MB flash, OPI PSRAM, USB CDC and the included custom partition layout. Verify the board, flash and display before flashing. This preview has no hardware validation. Use a spare device. Other boards require adaptation of pin_config.h, display, touch, audio and storage. For reuse, start with core/DisplayCycle.h, EmotionState.h and QuizRules.h and their local dependencies.

## Licensing

Original project source is available under [MPL 2.0](LICENSE). See [third-party notices](THIRD_PARTY_NOTICES.md) and [dependency inventory](docs/DEPENDENCIES.md) for exceptions. No trademark license or access to Nookik Social is granted. Do not imply endorsement of forks.

Run the host checks before proposing changes. Contributions to MPL files are accepted under MPL 2.0. Include origin and license information for any new dependency or asset. Do not submit keys, builds, account data or proprietary components.

## Local voice packs

Place your own recordings in a directory outside the repository. Supply stroke.wav and tickle.wav, optionally hello.wav for startup. Use mono signed 16-bit PCM WAV at 16 kHz, maximum ten seconds per clip. Run the following from the source root.

```sh
NOOKIK_VOICE="$HOME/MyNookikVoice" sh tools/build.sh
```

Recordings are embedded only in the temporary build. They can be extracted from the firmware. No rights in recordings are granted by the project license. Verify permission for the voice, recording, modification, redistribution and commercial use before sharing. Do not upload private audio or device images. Custom packs replace the defaults. Without hello.wav the custom startup is silent.

## Deutsch / English (4.0.4)

In nookik.local, select **Sprache · Language** below the volume slider. The device saves the selection in its existing preferences and reloads the local page. Finish editing before switching. Both languages share the same quiz keys, skill identifiers, settings and progress. News, messages and user-authored skill packages retain their original content. Nookik Social has a separate browser preference. The OS build needs no Social account.

The build generates Language.h and both compressed local pages from tools/english.json and tools/quiz.en.json. Maintain the German question order in the English bank. A custom audio pack must supply its own audio content.

## 4.2 · Language packs

See [local installation and pack format](docs/LANGUAGE_PACKS.md).
