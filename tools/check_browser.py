"""Run the repository's offline HTML tests using a disposable Chromium profile."""
import base64
import os
from pathlib import Path
import re
import runpy
import subprocess
import tempfile


def render(page, fragment=""):
    with tempfile.TemporaryDirectory(ignore_cleanup_errors=True) as profile:
        return subprocess.run([
            os.environ.get("BROWSER_BIN", "google-chrome"),
            "--headless=new", "--disable-gpu", "--no-first-run",
            "--disable-background-networking", "--disable-extensions",
            "--disable-component-update", "--disable-sync", "--no-default-browser-check",
            "--user-data-dir=" + profile, "--host-resolver-rules=MAP * ~NOTFOUND",
            "--dump-dom", page.resolve().as_uri() + fragment,
        ], stdout=subprocess.PIPE, timeout=45, check=True).stdout


def simulator():
    dom = render(Path("tests/simulator.html"))
    count = len(re.findall(rb"<li>", dom))
    if (b'data-result="passed"' not in dom or count < 14
            or not re.search(rb'id="summary"[^>]*>' + f"{count}/{count} ".encode(), dom)):
        raise SystemExit(dom.decode("utf-8", errors="replace")[:4000])
    print(f"PASS simulator: {count}/{count}")


def watchface():
    folder = Path("watchface")
    if not folder.exists():
        print("SKIP watchface: W0.1 is absent on this branch")
        return
    for name in ("demo.html", "face.js", "verify.py"):
        if not (folder / name).is_file():
            raise SystemExit(f"Incomplete W0.1 checkout: missing {name}")
    # The demo exposes raw pixels, its flat package and the displayed pixels.
    dom = render(folder / "demo.html", "#verify")
    match = re.search(rb"<body>\s*([A-Za-z0-9+/=|]+)\s*</body>", dom)
    if not match:
        raise SystemExit("Missing W0.1 canvas data")
    original, data, displayed = [base64.b64decode(s, validate=True)
                                 for s in match[1].split(b"|")]
    verifier = runpy.run_path(str(folder / "verify.py"))
    verifier["decode"](verifier["inspect"](data), original, displayed)
    print(f"PASS W0.1 RGB565: {len(data)} bytes, 320 x 385")


if __name__ == "__main__":
    simulator()
    watchface()
