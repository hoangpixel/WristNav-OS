"use strict";

const results = [];
function test(name, run) {
  try {
    run();
    results.push({ name, passed: true });
  } catch (error) {
    results.push({ name, passed: false, detail: error.message });
  }
}

function equal(actual, expected) {
  if (!Object.is(actual, expected)) throw new Error("Nhận " + actual + ", cần " + expected);
}

function packet(sequence, generatedAt, progress = 0, status = "navigation", scenario = SCENARIOS.left) {
  return { sequence, generatedAt, progress, status, scenario };
}

function viewFor(update, now = update.generatedAt) {
  const received = receiveNavigationPacket(createNavigationState(), update, now);
  return navigationView(received.state, now);
}

test("Khoảng cách giảm và tiến độ tăng sau cập nhật", () => {
  const initial = viewFor(packet(1, 100, 0.1));
  const later = viewFor(packet(2, 200, 0.3));
  equal(later.progress, 0.3);
  equal(later.remaining < initial.remaining, true);
  equal(later.turnDistance < initial.turnDistance, true);
  equal(later.etaSeconds < initial.etaSeconds, true);
});

test("Điểm đánh dấu được nội suy theo độ dài tuyến", () => {
  const split = splitRoute([[0, 0], [15, 0], [15, 5]], 0.5);
  equal(JSON.stringify(split.point), "[10,0]");
  equal(split.upcoming.length, 3);
});

test("Đủ năm kiểu chỉ dẫn", () => {
  for (const scenario of Object.values(SCENARIOS)) {
    equal(viewFor(packet(1, 100, 0, "navigation", scenario)).maneuver, scenario.maneuver);
  }
});

test("Qua điểm rẽ chuyển sang đi thẳng, cuối hành trình báo đến nơi", () => {
  equal(viewFor(packet(1, 100, SCENARIOS.left.turnAt)).maneuver, "straight");
  equal(viewFor(packet(2, 200, 1)).status, "arrived");
});

test("Mất kết nối ẩn chỉ dẫn và nối lại cần gói mới", () => {
  const started = receiveNavigationPacket(createNavigationState(), packet(1, 100), 100).state;
  const offline = setNavigationConnection(started, false);
  equal(navigationView(offline, 200).turnDistance, undefined);
  equal(receiveNavigationPacket(offline, packet(2, 200), 200).result, "offline");
  const reconnected = setNavigationConnection(offline, true);
  equal(navigationView(reconnected, 200).status, "waiting");
  equal(receiveNavigationPacket(reconnected, packet(1, 100), 200).result, "outOfOrder");
  equal(receiveNavigationPacket(reconnected, packet(2, 200), 200).result, "accepted");
});

test("Gói hết hạn mất hiệu lực đúng tại mốc 15 giây", () => {
  const ready = receiveNavigationPacket(createNavigationState(), packet(1, 100), 100).state;
  equal(navigationView(ready, 15099).status, "navigation");
  const expired = navigationView(ready, 15100);
  equal(expired.status, "expired");
  equal(expired.street, undefined);
  equal(expired.route, undefined);
  equal(receiveNavigationPacket(ready, packet(2, 100), 15100).result, "expired");
});

test("Gói đến đảo thứ tự không thay đổi chỉ dẫn", () => {
  const newer = receiveNavigationPacket(createNavigationState(), packet(2, 200, 0.4), 200).state;
  const received = receiveNavigationPacket(newer, packet(1, 100, 0.1), 400);
  equal(received.result, "outOfOrder");
  equal(navigationView(received.state, 400).progress, 0.4);
});

test("Reroute và mất GPS không xuất chỉ dẫn, tuyến thay thế có dữ liệu riêng", () => {
  for (const status of ["rerouting", "gps"]) {
    const hidden = viewFor(packet(1, 100, 0.2, status));
    equal(hidden.status, status);
    equal(hidden.street, undefined);
  }
  const replacement = viewFor(packet(2, 200, 0, "navigation", ALTERNATE_ROUTE));
  equal(replacement.street, ALTERNATE_ROUTE.street);
  equal(replacement.progress, 0);
});

