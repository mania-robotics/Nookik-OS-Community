# Nookik OS 4.0 · porting guide

The portable C++17 layer in core/ uses standard types and no Arduino APIs. The actual M02 firmware and the desktop reference use the same Runtime, emotional state format and face renderer.

| Responsibility | Entry point |
| --- | --- |
| Monotonic clock and local hour | Board::nowMs and localHour. Use unsigned milliseconds and -1 for unknown hour. |
| Emotional persistence | Board::load and save. Store the complete 64-bit tagged value atomically. |
| Display | Board::rgb565. Consume or copy the borrowed buffer before returning. |
| Input | Map platform gestures to Runtime::input events, including 9 for strokes and 10 for tickling. |
| Behaviour | Call begin once, advance regularly, checkpoint after changes. Use emotion.expression for pose selection. |
| Optional integrations | ExtensionV1 in Runtime.h. Implement api, poll and accepted. Call service in the main loop. |
| Scheduling | Runtime::rotation uses milliseconds with wraparound and interleaved face phases. |

## Second target

Run `sh tools/desktop.sh stroke tickle wait > face.ppm`. The desktop port renders a 240 × 180 RGB image without ESP hardware, network or audio. A wait advances five simulated minutes. The renderer uses a 400 × 300 RGB565 working buffer of 240,000 bytes. Reserve enough RAM before enabling it. An alternative renderer can implement frame, buf, width and height.

## Extension contract

Set NOOKIK_EXTENSION to an absolute path to a trusted, separately obtained header defining configureExtension(nookik::Runtime&). It is copied only into the isolated build. Attach an object with static lifetime. The version check rejects mismatched implementations. This is a compile-time C++ source interface, not a sandbox or stable binary ABI. A plugin executes with device privileges. Never compile an untrusted plugin.

The default implementation has no remote transport. This interface conveys greeting signals 1–4, without text, identity or credentials. Queue events off the main loop. Only advance a queue on accepted(). A failed checkpoint leaves the event pending. The adapter owns retries and deduplication. No service access is granted by this contract.

## Remaining platform work

The M02 touch controller, display driver, audio codec, Wi-Fi, OTA, menus, local HTTPS interface and daily schedule storage remain board-specific. New boards must supply these features or leave them disabled. The desktop target exercises the core only. There is no validated Dot hardware port.
