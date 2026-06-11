# Public API Notes

The intended exported C ABI is the set of `BWH_SPEECH_API` declarations in the
public section of `bwh_speech.h`.

Use this command to inspect the surface before a release:

```sh
scripts/list-public-api.sh
```

API policy for `v0.1.x`:

- Public names use the `bwh_speech_` function prefix and `BWH_SPEECH_` macro/enum
  prefix.
- The core library accepts ARPABET-like phoneme text only.
- English text conversion belongs in a companion library such as `arpabet_h`.
- All PCM rendering writes to caller-owned signed 16-bit mono buffers.
- Queued ARPABET strings are caller-retained and not copied.
- Structs are plain C data with no embedded ownership.
- `BWH_SPEECH_API` controls linkage/export decoration.
- `BWH_SPEECH_CALL` controls calling convention decoration.

Do not add compatibility overloads before the first public release. If a name
is wrong, rename it before tagging.
