"""Build a local HTML replay from the shared C++17 core. No device transport."""
import json
import os
from pathlib import Path
import re
import subprocess
import sys
import tempfile

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[1]
OUT = ROOT / "build" / "w014c"


def main():
    OUT.mkdir(parents=True, exist_ok=True)
    exe = OUT / ("trace.exe" if os.name == "nt" else "trace")
    subprocess.run([
        os.environ.get("CXX", "g++"), "-std=c++17", "-O2", "-Wall", "-Wextra",
        "-Inavigation", "-Inative", "navigation/navigation_core.cpp",
        "native/map_projection.cpp", HERE / "trace.cpp", "-o", exe,
    ], cwd=ROOT, check=True)
    trace = json.loads(subprocess.check_output([exe]))
    if len(trace) != 120:
        raise ValueError("Incomplete route")
    page = OUT / "album-map.html"
    template = (HERE / "template.html").read_text(encoding="utf-8")
    page.write_text(template.replace("/*TRACE*/[]", json.dumps(trace)), encoding="utf-8")
    print(page)
    if "--check" not in sys.argv:
        return
    with tempfile.TemporaryDirectory(ignore_cleanup_errors=True) as tmp:
        dom = subprocess.check_output([
            os.environ.get("BROWSER_BIN", "google-chrome"), "--headless=new",
            "--disable-gpu", "--disable-background-networking", "--disable-sync",
            "--disable-extensions", "--no-first-run", "--no-default-browser-check",
            "--disable-component-update", "--host-resolver-rules=MAP * ~NOTFOUND",
            "--user-data-dir=" + tmp, "--dump-dom", page.as_uri() + "#check",
        ], timeout=45)
    match = re.search(rb"<body>PASS (.+?)\s*</body>", dom)
    if not match:
        raise RuntimeError("Album map browser checks failed")
    print("PASS album map", json.dumps(json.loads(match[1])))


if __name__ == "__main__":
    main()
