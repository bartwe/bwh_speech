# Speech Feature Coverage

This tracks the intended feature baseline for the ARPABET-to-PCM synthesizer.

## Implemented

- Single-header include/implementation split.
- C89-oriented implementation with C++ compatible declarations.
- DLL-friendly public surface through `BWH_SPEECH_API` and `BWH_SPEECH_CALL`.
- No heap allocation inside the library.
- Caller-owned `bwh_speech_state`, queued ARPABET input strings, and PCM buffers.
- Signed 16-bit mono PCM rendering in caller-provided blocks.
- ARPABET parsing with stress digits, punctuation pauses, inline voice control
  blocks, and common aliases/extensions: `AX`, `AXR`, `IX`, `UX`, `DX`, `NX`,
  `EL`, `EM`, `EN`, `H`, `WH`, and `Q`.
- Compact formant synthesis with pitch, speed, formant scale, volume, pitch
  range, and breath/noise controls.
- Optional caller-side pairing with `arpabet_h` for English-to-ARPABET
  conversion.

## Not Implemented

- English text conversion in `bwh_speech.h`.
- IPA parsing in `bwh_speech.h`.
- Natural voice models, concatenative samples, neural TTS, or recorded audio.
- Stereo, float PCM, compressed audio, Bluetooth transport, or file I/O in the
  core library.
- Internal copying or ownership of queued input strings.
- Runtime allocation, global mutable state, or thread synchronization.

## Contract

`bwh_speech_say_arpabet` replaces the current utterance. `bwh_speech_queue_arpabet`
appends caller-retained ARPABET strings. The strings must remain valid until
they are consumed, until `bwh_speech_reset`, or until a replacing
`bwh_speech_say_arpabet` call starts a new utterance.

`bwh_speech_render_i16` is block based. It writes exactly the requested number of
frames, filling silence after queued speech drains. `bwh_speech_busy` reports
whether there is active synthesis, buffered phonemes, an active source string,
or queued source strings.

## Release Checks

The full local gate is documented in `docs/checks.md` and implemented by
`scripts/check-release.sh`.

The checked-in tests cover rendering smoke checks, queue behavior, parser alias
coverage, ABI usage, no-stdio implementation inclusion, DLL calling convention
compilation, optional `arpabet_h` pairing, and fuzzer harness builds.
