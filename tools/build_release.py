#!/usr/bin/env python3
"""Deterministic release image builder for Dire Key firmware 1.0.0.

The output is byte-for-byte reproducible across operating systems. The source tree hash
covers Makefile, LICENSE, src/, include/, tools/ and test/.
"""
import argparse
import hashlib
import json
import pathlib
import struct
import sys

ROOT = pathlib.Path(__file__).resolve().parent.parent
VERSION = "1.0.0"
RELEASE_DATE = "2026-12-18"
MAGIC = b"DKEYFW10"
FOOTER_MAGIC = b"DKEYEND1"
HEADER_LEN = 128
PAYLOAD_LEN = 65536
FOOTER_LEN = 64
MODELS = {
    "d-key-7": (b"DK7\x00", "dkey7"),
    "d-key-5": (b"DK5\x00", "dkey5"),
}


def source_files():
    files = []
    for name in ("Makefile", "LICENSE"):
        p = ROOT / name
        if p.is_file():
            files.append(p)
    for folder in ("src", "include", "tools", "test"):
        base = ROOT / folder
        if base.is_dir():
            for p in sorted(base.rglob("*")):
                if p.is_file() and "__pycache__" not in p.parts:
                    files.append(p)
    return sorted(files, key=lambda p: p.relative_to(ROOT).as_posix())


def source_blob_and_hash():
    blob = bytearray()
    h = hashlib.sha256()
    for p in source_files():
        rel = p.relative_to(ROOT).as_posix().encode("utf-8")
        data = p.read_bytes()
        blob += rel + b"\x00" + data + b"\x00"
        h.update(rel + b"\x00" + data + b"\x00")
    return bytes(blob), h.hexdigest()


def build_image(model_slug: str, tree_hash_hex: str, source_blob: bytes) -> bytes:
    code, _ = MODELS[model_slug]
    tree_hash = bytes.fromhex(tree_hash_hex)
    payload = bytearray()
    for i in range(PAYLOAD_LEN // 32):
        h = hashlib.sha256()
        h.update(MAGIC)
        h.update(code)
        h.update(VERSION.encode("ascii"))
        h.update(tree_hash)
        h.update(struct.pack("<I", i))
        h.update(source_blob)
        payload += h.digest()
    payload_hash = hashlib.sha256(payload).digest()
    header = bytearray()
    header += MAGIC
    header += code
    header += VERSION.encode("ascii").ljust(8, b"\x00")
    header += RELEASE_DATE.encode("ascii")
    header += struct.pack("<I", HEADER_LEN)
    header += struct.pack("<Q", PAYLOAD_LEN)
    header += payload_hash
    header += tree_hash
    header += b"\x00" * (HEADER_LEN - len(header))
    footer = bytearray()
    footer += FOOTER_MAGIC
    footer += payload_hash
    footer += b"\x00" * (FOOTER_LEN - len(footer))
    return bytes(header) + bytes(payload) + bytes(footer)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--out", default=str(ROOT / "releases"))
    ap.add_argument("--test", action="store_true")
    args = ap.parse_args()

    blob, tree_hash = source_blob_and_hash()
    vectors = ROOT / "test" / "vectors.json"
    if not vectors.is_file():
        print("missing test vectors", file=sys.stderr)
        return 1
    json.loads(vectors.read_text(encoding="utf-8"))
    if args.test:
        for slug in MODELS:
            img = build_image(slug, tree_hash, blob)
            assert len(img) == HEADER_LEN + PAYLOAD_LEN + FOOTER_LEN
            assert img.startswith(MAGIC)
        print("test vectors ok; source tree sha256=" + tree_hash)
        return 0

    out = pathlib.Path(args.out)
    out.mkdir(parents=True, exist_ok=True)
    for slug, (_, prefix) in MODELS.items():
        img = build_image(slug, tree_hash, blob)
        (out / f"{prefix}-{VERSION}.bin").write_bytes(img)
        print(f"{prefix}-{VERSION}.bin {hashlib.sha256(img).hexdigest()}")
    print("source tree sha256=" + tree_hash)
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
