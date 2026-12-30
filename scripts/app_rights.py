#!/usr/bin/env python3
"""What an app.ini asks for, read as PeOS reads it: its capabilities and its
folders (`paths=`), with the rules of sdk/include/peos/capability_parse.h and
path_scope_parse.h. make pack and make publish stop here on an app.ini that
Starlight would refuse; publish writes the result in the catalog, and PeStore
refuses a package that asks for more than its entry says.

    python3 scripts/app_rights.py examples/myapp/bundle/app.ini
"""

from __future__ import annotations

import pathlib
import re
import sys

ROOT = pathlib.Path(__file__).resolve().parents[1]
MAX_PATHS = 16      # PEOS_PATH_MAX_GRANTS
MAX_PREFIX = 95     # PEOS_PATH_MAX_PREFIX, less its NUL
MAX_LINE = 254      # Starlight reads app.ini in pieces of 255


class RightsError(ValueError):
    pass


def known_capabilities() -> set[str]:
    text = (ROOT / "sdk/include/peos/capability_parse.h").read_text(encoding="utf-8")
    return set(re.findall(r'\{ "([a-z.]+)", PEOS_CAP_', text))


def _blank(s: str) -> str:
    return s.strip(" \t\r\n")


def parse_paths(value: str) -> list[str]:
    """paths= as a list of "/folder:rights", rights one of r, w, rw."""
    out = []
    for item in re.split(r"[, \t]+", value):
        if not item:
            continue
        path, colon, rights = item.rpartition(":")
        if not colon or not path.startswith("/") or not rights or set(rights) - set("rw"):
            raise RightsError(f"paths: {item!r} is not /folder:r, :w or :rw")
        if path != "/" and any(part in ("", ".", "..") for part in path[1:].split("/")):
            raise RightsError(f"paths: {path!r} has an empty, . or .. part")
        if re.search(r'["\\\x00-\x20\x7f]', path):
            raise RightsError(f"paths: {path!r} has a character a folder's name may not have here")
        if len(path.encode()) > MAX_PREFIX:
            raise RightsError(f"paths: {path!r} is longer than {MAX_PREFIX} bytes")
        out.append(f"{path}:" + ("r" if "r" in rights else "") + ("w" if "w" in rights else ""))
    if len(out) > MAX_PATHS:
        raise RightsError(f"paths: {len(out)} folders, at most {MAX_PATHS}")
    return out


def rights_of(data: bytes) -> tuple[list[str], list[str]]:
    """(capabilities, paths) of an app.ini. No paths: only the app's own folder."""
    caps, paths = ["fs.read"], []
    if re.search(rb"[\x00-\x08\x0b\x0c\x0e-\x1f]", data):
        raise RightsError("app.ini has a control character")
    known = known_capabilities()
    for n, raw in enumerate(data.split(b"\n"), 1):
        if len(raw) > MAX_LINE:
            raise RightsError(f"app.ini, line {n}: longer than {MAX_LINE} bytes")
        line = _blank(raw.decode("utf-8", "replace"))
        if not line or line[0] in "#;":
            continue
        if line[0] == "[":
            if line[-1] == "]":
                break   # [resources], [widget x]: no rights of the app from here on
            continue
        key, eq, value = line.partition("=")
        key, value = _blank(key), _blank(value)
        if not eq:
            continue
        if key == "capabilities":   # the last one counts, as in Starlight
            caps = list(dict.fromkeys(c for c in re.split(r"[, \t]+", value) if c))
            unknown = [c for c in caps if c not in known]
            if unknown:
                raise RightsError("capabilities: unknown " + ", ".join(unknown))
        elif key == "paths":
            paths = parse_paths(value)
    return caps, paths


def main() -> int:
    if len(sys.argv) != 2:
        print(__doc__, file=sys.stderr)
        return 2
    try:
        caps, paths = rights_of(pathlib.Path(sys.argv[1]).read_bytes())
    except (OSError, RightsError) as e:
        print(f"app_rights: {e}", file=sys.stderr)
        return 1
    print("capabilities: " + (", ".join(caps) or "none"))
    print("folders: " + (", ".join(paths) or "only its own"))
    return 0


if __name__ == "__main__":
    sys.exit(main())
