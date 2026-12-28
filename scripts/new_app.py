#!/usr/bin/env python3
from __future__ import annotations

import argparse
import re
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
TEMPLATES = ROOT / "templates"
EXAMPLES = ROOT / "examples"

# --template: "slui" (the kit's own: libpeos and the SLUI SDK, built with
# x86_64-elf) or a port's, built with the PeOS ports SDK and CMake
# (scripts/fetch_ports_sdk.py): what each needs in app.ini.
PORT_TEMPLATES = {
    "sdl3": ("shm, audio, input", "a window (shm), sound (audio), game controllers (input)", "giochi"),
    "gl": ("gpu, shm, fs.read", "the GPU (gpu), the window's pixels (shm), its own texts (fs.read)", "strumenti"),
}


def ports_sdk_version() -> str:
    """The ports SDK's version: the oldest PeOS an app built with it runs on."""
    import json
    return json.loads((ROOT / "ports-sdk.json").read_text(encoding="utf-8"))["version"]


def sanitize_id(raw: str) -> str:
    raw = raw.strip().lower()
    raw = re.sub(r"[^a-z0-9_]+", "_", raw)
    raw = raw.strip("_")
    if not raw:
        raw = "myapp"
    if raw[0].isdigit():
        raw = f"app_{raw}"
    return raw


def sanitize_name(raw: str) -> str:
    s = raw.strip()
    if not s:
        return "My App"
    s = re.sub(r"[\r\n\t]+", " ", s)
    s = re.sub(r"\s+", " ", s)
    return s


def render_template(path: Path, mapping: dict[str, str]) -> str:
    text = path.read_text(encoding="utf-8")
    for k, v in mapping.items():
        text = text.replace(f"{{{{{k}}}}}", v)
    return text


def main() -> int:
    parser = argparse.ArgumentParser(description="Create a Starlight app project in this kit")
    parser.add_argument("--name", required=True, help="Display name (e.g. Calcolatrice)")
    parser.add_argument("--id", help="App id (default: sanitized name)")
    parser.add_argument("--category", choices=["sistema", "strumenti", "svago"], default="strumenti",
                        help="App manager filter (default: strumenti)")
    parser.add_argument("--width", type=int, default=560, help="Body width when the window opens")
    parser.add_argument("--height", type=int, default=400, help="Body height when the window opens")
    parser.add_argument("--min-width", type=int, help="Smallest body width (default: --width)")
    parser.add_argument("--min-height", type=int, help="Smallest body height (default: --height)")
    parser.add_argument("--fixed-size", action="store_true", help="The window cannot be resized")
    parser.add_argument("--template", choices=["slui", *PORT_TEMPLATES], default="slui",
                        help="slui (default: the SLUI SDK), sdl3 or gl (CMake and the ports SDK)")
    parser.add_argument("--widget", action="store_true",
                        help="with a widget for the desktop too (slui only; docs/guides/widgets.md)")
    parser.add_argument("--force", action="store_true", help="Overwrite if project exists")
    args = parser.parse_args()
    if args.widget and args.template != "slui":
        raise SystemExit("--widget: with the slui template only")
    if args.width < 200 or args.height < 150:
        raise SystemExit("--width/--height: at least 200 x 150")

    app_name = sanitize_name(args.name)
    app_id = sanitize_id(args.id if args.id else app_name)

    project_dir = EXAMPLES / app_id
    src_dir = project_dir / "src"
    bundle_dir = project_dir / "bundle"
    resources_dir = project_dir / "resources"

    if project_dir.exists() and not args.force:
        raise SystemExit(f"Project already exists: {project_dir} (use --force)")

    src_dir.mkdir(parents=True, exist_ok=True)
    bundle_dir.mkdir(parents=True, exist_ok=True)
    resources_dir.mkdir(parents=True, exist_ok=True)

    if args.fixed_size:
        limits = "resizable=0"
    else:
        limits = "\n".join([
            f"min_width={args.min_width}" if args.min_width else f"# min_width={args.width}",
            f"min_height={args.min_height}" if args.min_height else f"# min_height={args.height}",
            "# max_width=",
            "# max_height=",
        ])
    mapping = {
        "APP_NAME": app_name,
        "APP_ID": app_id,
        "CATEGORY": args.category,
        "WIDTH": str(args.width),
        "HEIGHT": str(args.height),
        "SIZE_LIMITS": limits,
        "WIDGET_INCLUDE": '#include "peos/slui_widget.h"\n' if args.widget else "",
        "WIDGET_DECL": "_Noreturn void widget_main(const slui_widget_t *w);   // widget.c\n\n" if args.widget else "",
        "WIDGET_START": ("    slui_widget_t w;\n    if (slui_widget_args(argc, argv, &w)) widget_main(&w);   // on the desktop\n"
                         if args.widget else "    (void)argc;\n    (void)argv;\n"),
        "WIDGET_SECTION": ("# On the desktop (docs/guides/widgets.md)\n[widget main]\n" + f"title={app_name}\n"
                           "sizes=medium, small\nsurface=raised\ncapabilities=fs.read\n\n" if args.widget else ""),
    }

    if args.template == "slui":
        (src_dir / "main.c").write_text(render_template(TEMPLATES / "main.c.tpl", mapping), encoding="utf-8")
        (bundle_dir / "app.ini").write_text(render_template(TEMPLATES / "app.ini.tpl", mapping), encoding="utf-8")
        if args.widget:
            (src_dir / "widget.c").write_text(render_template(TEMPLATES / "widget.c.tpl", mapping), encoding="utf-8")
    else:
        caps, why, shelf = PORT_TEMPLATES[args.template]
        mapping.update({"CAPS": caps, "CAPS_WHY": why, "STORE_CATEGORY": shelf, "MIN_PEOS": ports_sdk_version()})
        t = TEMPLATES / args.template
        (src_dir / "main.c").write_text(render_template(t / "main.c.tpl", mapping), encoding="utf-8")
        (project_dir / "CMakeLists.txt").write_text(render_template(t / "CMakeLists.txt.tpl", mapping),
                                                    encoding="utf-8")
        (bundle_dir / "app.ini").write_text(render_template(TEMPLATES / "ports-app.ini.tpl", mapping),
                                            encoding="utf-8")

    # One folder per language: its sentences, and any translated file.
    for lang in ("en", "it"):
        (resources_dir / lang).mkdir(parents=True, exist_ok=True)
        (resources_dir / lang / "String.lang").write_text(
            render_template(TEMPLATES / f"String.{lang}.lang.tpl", mapping)
            + (f"\nwidget.main={app_name}\n" if args.widget else ""),
            encoding="utf-8",
        )

    (project_dir / "README.md").write_text(
        "# " + app_name + "\n\n"
        "Project generated by starlight-app-kit.\n\n"
        "- Source: src/main.c" + (" (CMakeLists.txt: built with the PeOS ports SDK)" if args.template != "slui" else "")
        + "\n"
        "- Bundle: bundle/app.ini\n"
        "- Resources: resources/ (resources/<language>/String.lang: the words, per language)\n",
        encoding="utf-8",
    )

    print(f"Created project: {project_dir}")
    print(f"Next: make APP_ID={app_id} build")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
