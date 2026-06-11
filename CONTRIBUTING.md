# Contributing

Thanks for improving `bwh_speech.h`.

## Project Goals

Keep `bwh_speech.h` conservative and portable:

- C89-compatible public implementation.
- No heap allocation in the library.
- No English text conversion in the core header.
- ARPABET text in, signed 16-bit mono PCM out.
- Caller-owned state, queued input strings, and PCM buffers.
- Public ABI friendly to C, C++, DLL exports, and C# P/Invoke.
- Repository source-only; do not commit generated release archives or fuzz
  corpora.

## Development

Put implementation changes in `bwh_speech.h`. The public API is the declarations in
the non-implementation section of that header; update `docs/public_api.md` when
public names or contracts change.

Tests live in `tests/`. Prefer focused regression tests for parser safety,
queue behavior, render stability, and ABI behavior.

Useful commands:

```sh
bash scripts/check-release.sh
bash scripts/make-source-release.sh
```

On Windows, run this from a Visual Studio Developer Command Prompt:

```bat
scripts\check-msvc.cmd
```

If `arpabet_h` is checked out next to this repository, set
`ARPABET_H_DIR=../arpabet_h` to include the companion integration test.

## Pull Requests

Before opening a pull request:

- Run `scripts/check-release.sh`.
- Run `scripts\check-msvc.cmd` when declarations, calling conventions, Windows
  builds, or the DLL-friendly API changed.
- Update docs for public API, feature coverage, release process, or behavior
  changes.
- Keep unrelated formatting and generated artifacts out of the commit.

## Security

Do not open a public issue with an actively exploitable vulnerability or
proof-of-concept input. Follow [SECURITY.md](SECURITY.md) instead.
