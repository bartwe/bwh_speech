# Release Packaging

`scripts/make-source-release.sh` creates a compact source package in `dist/`.
The package includes:

- `bwh_speech.h`
- README, license, contribution, security, and notice files
- docs
- scripts
- tests
- demo source
- Makefile
- VERSION

Before tagging a public release:

1. Run `scripts/check-release.sh` on Linux.
2. Run `scripts/check-msvc.cmd` from a Visual Studio Developer Command Prompt.
3. Run a longer fuzzing pass with `scripts/build-fuzzers.sh`, then the generated
   libFuzzer binary.
4. Build at least one downstream DLL/P/Invoke integration if the ABI changed.
5. Review `docs/feature_coverage.md`, `docs/abi.md`, and `README.md` for stale
   claims.
6. Confirm `VERSION` matches the intended tag.

Create a compact source archive with:

```sh
bash scripts/make-source-release.sh
```

The script writes `dist/bwh_speech-$VERSION.tar.gz`, optionally a zip archive when
`zip` is available, a copied `dist/bwh_speech.h`, and `dist/SHA256SUMS` when
`sha256sum` is available.

Tag releases with the semantic version in `VERSION`, for example:

```sh
git tag -a 0.1.0 -m "bwh_speech.h 0.1.0"
```

Attach the generated header, source archives, and checksum file.
