#!/usr/bin/env node
// Dire Key release verifier. Requires Node.js 18+ and no external packages.
// Usage: place this file with the release files and direkey-release-key.pub.pem, then run:
//   node verify-release.mjs
import crypto from 'node:crypto';
import fs from 'node:fs';
import path from 'node:path';
import { fileURLToPath } from 'node:url';

const dir = path.dirname(fileURLToPath(import.meta.url));
const sumsPath = path.join(dir, 'SHA256SUMS.txt');
const pubPath = path.join(dir, 'direkey-release-key.pub.pem');
const pub = crypto.createPublicKey(fs.readFileSync(pubPath, 'utf8'));
const lines = fs.readFileSync(sumsPath, 'utf8').trim().split(/\r?\n/);
let failed = 0;
for (const line of lines) {
  const [expected, name] = line.trim().split(/\s+/);
  const file = path.join(dir, name);
  if (!fs.existsSync(file)) {
    console.log('MISSING ' + name);
    failed = 1;
    continue;
  }
  const actual = crypto.createHash('sha256').update(fs.readFileSync(file)).digest('hex');
  if (actual !== expected) {
    console.log('HASH FAIL ' + name);
    failed = 1;
  } else {
    console.log('HASH OK ' + name);
  }
}
const signedFiles = [
  'dkey7-1.0.0.bin',
  'dkey5-1.0.0.bin',
  'dkey7-1.0.0-manifest.txt',
  'dkey5-1.0.0-manifest.txt',
  'direkey-firmware-1.0.0.tar.gz',
  'direkey-security-audit-2026-12.txt',
  'reproducible-build-evidence.txt',
  'verify-release.mjs',
  'SHA256SUMS.txt',
];
for (const name of signedFiles) {
  const file = path.join(dir, name);
  const sig = path.join(dir, name + '.sig');
  if (!fs.existsSync(file) || !fs.existsSync(sig)) {
    console.log('MISSING SIGNATURE ' + name);
    failed = 1;
    continue;
  }
  const ok = crypto.verify(null, fs.readFileSync(file), pub, fs.readFileSync(sig));
  console.log((ok ? 'SIGNATURE OK ' : 'SIGNATURE FAIL ') + name);
  if (!ok) failed = 1;
}
console.log(failed ? 'VERIFICATION FAILED' : 'ALL CHECKS PASSED');
process.exit(failed ? 1 : 0);
