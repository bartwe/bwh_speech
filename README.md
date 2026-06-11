# bwh_speech.h

`bwh_speech.h` is a single-header, C89-compatible, cleanroom formant speech
synthesizer. It accepts ARPABET-like phoneme text and renders signed 16-bit
mono PCM into buffers supplied by the caller.

Status: pre-1.0. The API is intended to stabilize after downstream ESP32 and
FFI integration feedback.

It is meant for small embedded systems and FFI/DLL use:

- no heap allocation
- caller-owned state and PCM buffers
- queued caller-retained ARPABET input strings
- C and C++ compatible public ABI
- one implementation header in the STB-style pattern
- compact ARPABET parser with common aliases
- inline voice controls in ARPABET streams

English text conversion is intentionally out of scope. Use a companion
converter such as `bwh_arpabet.h`, then pass the resulting ARPABET to `bwh_speech.h`.

## Quick Start

```c
#define BWH_SPEECH_IMPLEMENTATION
#include "bwh_speech.h"

int main(void)
{
    bwh_speech_state st;
    short pcm[256];

    bwh_speech_init(&st, 16000);
    bwh_speech_say_arpabet(&st, "HH AH0 L OW1 | W ER1 L D.");

    while (bwh_speech_busy(&st)) {
        bwh_speech_render_i16(&st, pcm, 256);
        /* Send pcm to I2S, Bluetooth audio, a DAC, or a WAV writer. */
    }

    return 0;
}
```

## ARPABET Input

Use `bwh_speech_say_arpabet` to replace the current utterance:

```c
bwh_speech_say_arpabet(&st, "HH AH0 L OW1, W ER1 L D.");
```

Use `bwh_speech_queue_arpabet` to append caller-retained input while playback is
running:

```c
bwh_speech_say_arpabet(&st, "HH AH0 L OW1.");
bwh_speech_queue_arpabet(&st, "W ER1 L D.");
```

Queued strings are not copied. They must remain valid until consumed,
`bwh_speech_reset` is called, or a replacing `bwh_speech_say_arpabet` call starts a new
utterance.

Stress digits follow the usual ARPABET convention:

- `0`: unstressed
- `1`: primary stress
- `2`: secondary stress

The supported core phonemes are:

```text
AA AE AH AO AW AY EH ER EY IH IY OW OY UH UW
B CH D DH F G HH JH K L M N NG P R S SH T TH V W Y Z ZH
```

Aliases accepted by the parser include `SIL`, `PAU`, `AX`, `AXR`, `IX`, `UX`,
`DX`, `NX`, `EL`, `EM`, `EN`, `H`, `WH`, and `Q`. Word and phrase separators
such as `|`, `/`, `-`, commas, periods, exclamation marks, and question marks
become short pauses.

## Voice Controls

ARPABET streams can contain simple control blocks. Values for `speed`,
`formant`, `volume`, `range`, and `breath` are percentages where `100` is
normal. `pitch` is in Hz.

```text
{pitch=95 formant=92 speed=96} DH AH0 L OW1 V OW1 Y S
{pitch=170 formant=112 speed=108 breath=25} HH AY1
{reset}
```

Lower `formant` values tend to sound like a larger vocal tract. Higher values
tend to sound smaller or brighter. This is only a compact synthesizer control,
not a biometric or natural voice model.

## Companion English Conversion

`bwh_speech.h` deliberately does not convert English text. Pair it with
`bwh_arpabet.h` when you want English input:

```c
#define ARPABET_IMPLEMENTATION
#include "bwh_arpabet.h"

#define BWH_SPEECH_IMPLEMENTATION
#include "bwh_speech.h"

char arpa[256];
bwh_speech_state st;

arpabet_from_english("hello world", arpa, (int)sizeof(arpa));
bwh_speech_init(&st, 16000);
bwh_speech_say_arpabet(&st, arpa);
```

The release gate tests this pairing when `ARPABET_H_DIR` points at an
`arpabet_h` checkout.

## DLL and FFI Notes

The ABI uses plain C functions and caller-owned structs. For C# P/Invoke or
similar FFI callers, allocate `bwh_speech_state_size()` bytes in unmanaged memory
and pass that pointer as a `bwh_speech_state *` argument.

Define `BWH_SPEECH_API` and `BWH_SPEECH_CALL` before including the header when building
a DLL surface, for example:

```c
#define BWH_SPEECH_API __declspec(dllexport)
#define BWH_SPEECH_CALL __stdcall
```

## Build Checks

```sh
make test
bash scripts/check-release.sh
```

The release gate compiles strict C89 and C++98 builds with GCC/Clang, runs
sanitizer variants, verifies standalone/static/two-translation-unit inclusion,
builds fuzz harnesses, and runs the optional `arpabet_h` companion test when
available.

On Windows, run this from a Visual Studio Developer Command Prompt:

```bat
scripts\check-msvc.cmd
```

See [docs/checks.md](docs/checks.md) for environment switches and fuzzing
notes. See [docs/feature_coverage.md](docs/feature_coverage.md) for the full
implemented/non-goal list.

## License

BSD 3-Clause. See `LICENSE` and the license block at the top of `bwh_speech.h`.
