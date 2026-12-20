"""Offline desktop renderer for the exact W0.8 WristNav V0.0.3 design."""
import argparse
from datetime import datetime, timedelta
from hashlib import sha256
import json
from pathlib import Path
import sys
from tempfile import mkdtemp

sys.path.insert(0, str(Path(__file__).resolve().parent))
from gen2_assets import BUILD, check, decode, pinned, png
from gen2_validator import image

MODEL_HASH = "ee948424c7b0ee8b579aecf6cd696c9fdebe710606247c8a9208ec73fb5da5a4"
WIDTH, HEIGHT = 320, 385
DAYS = ("T2", "T3", "T4", "T5", "T6", "T7", "CN")
DATE_FORMAT = "%Y-%m-%d %H:%M"


def blend(canvas, rgba, w, h, x, y):
    """Straight alpha over the opaque watch background, rounded to nearest."""
    check(len(canvas) == WIDTH*HEIGHT*4 and len(rgba) == w*h*4, "pixel size")
    check(0 < w <= WIDTH and 0 < h <= HEIGHT and
          0 <= x <= WIDTH-w and 0 <= y <= HEIGHT-h, "layer bounds")
    if w == WIDTH and rgba[3::4] == b"\xff"*(w*h):
        canvas[4*y*w:4*(y+h)*w] = rgba
        return
    for row in range(h):
        dst = 4*((row+y)*WIDTH+x)
        for src in range(row*w*4, (row+1)*w*4, 4):
            alpha = rgba[src+3]
            if alpha == 255:
                canvas[dst:dst+4] = rgba[src:src+4]
            elif alpha:
                for c in range(3):
                    canvas[dst+c] = (rgba[src+c]*alpha + canvas[dst+c]*(255-alpha)+127)//255
            dst += 4


def values(when, battery):
    check(isinstance(when, datetime) and when.tzinfo is None, "expected local time")
    check(type(battery) is int and 0 <= battery <= 100, "battery must be an integer from 0 to 100")
    return {"0811": when.hour, "1011": when.minute, "2012": DAYS[when.weekday()],
            "1812": when.day, "1012": when.month, "0841": battery}


class Face:
    def __init__(self, path):
        # Pin the exact manifest before trusting any file name, size, ID or link.
        with path.open("rb") as stream:
            raw = stream.read(65537)
        check(len(raw) <= 65536 and sha256(raw).hexdigest() == MODEL_HASH,
              "expected the unmodified W0.8 --save JSON")
        model = json.loads(raw)
        records = {row["id"] for row in model["records"]}
        check(len(records) == len(model["records"]) == 17, "record IDs")
        self.layers = []
        sprites = {}
        self.count = 0
        for name, asset in model["images"].items():
            w, h = asset["width"], asset["height"]
            frames = {}
            for row in asset["frames"]:
                data = pinned(path.parent/row["file"], row["sha256"], row["size"])
                check(image(data, w, h, pinned=False)["status"] == "PASS", "strict audit")
                frames[row["label"]] = decode(w, h, data)[2]
                self.count += 1
            if name != "preview":
                check(asset["id"] in records, "image ID")
                sprites[asset["id"]] = (w, h, frames)
        check(self.count == 29, "incomplete assets")
        for widget in model["widgets"]:
            check(widget["id"] in records and widget["target"] in records, "widget link")
            key = widget.get("array", widget["target"])
            check(key in sprites, "image link")
            self.layers.append((widget, *sprites[key]))

    def render(self, when, battery):
        state = values(when, battery)
        canvas = bytearray(b"\0\0\0\xff"*(WIDTH*HEIGHT))
        for widget, w, h, frames in self.layers:
            if "source" not in widget:
                labels = list(frames)
            else:
                value = state[widget["source"]]
                n = widget["digits"]
                labels = str(value).zfill(n) if n else [value]
                check(len(labels) == (n or 1), "field width")
            step = w+(widget.get("spacing") or 0)
            for i, label in enumerate(labels):
                blend(canvas, frames[label], w, h, widget["x"]+i*step, widget["y"])
        return bytes(canvas)


def screenshot(pixels):
    root = BUILD/"w09"
    root.mkdir(parents=True, exist_ok=True)
    path = Path(mkdtemp(prefix="shot-", dir=root))/"wristnav-v0.0.3.png"
    path.write_bytes(png(WIDTH, HEIGHT, pixels))
    return path


