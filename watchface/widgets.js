// W0.2 is a browser view, never a firmware or watchface serializer.
"use strict";
const byId = id => document.getElementById(id);
const two = n => String(n).padStart(2, "0");
const scenarios = {
  leap: Date.UTC(2028, 1, 28, 23, 59, 59),
  year: Date.UTC(2026, 11, 31, 23, 59, 59),
};
let source = "local", running = false, base = 0, started = 0;
let timer;
const modelTime = () => base + (running ? performance.now() - started : 0);

function showTime(date, local) {
  // Simulated dates use a UTC calendar to avoid local daylight saving jumps.
  const field = name => date["get" + (local ? "" : "UTC") + name]();
  const week = ["CN","T2","T3","T4","T5","T6","T7"][field("Day")];
  byId("hm").textContent = two(field("Hours")) + ":" + two(field("Minutes"));
  byId("sec").textContent = two(field("Seconds"));
  byId("date").textContent = week + " · " + two(field("Date")) + "/" +
    two(field("Month")+1) + "/" + field("FullYear");
}

function refresh() {
  clearTimeout(timer);
  const local = source === "local";
  const now = local ? Date.now() : modelTime();
  showTime(new Date(now), local);
  if (!document.hidden && (local || running)) {
    timer = setTimeout(refresh, Math.max(1, Math.ceil(1000 - now % 1000)));
  }
}

function syncControls() {
  for (const id of ["local", "leap", "year"]) {
    byId(id).setAttribute("aria-pressed", String(source === id));
  }
  for (const id of ["play","second","minute"]) byId(id).disabled = source === "local";
  byId("play").textContent = running ? "Tạm dừng" : "Chạy";
  byId("state").textContent = source === "local" ? "Giờ máy tính" :
    running ? "Mô phỏng · Đang chạy" : "Mô phỏng · Tạm dừng";
  refresh();
}

function selectSource(id) {
  source = id;
  base = scenarios[id] ?? 0;
  running = false;
  syncControls();
}

function showBattery() {
  const unknown = byId("missing").checked;
  const value = byId("battery").valueAsNumber;
  byId("battery").disabled = unknown;
  byId("reading").textContent = unknown ? "Chưa rõ" : value + "%";
  byId("percent").textContent = unknown ? "—" : value + "%";
  byId("level").style.width = unknown ? "0%" : value + "%";
  byId("level").style.background = value <= 15 ? "#ffcb66" : "#50ffbd";
}

for (const id of ["local","leap","year"]) byId(id).onclick = () => selectSource(id);
byId("play").onclick = () => {
  base = modelTime();
  started = performance.now();
  running = !running;
  syncControls();
};
byId("second").onclick = () => { base += 1000; refresh(); };
byId("minute").onclick = () => { base += 60000; refresh(); };
byId("battery").oninput = showBattery;
byId("missing").onchange = showBattery;
document.addEventListener("visibilitychange", refresh);
window.addEventListener("pageshow", refresh);
window.addEventListener("pagehide", () => clearTimeout(timer));
selectSource("local");
showBattery();
