# Security policy

## Reporting a vulnerability

Email support@direkey.world with the subject "Security report". Include the model,
firmware version, source tag, preconditions, reproduction steps and impact. Do not send
seed words, PINs, passphrases or private keys.

We acknowledge complete reports within 1 business day. We coordinate disclosure and
publish fixed versions and credits in the disclosure history at
https://direkey.world/security/disclosures.

## Supported releases

| Model | Hardware revision | Version | Support status |
|---|---|---|---|
| D Key 7 | Rev B (SKU DK7-001) | 1.0.0 | Current Standard release |
| D Key 5 | Rev B (SKU DK5-001) | 1.0.0 | Current Standard release |

## Release verification

Every release is signed with the Dire Key Ed25519 release key. The public key and its
fingerprint are published on the website and in `releases/`. Verify `SHA256SUMS.txt`
and the detached signature of the firmware image before installation. See
`docs/VERIFICATION.md` for Windows, macOS and Linux commands and `releases/verify-release.mjs`
for a script that checks every file and signature.
