# Verify a Dire Key firmware release

Every release file is listed in `SHA256SUMS.txt`. Firmware images, manifests, the source
archive, the audit report, the reproducible build evidence, the checksum list and
`verify-release.mjs` have detached Ed25519 signatures (`.sig`).

Release public key: `direkey-release-key.pub.pem`
Release key fingerprint (SHA-256 of the public key file):
`b57693171bf3ca3ca3bd291a36b1a0cceba45934633a224588f044035e256d6b`

## Easy path: verification helper (Windows, macOS, Linux)

Put `verify-release.mjs`, `direkey-release-key.pub.pem`, `SHA256SUMS.txt` and the downloaded
release files in one folder, then run:

```bash
node verify-release.mjs
```

The helper verifies every SHA-256 hash in `SHA256SUMS.txt` and every detached Ed25519
signature. It prints `OK` for each file and exits non-zero if anything fails.

## Check the SHA-256 hash manually

### Windows PowerShell

```powershell
Get-FileHash .\dkey7-1.0.0.bin -Algorithm SHA256
Get-Content .\SHA256SUMS.txt
```

### Windows Command Prompt

```cmd
certutil -hashfile dkey7-1.0.0.bin SHA256
```

### macOS

```bash
shasum -a 256 dkey7-1.0.0.bin
# or verify the whole list:
shasum -a 256 -c SHA256SUMS.txt
```

### Linux

```bash
sha256sum dkey7-1.0.0.bin
# or verify the whole list:
sha256sum -c SHA256SUMS.txt
```

Compare the output with the hash shown on https://direkey.world/downloads/d-key-7 or
https://direkey.world/downloads/d-key-5. The value must match exactly.

## Verify the Ed25519 signature manually (OpenSSL 3)

Linux / macOS:

```bash
openssl pkeyutl -verify -pubin -inkey direkey-release-key.pub.pem \
  -rawin -in dkey7-1.0.0.bin -sigfile dkey7-1.0.0.bin.sig
```

Windows PowerShell with OpenSSL 3 installed:

```powershell
openssl pkeyutl -verify -pubin -inkey .\direkey-release-key.pub.pem -rawin -in .\dkey7-1.0.0.bin -sigfile .\dkey7-1.0.0.bin.sig
```

Expected output: `Signature Verified Successfully`.

Verify the manifest and checksum list the same way:

```bash
openssl pkeyutl -verify -pubin -inkey direkey-release-key.pub.pem -rawin -in dkey7-1.0.0-manifest.txt -sigfile dkey7-1.0.0-manifest.txt.sig
openssl pkeyutl -verify -pubin -inkey direkey-release-key.pub.pem -rawin -in SHA256SUMS.txt -sigfile SHA256SUMS.txt.sig
```

## If verification fails

1. Stop. Do not install the file.
2. Delete the downloaded file and its `.sig`.
3. Confirm the public key fingerprint matches the value above.
4. Download again from https://direkey.world/downloads only.
5. If it still fails, email support@direkey.world with the file name, expected hash, actual
   hash and the verification error. Never send seed words, PINs or passphrases.

## After installation

Open the version screen on the device and confirm it reports `1.0.0`. Confirm the security
status page shows 1.0.0 as the current release and minimum safe version.