test("Gói trễ giữ thời điểm gửi, huỷ gói mô phỏng đang chờ", () => {
  let now = 0;
  let latestTimer = 0;
  const pending = new Map();
  const received = [];
  const transport = createMockTransport({
    now: () => now,
    schedule(callback) {
      pending.set(++latestTimer, callback);
      return latestTimer;
    },
    cancel: timer => pending.delete(timer),
    deliver: update => received.push(update)
  });
  transport.send({ status: "navigation" }, 16000);
  now = 16000;
  pending.get(1)();
  pending.delete(1);
  equal(received[0].generatedAt, 0);
  equal(receiveNavigationPacket(createNavigationState(), received[0], now).result, "expired");
  transport.send({ status: "navigation" }, 16000);
  transport.clearPending();
  equal(pending.size, 0);
});

test("Tự động dùng mốc 06:00 và 18:00 của đồng hồ mô phỏng", () => {
  const dateAt = (hour, minute) => new Date(2026, 11, 18, hour, minute);
  equal(watchThemeAt("auto", dateAt(5, 59)), "dark");
  equal(watchThemeAt("auto", dateAt(6, 0)), "light");
  equal(watchThemeAt("auto", dateAt(17, 59)), "light");
  equal(watchThemeAt("auto", dateAt(18, 0)), "dark");
  equal(watchThemeAt("light", dateAt(23, 0)), "light");
  equal(watchThemeAt("dark", dateAt(12, 0)), "dark");
});

test("Đồng hồ mô phỏng tự tiến qua mốc ngày đêm", () => {
  let now = 0;
  const clock = createSimulatedClock(() => now, new Date(2026, 11, 18, 17, 59, 59));
  equal(watchThemeAt("auto", clock.read()), "light");
  now += 1000;
  equal(watchThemeAt("auto", clock.read()), "dark");
  equal(watchClockInputValue(clock.read()), "18:00");
  equal(clock.setTime("05:59"), true);
  now += 60000;
  equal(watchClockInputValue(clock.read()), "06:00");
  equal(watchThemeAt("auto", clock.read()), "light");
});

test("Giờ nhập không hợp lệ giữ đồng hồ đang chạy", () => {
  const clock = createSimulatedClock(() => 0, new Date(2026, 11, 18, 9, 5));
  equal(clock.setTime("24:00"), false);
  equal(clock.setTime("06:60"), false);
  equal(clock.setTime(""), false);
  equal(watchClockInputValue(clock.read()), "09:05");
});

test("Lưu và đọc lại cả ba chế độ giao diện", () => {
  const entries = new Map();
  const storage = () => ({
    getItem: key => entries.get(key),
    setItem: (key, value) => entries.set(key, value)
  });
  for (const mode of WATCH_THEME_MODES) {
    saveWatchTheme(storage, mode);
    equal(readWatchTheme(storage), mode);
  }
  entries.set(WATCH_THEME_KEY, "invalid");
  equal(readWatchTheme(storage), "dark");
});

test("Chế độ vẫn xác định được khi trình duyệt chặn lưu trữ", () => {
  const blocked = () => { throw new Error("Storage blocked"); };
  equal(readWatchTheme(blocked), "dark");
  equal(saveWatchTheme(blocked, "light"), undefined);
  const readOnly = () => ({
    getItem: () => "auto",
    setItem() { throw new Error("Storage quota exceeded"); }
  });
  equal(readWatchTheme(readOnly), "auto");
  equal(saveWatchTheme(readOnly, "dark"), undefined);
  equal(watchThemeAt("light", new Date()), "light");
});

const list = document.getElementById("results");
for (const result of results) {
  const item = document.createElement("li");
  item.textContent = (result.passed ? "Đạt — " : "Lỗi — ") + result.name + (result.detail ? " · " + result.detail : "");
  list.append(item);
}
const passed = results.filter(result => result.passed).length;
document.getElementById("summary").textContent = passed + "/" + results.length + " kiểm thử đạt.";
document.body.dataset.result = passed === results.length ? "passed" : "failed";
