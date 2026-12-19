"""Offline checks for the single-image WristNav DEMO profile only. Python 3.10+."""
import argparse
import base64
import hashlib
import os
from pathlib import Path
import re
import struct
import subprocess
import sys
import tempfile
import zlib

PAGE = Path(__file__).resolve().with_name("demo.html")
OUT = PAGE.parent.parent / "build" / "w01"
WIDTH, HEIGHT = 320, 385
COUNT = WIDTH * HEIGHT
SIZE = 246872
PROBE_HASH = "063eca55c3e9c1c4284f95d79cc4b874734dd080cd2077d19cc10b8c2bf95a03"


def require(condition, message):
    if not condition:
        raise ValueError(message)


def render():
    relative = "Microsoft/Edge/Application/msedge.exe"
    choices = [Path(os.environ[k]) / relative
               for k in ("ProgramFiles(x86)", "ProgramFiles", "LOCALAPPDATA") if k in os.environ]
    edge = next((file for file in choices if file.is_file()), None)
    require(edge, "Microsoft Edge not found. Use demo.html and verify the exported file.")
    with tempfile.TemporaryDirectory(ignore_cleanup_errors=True) as profile:
        run = subprocess.run([
            edge, "--headless=new", "--disable-gpu", "--no-first-run",
            "--no-default-browser-check", "--disable-background-networking",
            "--disable-component-update", "--disable-extensions", "--disable-sync",
            "--user-data-dir=" + profile, "--host-resolver-rules=MAP * ~NOTFOUND",
            "--dump-dom", PAGE.as_uri() + "#verify",
        ], capture_output=True, timeout=45, check=True)
    match = re.search(rb"<body>\s*([A-Za-z0-9+/=|]+)\s*</body>", run.stdout)
    require(match, "Missing render data from Edge")
    return tuple(base64.b64decode(p, validate=True) for p in match[1].split(b"|"))


def inspect(data):
    """Check every field, including padding. Accept only this flat profile."""
    require(len(data) == SIZE, "Unexpected length")
    fields = struct.unpack_from("<10I", data)
    require(fields == (0x1234A55A, 65536, 0, 0, SIZE, 65536, 1, 0x20003, 464, 0),
            "Header, count or table boundary mismatch")
    require(data[40:104] == b"wristnav_demo_w01".ljust(64, b"\0"), "Unexpected ID")
    require(data[104:168] == b"WristNav DEMO".ljust(64, b"\0"), "Unexpected title")
    require(not any(data[168:448]), "Unexpected reserved bytes")
    kind, flags, offset, length = struct.unpack_from("<4I", data, 448)
    require((kind, flags) == (0x02000001, 0), "Not the expected main image")
    require(offset == fields[8] and length == 8 + 2*COUNT and offset + length == len(data),
            "Image overlaps table, contains a gap or does not end at EOF")
    require(struct.unpack_from("<BBHHH", data, offset) == (40, 6, 0, WIDTH, HEIGHT),
            "Expected a 320 x 385 RGB565 image")
    return data[offset + 8:]


def decode(payload, original=None, displayed=None):
    """Decode the stored colors. Independently compare with both canvas frames."""
    if original is not None:
        require(len(original) == len(displayed) == COUNT*4, "Bad canvas dimensions")
    result = bytearray()
    for i, (pixel,) in enumerate(struct.iter_unpack("<H", payload)):
        r, g, b = pixel >> 11, (pixel >> 5) & 63, pixel & 31
        color = bytes((r*8 + r//4, g*4 + g//16, b*8 + b//4))
        result.extend(color)
        if original is not None:
            x, y, z, a = original[i*4:i*4+4]
            require((x//8, y//4, z//8, a) == (r, g, b, 255), f"Source mismatch at {i}")
            require(displayed[i*4:i*4+4] == color + b"\xff", f"Preview mismatch at {i}")
    return bytes(result)


def png(rgb):
    """Encode the preview from the checked resource, without external libraries."""
    def chunk(tag, body):
        return (struct.pack(">I", len(body)) + tag + body
                + struct.pack(">I", zlib.crc32(tag + body)))

    stride = WIDTH * 3
    rows = b"".join(b"\0" + rgb[i:i+stride] for i in range(0, len(rgb), stride))
    header = struct.pack(">IIBBBBB", WIDTH, HEIGHT, 8, 2, 0, 0, 0)
    return (b"\x89PNG\r\n\x1a\n" + chunk(b"IHDR", header)
            + chunk(b"IDAT", zlib.compress(rows, 9)) + chunk(b"IEND", b""))


def crosscheck(path, data, original):
    """Pass only a reviewed, hash-pinned ProbeWatch module to a separate interpreter."""
    require(original is not None, "Use --build with --probewatch")
    source = sys.stdin.buffer.read() if path == "-" else Path(path).read_bytes()
    source = source.replace(b"\r\n", b"\n")
    require(hashlib.sha256(source).hexdigest() == PROBE_HASH, "Unknown ProbeWatch source")
    # Recreate the raw resource from the original RGBA, not the package being tested.
    raw = bytearray()
    for r, g, b, _ in struct.iter_unpack("4B", original):
        raw.extend(struct.pack("<H", ((r & 248) << 8) | ((g & 252) << 3) | (b >> 3)))
    client = """
import sys
stream = sys.stdin.buffer
module = {"__name__": "watchface_bin"}
exec(compile(stream.read(int(sys.argv[1])), "watchface_bin.py", "exec"), module)
candidate = stream.read(246872)
errors = module["WatchFaceInfo"].inspect_bytes(candidate).validate()
if errors:
    raise ValueError(errors)
reference = module["build"]({
    "face_id": "wristnav_demo_w01", "name": "WristNav DEMO",
    "resources": [{"width": 320, "height": 385, "data": stream.read()}],
})
sys.stdout.buffer.write(reference)
"""
    result = subprocess.run(
        [sys.executable, "-I", "-S", "-B", "-c", client, str(len(source))],
        input=source + data + raw, stdout=subprocess.PIPE, check=True, timeout=15,
    )
    require(result.stdout == data, "ProbeWatch and browser packages differ")
    print("PASS ProbeWatch e0f9ef2 validation and byte-for-byte rebuild")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    mode = parser.add_mutually_exclusive_group(required=True)
    mode.add_argument("--build", action="store_true", help="Render locally with Edge")
    mode.add_argument("file", nargs="?", type=Path, help="Check a manually exported DEMO")
    parser.add_argument("--probewatch", help="Optional pinned watchface_bin.py path or - for stdin")
    args = parser.parse_args()
    if args.build:
        original, data, displayed = render()
    else:
        require(args.file.stat().st_size == SIZE, "Unexpected file size")
        data = args.file.read_bytes()
        original = displayed = None
    payload = inspect(data)
    preview = png(decode(payload, original, displayed))
    print(f"PASS flat profile: {len(data)} bytes, one {WIDTH}x{HEIGHT} RGB565 resource")
    if original is not None:
        print(f"PASS source and displayed colors: {COUNT} pixels")
    if args.probewatch:
        crosscheck(args.probewatch, data, original)
    OUT.mkdir(parents=True, exist_ok=True)
    if args.build:
        (OUT / "wristnav-demo.bin").write_bytes(data)
    (OUT / "wristnav-demo.png").write_bytes(preview)
    print("Package SHA-256:", hashlib.sha256(data).hexdigest())
    print("Decoded PNG:", OUT / "wristnav-demo.png")


if __name__ == "__main__":
    main()
