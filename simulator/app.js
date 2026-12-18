"use strict";

const elements = Object.fromEntries([...document.querySelectorAll("[id]")].map(node => [
  node.id.replace(/-([a-z])/g, (_, letter) => letter.toUpperCase()), node
]));
const renderer = createWatchRenderer(elements);
const clock = createSimulatedClock(() => performance.now(), new Date());
const getThemeStorage = () => window.localStorage;
let themeMode = readWatchTheme(getThemeStorage);
let elapsedOffset = 0;
const now = () => performance.now() + elapsedOffset;
let state = createNavigationState();
let scenario = SCENARIOS.left;
let progress = 0.32;
let condition = "navigation";
let face = "navigation";
let autoplay = null;
let rerouteTimer = null;
let feedbackTimer = null;
let renderedStatus = null;

const packetMessages = {
  accepted: "Đã nhận dữ liệu mô phỏng.",
  expired: "Đã bỏ qua gói đến sau khi hết hạn.",
  outOfOrder: "Đã bỏ qua gói cũ hơn chỉ dẫn hiện tại.",
  offline: "Mất kết nối · gói chưa được nhận.",
  future: "Đã bỏ qua gói có thời điểm gửi không hợp lệ."
};

const transport = createMockTransport({
  now,
  schedule: (callback, delay) => window.setTimeout(callback, delay),
  cancel: timer => window.clearTimeout(timer),
  deliver(packet) {
    const received = receiveNavigationPacket(state, packet, now());
    state = received.state;
    elements.transportFeedback.textContent = packetMessages[received.result];
    render();
  }
});

function syncClockInput(date) {
  if (document.activeElement === elements.watchTime) return;
  const value = watchClockInputValue(date);
  if (elements.watchTime.value !== value) elements.watchTime.value = value;
}

function render(date = clock.read()) {
  const theme = watchThemeAt(themeMode, date);
  if (elements.watchScreen.dataset.theme !== theme) renderer.setTheme(theme);
  syncClockInput(date);
  const view = navigationView(state, now());
  renderer.render(view, face, date);
  renderedStatus = view.status;
  const displayedCondition = view.status === "expired" ? "expired" : condition;
  for (const button of elements.conditions.querySelectorAll("button")) {
    button.setAttribute("aria-pressed", String(button.dataset.condition === displayedCondition));
  }
  const percent = Math.round(progress * 100);
  elements.progress.value = percent;
  elements.progressValue.textContent = percent + "%";
}

function send(delay = 0) {
  transport.send({ status: condition, progress, scenario }, delay);
}

function showFeedback(kind, text) {
  window.clearTimeout(feedbackTimer);
  elements.watchCase.removeAttribute("data-input");
  // Restart the pulse and the vibration animation when inputs arrive rapidly.
  void elements.watchCase.offsetWidth;
  elements.watchCase.dataset.input = kind;
  elements.deviceFeedback.textContent = text;
  feedbackTimer = window.setTimeout(() => {
    elements.watchCase.removeAttribute("data-input");
    elements.deviceFeedback.textContent = "";
  }, 1100);
}

function toggleFace(kind) {
  face = face === "clock" ? "navigation" : "clock";
  showFeedback(kind, kind === "button" ? "Đã bấm nút vật lý" : "Đã chạm màn hình");
  render();
}

function stopPlayback() {
  window.clearInterval(autoplay);
  autoplay = null;
  elements.autoplay.setAttribute("aria-pressed", "false");
  elements.autoplay.textContent = "▶ Chạy tuyến";
}

function cancelReroute() {
  window.clearTimeout(rerouteTimer);
  rerouteTimer = null;
}