def desktop(face, when, battery):
    import tkinter as tk
    from tkinter import ttk

    root = tk.Tk()
    root.title("WristNav   /   Offline watchface")
    root.configure(bg="#101c26")
    root.resizable(False, False)
    mint = "#5dfcd4"
    panel = tk.Frame(root, bg="#101c26", padx=24, pady=16)
    panel.pack(side="right", fill="both")
    display = tk.Label(root, borderwidth=0, highlightthickness=0, bg="#081522")
    display.pack(side="left", padx=(18, 0), pady=18)
    status = tk.StringVar()
    clock = tk.StringVar()
    percent = tk.IntVar(value=battery)
    editing = tk.StringVar()
    simulated = when
    last = None

    def title(text, color="#c7d4de", size=10):
        tk.Label(panel, text=text, bg="#101c26", fg=color,
                 font=("Segoe UI", size, "bold")).pack(anchor="w", pady=(6, 3))

    def draw():
        nonlocal last
        now = simulated or datetime.now()
        key = (now.replace(second=0, microsecond=0), percent.get())
        if key != last:
            pixels = face.render(*key)
            display.photo = tk.PhotoImage(data=png(WIDTH, HEIGHT, pixels))
            display.configure(image=display.photo)
            display.pixels = pixels
            last = key
        clock.set(("Mô phỏng" if simulated else "Giờ máy") + now.strftime("  ·  %H:%M:%S"))

    def tick():
        draw()
        root.after(500, tick)

    def set_time(value):
        nonlocal simulated
        simulated = value
        editing.set((value or datetime.now()).strftime(DATE_FORMAT))
        status.set("")
        draw()

    def apply(minutes=0):
        try:
            value = datetime.strptime(editing.get(), DATE_FORMAT)+timedelta(minutes=minutes)
        except (ValueError, OverflowError):
            status.set("Ngày hoặc giờ không hợp lệ")
            return
        set_time(value)

    def save():
        draw()
        path = screenshot(display.pixels)
        status.set("Đã lưu trong build/w09/" + path.parent.name)
        print(path, flush=True)

    title("WRISTNAV   /   V0.0.3", mint, 14)
    title("Mô phỏng offline  ·  320 × 385")
    tk.Label(panel, textvariable=clock, bg="#101c26", fg=mint,
             font=("Segoe UI", 12)).pack(anchor="w", pady=6)
    title("Ngày giờ   YYYY-MM-DD HH:MM")
    ttk.Entry(panel, textvariable=editing, font=("Consolas", 12)).pack(fill="x")
    buttons = tk.Frame(panel, bg="#101c26")
    buttons.pack(fill="x", pady=6)
    for text, action in (("Áp dụng", apply), ("+1 phút", lambda: apply(1)),
                         ("Giờ máy", lambda: set_time(None))):
        ttk.Button(buttons, text=text, command=action).pack(side="left", expand=True, fill="x")
    title("Pin mô phỏng (%)")
    tk.Scale(panel, from_=0, to=100, orient="horizontal", variable=percent,
             bg="#101c26", fg=mint, highlightthickness=0, troughcolor="#264153",
             command=lambda _: draw()).pack(fill="x")
    title("Tuyến minh họa tĩnh  ·  T2 đến CN")
    ttk.Button(panel, text="Lưu PNG", command=save).pack(fill="x", pady=6)
    tk.Label(panel, textvariable=status, bg="#101c26", fg=mint, width=38).pack()
    root.bind("<Return>", lambda _: apply())
    set_time(when)
    tick()
    root.mainloop()


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("model", type=Path)
    parser.add_argument("--at", help="freeze local time at YYYY-MM-DD HH:MM")
    parser.add_argument("--battery", type=int, default=85)
    parser.add_argument("--png", action="store_true", help="save a snapshot without the GUI")
    args = parser.parse_args()
    try:
        when = datetime.strptime(args.at, DATE_FORMAT) if args.at is not None else None
        values(when or datetime.now(), args.battery)
        face = Face(args.model)
        if args.png:
            print(screenshot(face.render(when or datetime.now(), args.battery)))
        else:
            desktop(face, when, args.battery)
    except (ValueError, OSError) as exc:
        parser.error(str(exc))


if __name__ == "__main__":
    main()
