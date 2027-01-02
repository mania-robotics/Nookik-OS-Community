## Pairing 12.1.3

Restart the local gateway after updating. Pair in the Mini settings and copy the 32-character voice code into Home Brain. The code is valid for 30 minutes. If mDNS is unavailable, supply the Mini's private IPv4 address. HTTPS still checks nookik.local. Put only your own public device certificates in the runtime trust/mini.pem file under Release121 or Release1213. Each certificate has a separate trust context. Rebuilds can issue a new device identity. Never distribute device keys.

# Natural Voice 12.1

Install numpy and faster-whisper in the gateway environment. Set NOOKIK_BUILD to an absolute private runtime folder containing whisper121/ (local multilingual CTranslate2 Whisper Base including tokenizer), Release121/trust/mini.pem (only trusted public device certificates from your own build for nookik.local), and Release121/Voice121 (compile with swiftc Voice121.swift -o "$NOOKIK_BUILD/Release121/Voice121" on macOS). Keep keys outside the repository. Runtime, models, certificates and Apple voices are excluded. Test system speech before relying on playback.

Start the gateway below. On Mac choose local mode and Speak now. Allow microphone access. Finish manually or pause. Stop cancels playback. The paired Virtual preview can also use its trained wake phrase. Browser audio and microphone require a secure context. For a Mini on the same WLAN use Device → Natural Voice → Pair Mac and enter the temporary voice code on the Mac. Return to awake face mode. Start manually or train the activation phrase and a command and enable continuous listening. Pair again after 30 minutes. Disconnect to return to regular commands.

Audio streams locally in short blocks for up to 12 seconds. Transcription starts after capture. Speech uses system voices, with local browser speech as fallback where available. No automatic voice forwarding to cloud. Hardware audio and network timing require a device test.

# Nookik Home Brain 12.0

Run python3 gateway.py with Python 3.11+ and Ollama serving qwen3:4b on loopback. Open http://127.0.0.1:18920 on the same computer. No downloads or automatic cloud fallback. In the full workspace a second local preview runs on port 18921. The OS archive excludes Virtual. Use the pairing code from the Mac page only in the trusted local preview or authenticated https://nookik.local on this Mac. The browser may ask to allow local connections. Do not bypass TLS warnings. A trusted device certificate may be necessary.

For optional OpenAI Responses set OPENAI_API_KEY and NOOKIK_CENTS (monthly USD cents, default 0, max 10000) in the server environment and restart. Never embed keys in firmware or web pages. Confirm each send. A text request includes recent turns and optional numeric values only. Avoid sensitive data. The internal estimate uses 0.40 and 1.60 USD per million input and output tokens for gpt-4.1-mini. Review prices before enabling. The local ledger in ~/.nookik-home-brain reserves an upper estimate before each request. Failed requests can retain this reservation. Not a provider billing guarantee.

No tools, social data, microphone or physical actions. Memory is limited to four previous turns and 15 minutes from session start. Clear the chat when finished. Stop with Ctrl+C. Session codes change at startup. This local development service assumes a trusted Mac user and trusted local processes. Do not expose it on a LAN or internet.
