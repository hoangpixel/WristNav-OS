"""Run local W0.2 UI checks in Windows Edge. No watch or upstream files needed."""
import json
import os
from pathlib import Path
import re
import shutil
import subprocess
import tempfile

CHECKS = r"""
const results = [];
function check(value, name) {
  if (!value) throw Error(name);
  results.push(name);
}
const read = id => document.getElementById(id).textContent;
const tap = id => document.getElementById(id).click();
function setBattery(n) {
  const slider = document.getElementById("battery");
  slider.value = n;
  slider.dispatchEvent(new Event("input"));
}
function layout() {
  const bounds = selector => document.querySelector(selector).getBoundingClientRect();
  const face = bounds("#face");
  const a = bounds("#time"), b = bounds("mark"), c = bounds("#percent");
  return face.width === 320 && face.height === 385 &&
    a.right < b.left && b.right < c.left && bounds("#cell").right + 5 <= face.right &&
    bounds("#date").bottom <= bounds("#route").top &&
    bounds("#route").bottom === face.bottom;
}
function finish(error) {
  document.body.textContent = "W02:" + JSON.stringify({results, error});
}
try {
  check(layout(), "320x385");
  check(document.getElementById("play").disabled && /^\d\d:\d\d$/.test(read("hm")), "local");
  tap("leap");
  check(read("hm")==="23:59" && read("sec")==="59", "before midnight");
  tap("second");
  check(read("date")==="T3 · 29/02/2028" && read("hm")==="00:00", "leap day");
  tap("minute");
  check(read("hm")==="00:01" && read("sec")==="00", "minute");
  tap("year");
  tap("second");
  check(read("date")==="T6 · 01/01/2027" && read("hm")==="00:00", "new year");
  for (const n of [0, 1, 15, 16, 99, 100]) {
    setBattery(n);
    check(read("percent")===n+"%" && document.getElementById("level").style.width===n+"%" &&
          layout() && read("date")==="T6 · 01/01/2027", "battery "+n);
  }
  tap("missing");
  check(read("percent")==="—" && document.getElementById("battery").disabled, "unknown");
  tap("missing");
  check(read("percent")==="100%" && layout(), "restored");
  tap("play");
  setTimeout(() => {
    try {
      tap("play");
      const sec = read("sec");
      check(sec==="01", "automatic tick");
      setTimeout(() => {
        try {
          check(read("sec")===sec, "pause");
          tap("local");
          check(document.getElementById("second").disabled && read("percent")==="100%", "resume local");
          finish("");
        } catch (e) { finish(e.message); }
      },1200);
    } catch (e) { finish(e.message); }
  },1300);
} catch (e) { finish(e.message); }
"""


def main():
    here = Path(__file__).resolve().parent
    edge = next(Path(os.environ[k]) / "Microsoft/Edge/Application/msedge.exe"
                for k in ("ProgramFiles(x86)", "ProgramFiles", "LOCALAPPDATA")
                if k in os.environ and
                (Path(os.environ[k]) / "Microsoft/Edge/Application/msedge.exe").is_file())
    with tempfile.TemporaryDirectory(ignore_cleanup_errors=True) as temp:
        root = Path(temp)
        for name in ("widgets.js", "wristnav-demo.png"):
            shutil.copyfile(here / name, root / name)
        page = root / "test.html"
        html = (here / "widgets.html").read_text(encoding="utf-8")
        page.write_text(html.replace("</html>", '<script src="test.js"></script></html>'), encoding="utf-8")
        (root / "test.js").write_text(CHECKS, encoding="utf-8")
        run = subprocess.run([
            edge, "--headless=new", "--disable-gpu", "--no-first-run", "--disable-extensions",
            "--disable-sync", "--disable-background-networking", "--disable-component-update",
            "--user-data-dir=" + str(root / "profile"), "--host-resolver-rules=MAP * ~NOTFOUND",
            "--virtual-time-budget=4000", "--dump-dom", page.as_uri(),
        ], capture_output=True, check=True, timeout=45)
    match = re.search(r"<body>W02:(\{.*?\})\s*</body>", run.stdout.decode("utf-8"))
    if not match:
        raise RuntimeError("No test result from Edge")
    report = json.loads(match[1])
    if report["error"] or len(report["results"]) != 17:
        raise RuntimeError(report)
    print("PASS 17/17:", ", ".join(report["results"]))


if __name__ == "__main__":
    main()
