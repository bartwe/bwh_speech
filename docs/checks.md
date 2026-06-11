# Release Checks

`scripts/check-release.sh` is the local release gate. It builds the standalone
implementation include, two-translation-unit link shape, static-header shape,
and every C test with GCC and Clang using strict C89 warning flags. It also
builds sanitizer variants, C++98 smoke checks, the demo, and fuzz harnesses.

The gate has no required third-party runtime dependency. When `ARPABET_H_DIR`
points at an `arpabet_h` checkout, it also builds and runs
`tests/companion_arpabet.c` to verify the intended caller-side pairing.

Useful variables:

- `BWH_SPEECH_BUILD_DIR=/path` changes the temporary build directory.
- `CC_GCC`, `CC_CLANG`, `CXX_GCC`, and `CXX_CLANG` choose compilers.
- `ARPABET_H_DIR=/path/to/arpabet_h` enables the companion integration test.
- `BWH_SPEECH_SKIP_ARPABET=1` skips the companion integration test.
- `BWH_SPEECH_SKIP_FUZZ=1` skips fuzzer harness builds.
- `BWH_SPEECH_FUZZ_SEED_DIRS="/path/a:/path/b"` runs the standalone fuzzer over
  seed files.
- `BWH_SPEECH_SKIP_LIBFUZZER=1` builds only the standalone fuzzer.

`scripts/check-msvc.cmd` is the Windows smoke gate. Run it from a Visual Studio
Developer Command Prompt after `vcvars64.bat`; it compiles the C and C++ smoke
tests plus a DLL calling-convention build using `/W4 /WX`.

`.github/workflows/ci.yml` wires those checks into GitHub Actions. Linux checks
out `bartwe/arpabet_h` beside this repository and runs the release gate plus
source package creation. Windows performs the same sibling checkout and runs
the MSVC smoke gate.

`scripts/build-fuzzers.sh` builds `tests/fuzz_speech.c` as both a standalone
seed runner and a Clang libFuzzer target. The default release gate only builds
and smoke-runs the standalone target; longer fuzzing campaigns should run the
generated libFuzzer binary from `/tmp/bwh_speech-fuzz`.
