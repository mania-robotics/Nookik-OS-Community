# Nookik Community Voice DE/EN 1.2

This release contains a synthesizer and pronunciation instructions in tools/community.py under MPL-2.0. No recorded voice, reference speaker, cloud API, pretrained model, licensed sample bank or external speech engine is needed. The source defines the oscillator, noise source, resonant filters, articulation, pitch and timing. It synthesizes three fixed phrases in each language and four nonverbal sounds.

| File | Trigger | Text |
| --- | --- | --- |
| hello.wav | Startup | Hallo! Ich bin Nookik. |
| stroke.wav | Stroke | Schön, dass du da bist. |
| tickle.wav | Tickle | Ha ha ha, das kitzelt! |

In nookik.local, select Deutsch or English under Stimme · Voice beneath the volume control. The device saves voiceEN across restarts. English phrases are “Hello! I’m Nookik.”, “I’m glad you’re here.” and “Ha ha, that tickles!”. The Random news hint follows this setting. The interface and news content retain their original languages.

On the face screen a change to joy, curiosity, tiredness or sadness can play a laugh, questioning hum, yawn or sigh. Cooldown is one minute. Playback respects mute and avoids interrupting active speech.

Each phrase has five versions. At playback request time the stable face expression selects the tone. Joy (1) is brighter and quicker, curiosity (3) rises at the end, tiredness (7) stretches vowels and lowers the pitch, sadness (6) has a softer falling contour. Other poses keep the neutral delivery. A custom pack replaces this bank. The private product retains its own German recordings. Custom packs without the bank do not support switching.

Run `python3 tools/community.py /tmp/nookik-demo` to audition the sounds. Use a fresh destination. The normal OS build creates temporary 16 kHz, mono, signed PCM clips automatically. No WAV files or device images belong in the repository. The original private product voice is separate and is not included in this grant.

The synthesis code and sound definitions are covered by the repository MPL-2.0. To the extent that the project rights holders control separate rights in the 34 default rendered sounds, they also permit use, copying, adaptation and redistribution of those sounds worldwide, royalty-free, including commercial uses. This permission does not apply to recordings supplied by users, the private voice, brand names or logos. The code license continues to apply to the code itself.

For modified packs keep a record of sources, performers, permissions and applicable terms. Do not describe a third-party voice as the default Community Voice.
