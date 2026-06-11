# Security Policy

## Supported Versions

`bwh_speech.h` is currently pre-1.0. Security fixes are provided for the active
`0.1.x` release line and the `main` branch.

| Version | Supported |
| ------- | --------- |
| `main`  | Yes       |
| `0.1.x` | Yes       |
| `< 0.1` | No        |

## Reporting a Vulnerability

`bwh_speech.h` is a small in-process C library. It does not perform file, network,
or heap operations in the core library.

Please report memory-safety, undefined-behavior, or ABI issues privately through
GitHub Security Advisories for this repository when available.

If private advisories are not available, open a GitHub issue with a minimal
description and ask for a private contact path. Do not include a public
proof-of-concept for an actively exploitable issue until coordinated disclosure
is complete.

Useful reports include:

- Affected version or commit.
- ARPABET input or byte sequence that triggers the issue, if it can be shared
  safely.
- Observed behavior, such as crash, out-of-bounds access, undefined behavior,
  or denial of service.
- Compiler, platform, and sanitizer output when available.

Accepted vulnerabilities are fixed on `main` first, then included in the next
release.
