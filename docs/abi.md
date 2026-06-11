# ABI Notes

`bwh_speech.h` exposes a small C ABI suitable for DLL exports and C# P/Invoke:

- Allocate `bwh_speech_state_size()` bytes for a `bwh_speech_state`, or embed
  `bwh_speech_state` directly from C/C++.
- Initialize with `bwh_speech_init(&state, sample_rate)`.
- Start playback with `bwh_speech_say_arpabet`, or append with
  `bwh_speech_queue_arpabet`.
- Render signed 16-bit mono PCM with `bwh_speech_render_i16`.
- Poll `bwh_speech_busy` until playback and queued input are drained.

Queued ARPABET input strings are not copied. A caller must keep them valid until
they are consumed, until `bwh_speech_reset`, or until `bwh_speech_say_arpabet` replaces
the current utterance.

For DLL builds, define `BWH_SPEECH_API` and `BWH_SPEECH_CALL` before including the
implementation:

```c
#define BWH_SPEECH_API __declspec(dllexport)
#define BWH_SPEECH_CALL __stdcall
#define BWH_SPEECH_IMPLEMENTATION
#include "bwh_speech.h"
```

For consumers of a DLL, define the matching import/calling convention before
including the declaration-only header.
