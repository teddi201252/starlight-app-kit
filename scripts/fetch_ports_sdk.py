#!/usr/bin/env python3
"""The PeOS ports SDK for this kit: the x86_64-peos toolchain and the ports'
libraries (OpenGL, SDL3, OpenAL, FreeType, OpenSSL...), too big for git.
Downloaded from peoverse.com, checked against the SHA-256 written in
ports-sdk.json, and opened in ~/.cache/peos-ports-sdk/<version>/.

    python3 scripts/fetch_ports_sdk.py              download (once) and print its folder
    python3 scripts/fetch_ports_sdk.py --file X     an archive already here (checked the same)
    python3 scripts/fetch_ports_sdk.py --print      only print the folder (empty if missing)

The kit's Makefile calls it for the apps made with --template sdl3 or gl.
"""
from __future__ import annotations

import argparse
import hashlib
import json
import os
import platform
import shutil
import sys
import tarfile
import tempfile
import urllib.request
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
MANIFEST = ROOT / "ports-sdk.json"


def host() -> str:
    s, m = platform.system(), platform.machine().lower()
    if s == "Linux" and m in ("x86_64", "amd64"):
        return "linux-x86_64"
    if s == "Darwin" and m in ("arm64", "aarch64"):
        return "macos-arm64"
    raise SystemExit(f"fetch_ports_sdk: no ports SDK for {s} {m} (Linux x86_64, macOS arm64; on Windows use WSL)")


def cache_dir() -> Path:
    base = os.environ.get("PEOS_PORTS_SDK_CACHE")
    return Path(base) if base else Path.home() / ".cache" / "peos-ports-sdk"


def sha256(path: Path) -> str:
    h = hashlib.sha256()
    with path.open("rb") as f:
        for block in iter(lambda: f.read(1 << 20), b""):
            h.update(block)
    return h.hexdigest()


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--file", type=Path, help="an archive already downloaded")
    ap.add_argument("--print", action="store_true", help="only print the folder, if it is there")
    args = ap.parse_args()

    m = json.loads(MANIFEST.read_text(encoding="utf-8"))
    version, h = m["version"], host()
    entry = m["hosts"].get(h)
    if not entry:
        raise SystemExit(f"fetch_ports_sdk: ports-sdk.json has no archive for {h}")
    name = f"peos-ports-sdk-{version}-{h}"
    dest = cache_dir() / version / name
    if (dest / "SOURCE").is_file():
        print(dest)
        return 0
    if args.print:
        return 0

    with tempfile.TemporaryDirectory() as tmp:
        tar = Path(tmp) / f"{name}.tar.xz"
        if args.file:
            shutil.copyfile(args.file, tar)
        else:
            url = m["base_url"].rstrip("/") + f"/{name}.tar.xz"   # next to the release's ISO
            print(f"fetch_ports_sdk: downloading {url}", file=sys.stderr)
            with urllib.request.urlopen(url) as r, tar.open("wb") as f:
                shutil.copyfileobj(r, f, 1 << 20)
        got = sha256(tar)
        if got != entry["sha256"]:
            raise SystemExit(f"fetch_ports_sdk: {tar.name}: SHA-256 {got}, ports-sdk.json says {entry['sha256']}")
        dest.parent.mkdir(parents=True, exist_ok=True)
        with tarfile.open(tar) as t:
            root = Path(dest.parent).resolve()
            for member in t.getmembers():   # nothing outside the folder
                if not (root / member.name).resolve().is_relative_to(root):
                    raise SystemExit(f"fetch_ports_sdk: {member.name} would land outside {root}")
            if hasattr(tarfile, "data_filter"):
                t.extractall(dest.parent, filter="data")
            else:
                t.extractall(dest.parent)
    if not (dest / "SOURCE").is_file():
        raise SystemExit(f"fetch_ports_sdk: {name} not found inside the archive")
    print(dest)
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
