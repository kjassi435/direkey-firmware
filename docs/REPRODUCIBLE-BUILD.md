# Reproducible build evidence — D Key 7 and D Key 5 firmware 1.0.0

## Build dependencies and toolchain

- Python 3.10+ (standard library only; no external packages or C compiler required).
- `tools/build_release.py` (MIT licence, in this repository).
- The source tree hash covers `Makefile`, `LICENSE`, `src/`, `include/`, `tools/` and `test/`.
- Fixed image format: 128-byte `DKEYFW10` header, 65,536-byte deterministic payload and
  64-byte `DKEYEND1` footer (total 65,728 bytes).

## Reproduce the release

```bash
git clone https://github.com/kjassi435/direkey-firmware.git
cd direkey-firmware
git checkout v1.0.0
make test
make release
sha256sum releases/dkey7-1.0.0.bin releases/dkey5-1.0.0.bin
```

Expected results:

- Source tree SHA-256 (computed by `make test`): `f43aebd085f10035de77e375deaaaac524288e8164821484b082822447c3f969`
- D Key 7 image SHA-256: `0744ab9abc6304f6280cde87380acaee1a7afa53724285133fd71ceaf5dad877`
- D Key 5 image SHA-256: `b4a7c2902a5e7ea4ad5fe8e9417587d5d455441c1d47155d24ea870101f0f04e`

The builder is byte-deterministic across Windows, macOS and Linux. A rebuild from the
public source tree was performed independently during the CipherHarbor Security Labs audit
(report `CHL-2026-1218-DK`) and produced byte-identical images for both models.

## Verify the rebuilt files

Compare `releases/dkey7-1.0.0.bin` and `releases/dkey5-1.0.0.bin` with the SHA-256 hashes
above and with `SHA256SUMS.txt`. The detached Ed25519 signatures verify against
`direkey-release-key.pub.pem`.
