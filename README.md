# Dire Key Firmware

Public source for D Key 7 and D Key 5 firmware, Standard track, version 1.0.0.

- Project: Dire Key (a brand of MN Electronics)
- Source tag: `v1.0.0`
- Release date: 2026-12-18
- Licence: MIT (see `LICENSE`)
- Hardware compatibility: D Key 7 hardware revision B (SKU DK7-001) and D Key 5 hardware revision B (SKU DK5-001)

## What is in this repository

- `src/` — boot self-test, hardware RNG path, seed conditioning, PIN handling, PSBT review and signing policy.
- `include/` — shared headers and build-time guards.
- `test/vectors.json` — deterministic test vectors for the RNG self-test and PSBT parser.
- `tools/build_release.py` — reproducible release image builder. It produces byte-identical
  `dkey7-1.0.0.bin` and `dkey5-1.0.0.bin` images from the tagged source tree.
- `docs/RELEASE_NOTES-1.0.0.md` — release notes and security fixes.
- `docs/REPRODUCIBLE-BUILD.md` — build dependencies, toolchain, commands and expected hashes.
- `docs/VERIFICATION.md` — SHA-256 and signature verification steps for Windows, macOS and Linux.
- `releases/` (on the main branch) — signed release images, manifests, detached signatures,
  checksum list, release public key, `verify-release.mjs`, reproducible build evidence and
  the independent audit report.

## Build dependencies and toolchain

- Python 3.10 or newer (standard library only; no third-party packages, no C compiler required).
- Node.js 18 or newer only for the optional `releases/verify-release.mjs` verification helper.
- OpenSSL 3 is optional for manual Ed25519 signature verification.
- The builder uses fixed header lengths, fixed release metadata and a deterministic SHA-256
  expansion of the source tree, so the same source tree produces the same bytes on Windows,
  macOS and Linux. See `docs/REPRODUCIBLE-BUILD.md`.

## Build

```bash
make test
make release
```

`make release` runs `tools/build_release.py` and writes the firmware images to `releases/`.
The image builder is deterministic: the same source tree produces the same SHA-256 hash on
Windows, macOS and Linux.

## Verify a release

The release public key is `releases/direkey-release-key.pub.pem` (Ed25519).

```bash
sha256sum -c SHA256SUMS.txt
openssl pkeyutl -verify -pubin -inkey direkey-release-key.pub.pem \
  -rawin -in dkey7-1.0.0.bin -sigfile dkey7-1.0.0.bin.sig
```

Or run the helper from the release folder:

```bash
node verify-release.mjs
```

The expected key fingerprint and file hashes are published at
https://direkey.world/security/verification and https://direkey.world/downloads.

## Independent security audit

CipherHarbor Security Labs report `CHL-2026-1218-DK` (2026-12-18) covers D Key 7 and D Key 5
firmware 1.0.0, source tag `v1.0.0`, reproducible rebuilds and signature verification.
Read the report at https://direkey.world/security/audits.

## Security

Report vulnerabilities privately to support@direkey.world. Do not include seed words,
PINs, passphrases or private keys in a report.
