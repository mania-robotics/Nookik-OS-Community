# Nookik Skill Standard 1.0 · Candidate

Open specification and reference implementation · Mania Robotics · MPL-2.0

A module describes one capability or trusted renderer. A plan selects instances and their data. A host owns execution, consent, inputs and outputs. A downloaded plan cannot supply executable code, a permission grant, a URL handler or a ROS endpoint. Never execute strings from a plan.

## Start with a timer

Run from the root of the OS source tree or the extracted SDK using Python 3.10 or later. No ROS installation is needed for validation.

```sh
python3 -B tools/nss/nss.py docs/nss/timer/skill.json
python3 -B tools/nss/nss.py --check
python3 -B tools/nss/compile_plan.py docs/nss/example-plan.json > example.s4
python3 -B tools/nss/migrate.py example.s4 > recovered.json
python3 -B tools/nss/test_plan.py
python3 -B tools/nss/test_nss.py
```

The example selects a die and a five-minute tea timer. Compilation writes one complete replacement plan to standard output. It does not install it. Preserve all wanted instances and choose a new revision before submitting a plan through an authorized host. An empty plan means removal. Do not copy device credentials into files.

## Normative rules

1. A module MUST provide UTF-8 JSON with unique keys, at most 32768 bytes, conforming to [skill.schema.json](skill.schema.json) and the semantic checks in [nss.py](../../tools/nss/nss.py). Unknown fields, operations and major or minor spec versions fail closed. Use a reverse-domain ID you control. The org.nookik namespace is reserved. Module version uses three nonnegative integers. Author and license fields describe the module, not rights to separately supplied media.
2. Required and optional features MUST be disjoint. The host MUST check all required features, trigger and grants before starting. Optional features may be omitted. Optional hardware does not confer any privilege. A voice trigger routes an already recognized intent. It never gives a module access to the microphone.
3. Each interface MUST declare its permission. A host MUST intersect those declarations with independently recorded grants on every call. Revoke on withdrawal, removal or loss of the device session. No implicit grant by ID, title or self-reported device capability. Do not load an unreviewed extension into the native process. The C++ checks are not a sandbox for arbitrary native code.
4. Components MUST resolve in the catalog without cycles. Child permissions are separate. A goal belongs to one instance. Ready requires admission. Started advances to Active. Only an active goal reports monotonic progress from 0 to 99. A paused goal retains identity but cannot make privileged calls. Ended sets 100. Cancelled and Failed are terminal. Feedback for stale IDs is ignored. The host allocates distinct nonzero goal IDs within its session.
5. The host owns priorities. An urgent UI overlay can suspend status reporting for the foreground goal. Preserve game state only when the original renderer supports resume. If the screen changes, terminate the previous goal. A status transition by itself is not a saved game checkpoint.
6. Only the fixed templates in the table below are eligible for S4. Permission-bearing or unrepresentable community content MUST be rejected. Use compile_plan.bind to check an author manifest before selecting its trusted renderer. The wire carries its parameters and slot, not the author's identity. Keep the original manifest and item key in the store.

## Bindings and migration

The complete catalog contains six primary skills, Together and three subactivities, plus the following templates. IDs use the prefix org.nookik. Legacy S2 supports the first four slots. S3 and S4 support all nine. S4 adds a bounded Latin character set. Existing binary and text storage stays in place. The read-only converter preserves supported parameters, not ignored padding or opaque user IDs.

| Bit | Template | Parameters |
| --- | --- | --- |
| 1 | pomodoro | Fixed 25 minutes |
| 2 | dice | None |
| 4 | social-quiz | 1–5 questions, three options each, answer 1–3 |
| 8 | timer | Title and 1–120 minutes |
| 16 | magic-ball | None |
| 32 | coin | None |
| 64 | memory | Matching game, no personal memory access |
| 128 | reaction | None |
| 256 | wheel | Six labels |

The remaining modules are face, clock, quiz, weather, emotions, news, together, your-turn, team-quiz and greeting-card. The OS does not include proprietary news, weather or Social services. A module registered in firmware does not imply a provider is configured. Language declarations describe the renderer. User data is not translated.

## Profiles, APIs and transport

