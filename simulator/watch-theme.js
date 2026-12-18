"use strict";

const WATCH_THEME_KEY = "wristnav.watch-theme";
const WATCH_THEME_MODES = ["light", "dark", "auto"];

function readWatchTheme(getStorage) {
  try {
    const mode = getStorage().getItem(WATCH_THEME_KEY);
    if (WATCH_THEME_MODES.includes(mode)) return mode;
  } catch {
    // Storage may be unavailable for local files or blocked by the browser.
  }
  return "dark";
}

function saveWatchTheme(getStorage, mode) {
  try {
    getStorage().setItem(WATCH_THEME_KEY, mode);
  } catch {
    // The active preference remains in memory for this session.
  }
}

function watchThemeAt(mode, date) {
  if (mode !== "auto") return mode;
  const hour = date.getHours();
  return hour >= 6 && hour < 18 ? "light" : "dark";
}

function createSimulatedClock(now, initialDate) {
  let baseTime = initialDate.getTime();
  let startedAt = now();

  function read() {
    return new Date(baseTime + now() - startedAt);
  }

  function setTime(value) {
    if (!/^([01]\d|2[0-3]):[0-5]\d$/.test(value)) return false;
    const [hour, minute] = value.split(":").map(Number);
    const date = read();
    date.setHours(hour, minute, 0, 0);
    baseTime = date.getTime();
    startedAt = now();
    return true;
  }

  return { read, setTime };
}

function watchClockInputValue(date) {
  return [date.getHours(), date.getMinutes()].map(value => String(value).padStart(2, "0")).join(":");
}