function setCondition(next) {
  cancelReroute();
  if (next !== "navigation") stopPlayback();
  face = "navigation";
  if ((next === "navigation" || next === "expired") && progress >= 1) progress = 0;

  if (next === "expired") {
    // Reproduce elapsed time for the last guidance packet without making the user wait.
    condition = "navigation";
    state = setNavigationConnection(state, true);
    send();
    elapsedOffset += GUIDANCE_TTL_MS;
    elements.transportFeedback.textContent = "Đã mô phỏng thời hạn 15 giây.";
    render();
    return;
  }

  condition = next;
  state = setNavigationConnection(state, next !== "offline");
  if (next === "offline") {
    transport.clearPending();
    elements.transportFeedback.textContent = "Đã ngắt kết nối mô phỏng.";
    render();
    return;
  }
  if (next === "arrived") {
    progress = 1;
    showFeedback("vibration", "Đang rung · đã đến nơi");
  }
  if (next === "rerouting") {
    transport.clearPending();
    rerouteTimer = window.setTimeout(() => {
      rerouteTimer = null;
      scenario = ALTERNATE_ROUTE;
      progress = 0;
      condition = "navigation";
      for (const button of elements.maneuvers.querySelectorAll("button")) {
        button.setAttribute("aria-pressed", "false");
      }
      send();
      elements.transportFeedback.textContent = "Đã nhận tuyến thay thế.";
    }, 2200);
  }
  send();
}

function setProgress(next) {
  const previous = progress;
  progress = Math.min(1, Math.max(0, next));
  if (condition === "arrived" && progress < 1) condition = "navigation";
  if (condition === "navigation" && progress >= 1) {
    setCondition("arrived");
    return;
  }
  if (condition === "navigation" && previous < scenario.turnAt && progress >= scenario.turnAt) {
    showFeedback("vibration", "Đang rung · qua điểm rẽ");
  }
  if (condition === "offline") render();
  else send();
}

function showThemeSelection() {
  for (const button of elements.themeOptions.querySelectorAll("[data-mode]")) {
    button.setAttribute("aria-pressed", String(button.dataset.mode === themeMode));
  }
}

elements.themeOptions.addEventListener("click", event => {
  const button = event.target.closest("[data-mode]");
  if (!button || button.dataset.mode === themeMode) return;
  themeMode = button.dataset.mode;
  saveWatchTheme(getThemeStorage, themeMode);
  showThemeSelection();
  render();
});

elements.watchTime.addEventListener("change", () => {
  if (!clock.setTime(elements.watchTime.value)) {
    elements.watchTime.value = watchClockInputValue(clock.read());
  }
  render();
});

elements.maneuvers.addEventListener("click", event => {
  const selected = event.target.closest("[data-scenario]");
  if (!selected) return;
  transport.clearPending();
  scenario = SCENARIOS[selected.dataset.scenario];
  progress = 0;
  for (const button of elements.maneuvers.querySelectorAll("button")) {
    button.setAttribute("aria-pressed", String(button === selected));
  }
  setCondition("navigation");
});

elements.conditions.addEventListener("click", event => {
  const selected = event.target.closest("[data-condition]");
  if (selected) setCondition(selected.dataset.condition);
});

elements.progress.addEventListener("input", () => setProgress(Number(elements.progress.value) / 100));
elements.step.addEventListener("click", () => setProgress(progress + 0.05));
elements.reset.addEventListener("click", () => {
  stopPlayback();
  transport.clearPending();
  progress = 0;
  setCondition("navigation");
});
elements.autoplay.addEventListener("click", () => {
  if (autoplay !== null) {
    stopPlayback();
    return;
  }
  setCondition("navigation");
  elements.autoplay.setAttribute("aria-pressed", "true");
  elements.autoplay.textContent = "Ⅱ Tạm dừng";
  autoplay = window.setInterval(() => setProgress(progress + 0.02), 950);
});

elements.sendNow.addEventListener("click", () => send());
elements.sendLate.addEventListener("click", () => {
  transport.clearPending();
  send(16000);
  elements.transportFeedback.textContent = "Gói sẽ đến sau 16 giây.";
});
elements.openNav.addEventListener("click", () => toggleFace("touch"));
elements.screenTouch.addEventListener("click", () => toggleFace("touch"));
elements.touchControl.addEventListener("click", () => toggleFace("touch"));
elements.watchButton.addEventListener("click", () => toggleFace("button"));
elements.buttonControl.addEventListener("click", () => toggleFace("button"));
elements.vibrateControl.addEventListener("click", () => showFeedback("vibration", "Đang rung mô phỏng"));

window.setInterval(() => {
  const date = clock.read();
  const theme = watchThemeAt(themeMode, date);
  if (navigationView(state, now()).status !== renderedStatus || theme !== elements.watchScreen.dataset.theme) {
    render(date);
  } else {
    syncClockInput(date);
    renderer.renderClock(date);
  }
}, 250);

showThemeSelection();
send();
