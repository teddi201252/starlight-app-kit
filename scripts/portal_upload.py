#!/usr/bin/env python3
"""Upload an app to PeOS Developer, the portal of PeStore
(https://developer.peoverse.com), with a developer's token:

    PORTAL_TOKEN=peos_... make publish APP_ID=myapp

The token comes from the portal's Account page. The package (dist/<id>.app.tar,
as make pack makes it) and the screenshots (examples/<id>/store/*.png, up to
six, 1280x800) go up; the portal checks them at once and answers here. With
the checks green the version goes to review (--no-submit: it waits on the
portal for you to send it). Nothing but the standard library."""
import argparse
import json
import os
import pathlib
import sys
import urllib.error
import urllib.request
import uuid


def multipart(fields, files):
    boundary = "----peos" + uuid.uuid4().hex
    out = []
    for k, v in fields.items():
        out.append(("--%s\r\nContent-Disposition: form-data; name=\"%s\"\r\n\r\n%s\r\n" % (boundary, k, v)).encode())
    for k, name, data, ctype in files:
        out.append(("--%s\r\nContent-Disposition: form-data; name=\"%s\"; filename=\"%s\"\r\nContent-Type: %s\r\n\r\n"
                    % (boundary, k, name, ctype)).encode() + data + b"\r\n")
    out.append(("--%s--\r\n" % boundary).encode())
    return b"".join(out), "multipart/form-data; boundary=" + boundary


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--tar", required=True, type=pathlib.Path)
    ap.add_argument("--shots", type=pathlib.Path, help="the folder of the screenshots (examples/<id>/store)")
    ap.add_argument("--portal", default=os.environ.get("PORTAL_URL", "https://developer.peoverse.com"))
    ap.add_argument("--no-submit", action="store_true")
    ap.add_argument("--lang", default="it" if os.environ.get("LANG", "").startswith("it") else "en")
    a = ap.parse_args()
    token = os.environ.get("PORTAL_TOKEN", "")
    if not token:
        print("portal: PORTAL_TOKEN=<the token from the portal's Account page>", file=sys.stderr)
        return 2
    base = a.portal.rstrip("/")
    try:   # the token first: a wrong one says so before the package goes up
        with urllib.request.urlopen(urllib.request.Request(base + "/api/v1/whoami", headers={"Authorization": "Bearer " + token}),
                                    timeout=30) as r:
            who = json.load(r)
    except urllib.error.HTTPError as e:
        try:
            print("portal: %s" % json.load(e).get("error", "HTTP %d" % e.code), file=sys.stderr)
        except ValueError:
            print("portal: HTTP %d" % e.code, file=sys.stderr)
        return 1
    except OSError as e:
        print("portal: %s does not answer (%s)" % (base, e), file=sys.stderr)
        return 1
    print("portal: %s, as %s" % (base, who.get("name", "?")))
    files = [("package", a.tar.name, a.tar.read_bytes(), "application/x-tar")]
    if a.shots and a.shots.is_dir():
        for p in sorted(a.shots.glob("*.png"))[:6]:
            files.append(("shots", p.name, p.read_bytes(), "image/png"))
    body, ctype = multipart({"lang": a.lang, "submit": "0" if a.no_submit else "1"}, files)
    req = urllib.request.Request(base + "/api/v1/upload", data=body, method="POST",
                                 headers={"Content-Type": ctype, "Authorization": "Bearer " + token})
    try:
        with urllib.request.urlopen(req, timeout=300) as r:
            res = json.load(r)
    except urllib.error.HTTPError as e:
        try:
            res = json.load(e)
        except ValueError:
            res = {"error": "HTTP %d" % e.code}
        if "checks" not in res:
            print("portal: %s" % res.get("error", "HTTP %d" % e.code), file=sys.stderr)
            return 1
    marks = {"ok": "  ok  ", "warn": "  !   ", "error": "  ✗   "}
    for c in res.get("checks", []):
        title, detail = c["words"]
        print("%s%s%s" % (marks.get(c["level"], "  ?   "), title, (": " + detail) if detail else ""))
    status = res.get("status", "")
    if status == "in_review":
        print("portal: %s %s sent to review: %s" % (res["app"], res.get("version", ""), res["url"]))
    elif status == "ready":
        print("portal: checks green, not sent to review: %s" % res["url"])
    else:
        print("portal: fix what is marked and upload again%s" % (": " + res["url"] if res.get("url") else ""), file=sys.stderr)
        return 1
    return 0


if __name__ == "__main__":
    sys.exit(main())
