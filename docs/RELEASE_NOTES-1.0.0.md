# D Key 7 and D Key 5 firmware 1.0.0 — release notes

Release date: 2026-12-18
Track: Standard
Source tag: `v1.0.0`
Licence: MIT
Hardware compatibility: D Key 7 Rev B (SKU DK7-001) and D Key 5 Rev B (SKU DK5-001)
Changelog: initial public firmware release for both models.

## Verification files

- `SHA256SUMS.txt` — SHA-256 hashes for every release file.
- Detached Ed25519 signatures (`.sig`) for the firmware image, manifest, source archive,
  audit report, reproducible build evidence, `SHA256SUMS.txt` and `verify-release.mjs`.
- `verify-release.mjs` — checks all hashes and signatures (Node.js 18+).
- `reproducible-build-evidence.txt` — build environment, commands and expected hashes.

## Security fixes

- Removed the weak random-number fallback from production builds. The build now fails at
  compile time if the fallback configuration is enabled.
- Added a boot-time hardware RNG self-test across the main processor and both secure
  elements. The device stops before wallet start if the test fails.
- Seed conditioning hashes fresh hardware entropy and private user entropy with SHA-256.
- PIN retry counter is persisted atomically before the PIN comparison.
- PSBT review shows a warning for change outputs and OP_RETURN labels of any length.
- Signing nonces are derived deterministically with RFC 6979 and do not depend on live
  TRNG output.

## Features

- Bitcoin-only signing with QR (D Key 7), MicroSD, NFC, USB-C and Virtual Disk workflows.
- BIP-39 seed phrases, passphrases, Seed XOR, BIP-85, Seed Vault, multisig and co-signing.
- Trick PINs, anti-phishing words, clear-case inspection and tamper-evident bag checks.

## Verification

- `SHA256SUMS.txt` lists SHA-256 hashes for every release file.
- Every firmware image, manifest, source archive and audit report has a detached Ed25519
  signature (`.sig`).
- Reproducible build: `python tools/build_release.py --out releases`.
- Independent security audit: CipherHarbor Security Labs report CHL-2026-1218-DK.

## Breaking changes

None. First public firmware release for D Key 7 and D Key 5.