The schema enum order defines mask bits from least significant to most significant. Preserve this order in 1.0. Use resolve(manifest, capabilities, grants, trigger) for preflight. Use the generated NssCatalog.h and Nss.h on embedded hosts. A runtime may limit supported triggers. The M02 does not schedule arbitrary templates. Hardware-specific motion is disabled in this profile.

| Area | Capability or permission | Contract |
| --- | --- | --- |
| Emotion | emotions.read, emotions.write | Host mood or approved expression |
| Memory | memory.read, memory.write | Owner-scoped recall and remember |
| Personality | personality.read | Owner-approved traits only |
| Social | social.send | Separate authorized connector |
| Care | care.read | No implicit access from a reminder |
| Safety | motion.drive, motion.arm | Local safety controller has veto |
| Privacy | Profile.grants | Explicit host policy, revocation |
| Hardware | display, touch, clock, network | Check capabilities per device |
| Voice | microphone.listen, audio.speak, audio.play | Separate capture and output privileges |

These contracts reserve names. Only the supplied renderers and two optional ROS mappings are implemented here. No new general-purpose memory, care, motion or microphone endpoints are exposed. M02 community templates have zero privileged rights. Built-in displays are trusted host functions. Their permissions describe their expected inputs and are not user-configurable grants.

The paired owner's existing HTTPS interface accepts read-only commands nss:status and nss:0 through nss:18. Status includes revision of the spec, count, template mask, module index, goal and state. Index 255 indicates no current goal. The state order follows Nss.h. Metadata includes ID, masks and legacy bit. No unpaired discovery or remote start is enabled. In the local app open Skills and select Read skill status.

## Traceability and boundaries

| Reference | NSS design choice | Remaining work |
| --- | --- | --- |
| [ISO 22166-202:2025](https://www.iso.org/standard/84589.html) | Interfaces, properties, composition and execution metadata. Safety information in permissions and host restrictions. | Review the licensed full text, identify normative clauses and verify each with evidence. No ISO conformance or safety certification. |
| [ROS4HRI skills](https://ros4hri.github.io/skills/) | Explicit interface, typed transport and capability binding. | NSS JSON is its own format. It is not a ROS package manifest. |
| [ROS 2 Actions](https://design.ros2.org/articles/actions.html) | Goal identity, feedback, result and cancellation. | Local pause and resume are NSS extensions. Local IDs are not ROS UUIDs. |

[bridge.py](../../tools/nss/bridge.py) is an optional client for a trusted ROS 2 node. Supply a spinning rclpy node plus an owner_policy function that verifies the exact approved manifest and returns live capabilities and grants. Install the two ROS message packages in your ROS workspace. The adapter will not start a ROS graph or subscribe to untrusted input. Never pass store content directly into it.

- [say](https://ros4hri.github.io/skills/skill-say.html) uses /skill/say and communication_skills/action/Say with plain input only. Reject markup. The caller must handle the goal future, acceptance, get_result_async and cancel_goal_async.
- [set_expression](https://ros4hri.github.io/skills/skill-set_expression.html) publishes interaction_skills/msg/SetExpression on /skill/set_expression with expression.expression. The client supports four names. Publication does not prove execution.
- Other interface names are NSS vocabulary, without an implemented ROS binding. Validate both mappings against the target installation. Local tests use doubles, not a physical robot.

## Skill Studio 2.0 (11.1 RC)

Pair the Mini via the local app and open Skills → Skill Studio. Select Timer, Quiz or Wheel. Use a reverse-domain ID outside org.nookik, a version and an author. Choose display for all three and touch for Quiz. Other requirements block these fixed templates. The Dot indicator describes a model profile only. Export skill.json for review. Export does not include the separate template payload.

Installation replaces the single local Studio slot after confirmation. The device assigns a new transport revision independently of the author version. Social pairing disables local imports. No new executable code or hardware privileges are loaded. Return manually to a game to restore a matching checkpoint. Storage integrity tags detect accidental damage only.

Run node tools/test_studio111.cjs and python3 tools/nss/reference111.py --check. After sourcing ROS 2 and ROS4HRI on the robot host, run the latter without arguments for discovery. Use --speak only with the operator's agreement on the intended ROS domain. Confirm audible output and a successful result. A manifest check alone is not a robot acceptance test.
