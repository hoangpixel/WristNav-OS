"use strict";

const WATCH_MESSAGES = {
  waiting: ["…", "Đang chờ chỉ dẫn", "Gửi một gói mô phỏng để tiếp tục."],
  rerouting: ["↻", "Đang tính lại tuyến", "Đang chờ chỉ dẫn trên tuyến mới."],
  gps: ["⌖", "Mất tín hiệu GPS", "Chỉ dẫn tạm dừng cho tới khi có vị trí."],
  offline: ["×", "Mất kết nối", "Chỉ dẫn sẽ hiện lại khi nhận được dữ liệu mới."],
  expired: ["!", "Chỉ dẫn hết hạn", "Gửi dữ liệu mới để tiếp tục dẫn đường."],
  arrived: ["✓", "Đã đến nơi", "Hành trình mô phỏng đã hoàn tất."]
};

const ARROW_PATHS = {
  left: [[[53, 70], [53, 39], [43, 28], [19, 28]], [[33, 14], [19, 28], [33, 42]]],
  right: [[[35, 70], [35, 39], [45, 28], [69, 28]], [[55, 14], [69, 28], [55, 42]]],
  straight: [[[44, 71], [44, 19]], [[28, 35], [44, 19], [60, 35]]],
  uturn: [[[64, 67], [64, 41], [58, 27], [44, 22], [31, 28], [26, 40], [26, 61]], [[14, 50], [26, 62], [38, 50]]],
  roundabout: [[[43, 75], [43, 63], [29, 55], [24, 43], [29, 29], [42, 23], [56, 28], [63, 39], [57, 53], [73, 53]], [[63, 43], [73, 53], [63, 63]]]
};

function strokePolyline(context, points, color, width) {
  if (points.length < 2) return;
  context.beginPath();
  points.forEach(([x, y], index) => {
    if (index === 0) context.moveTo(x, y);
    else context.lineTo(x, y);
  });
  context.lineCap = "round";
  context.lineJoin = "round";
  context.strokeStyle = color;
  context.lineWidth = width;
  context.stroke();
}

function drawManeuver(canvas, maneuver, color) {
  const context = canvas.getContext("2d");
  context.clearRect(0, 0, canvas.width, canvas.height);
  for (const path of ARROW_PATHS[maneuver]) strokePolyline(context, path, color, 8);
}

function drawRoute(canvas, view, colors) {
  const context = canvas.getContext("2d");
  context.clearRect(0, 0, canvas.width, canvas.height);

  const streets = [
    [[0, 18], [74, 17], [123, 47], [210, 61], [284, 62]],
    [[0, 63], [63, 54], [99, 27], [139, 0]],
    [[8, 115], [64, 97], [95, 62], [157, 68], [210, 111]],
    [[91, 115], [134, 92], [182, 86], [226, 84], [284, 105]],
    [[193, 0], [179, 28], [212, 61], [258, 83], [284, 79]],
    [[267, 0], [244, 36], [251, 65], [284, 92]]
  ];
  for (const street of streets) strokePolyline(context, street, colors.streets, 3);

  const { travelled, upcoming, point } = splitRoute(view.route, view.progress);
  strokePolyline(context, travelled, colors.travelled, 4);
  strokePolyline(context, upcoming, colors.accent, 4);

  const [endX, endY] = view.route[view.route.length - 1];
  context.beginPath();
  context.arc(endX, endY, 3, 0, Math.PI * 2);
  context.fillStyle = colors.dot;
  context.fill();

  context.beginPath();
  context.arc(point[0], point[1], 6, 0, Math.PI * 2);
  context.fillStyle = colors.marker;
  context.fill();
  context.lineWidth = 2;
  context.strokeStyle = colors.dot;
  context.stroke();
  context.beginPath();
  context.arc(point[0], point[1], 2, 0, Math.PI * 2);
  context.fillStyle = colors.dot;
  context.fill();
}

function createWatchRenderer(element) {
  const timeFormat = new Intl.DateTimeFormat("vi-VN", { hour: "2-digit", minute: "2-digit", hourCycle: "h23" });
  const dateFormat = new Intl.DateTimeFormat("vi-VN", { weekday: "long", day: "numeric", month: "long" });
  const kilometerFormat = new Intl.NumberFormat("vi-VN", { maximumFractionDigits: 1 });

  let canvasColors;

  function setTheme(theme) {
    element.watchScreen.dataset.theme = theme;
    const palette = getComputedStyle(element.watchScreen);
    canvasColors = {
      streets: palette.getPropertyValue("--watch-map-streets").trim(),
      travelled: palette.getPropertyValue("--watch-route-travelled").trim(),
      accent: palette.getPropertyValue("--watch-accent").trim(),
      dot: palette.getPropertyValue("--watch-route-dot").trim(),
      marker: palette.getPropertyValue("--watch-route-marker").trim()
    };
  }

  function distanceParts(meters) {
    return meters >= 1000
      ? [kilometerFormat.format(meters / 1000), "km"]
      : [String(Math.max(1, Math.round(meters))), "m"];
  }

  function renderClock(date) {
    const time = timeFormat.format(date);
    if (element.statusTime.textContent !== time) {
      element.statusTime.textContent = time;
      element.clockTime.textContent = time;
    }
    const day = dateFormat.format(date);
    if (element.clockDate.textContent !== day) element.clockDate.textContent = day;
  }

  function render(view, face, date) {
    renderClock(date);
    element.clockFace.hidden = face !== "clock";
    element.navFace.hidden = face !== "navigation";
    const hasGuidance = view.status === "navigation";
    element.guidance.hidden = !hasGuidance;
    element.watchMessage.hidden = hasGuidance;

    if (!hasGuidance) {
      if (element.street.textContent) {
        for (const field of ["maneuverLabel", "distance", "street", "speed", "remaining", "eta"]) {
          element[field].textContent = "";
        }
        element.street.removeAttribute("title");
        for (const canvas of [element.arrow, element.route]) {
          canvas.getContext("2d").clearRect(0, 0, canvas.width, canvas.height);
        }
      }
      const [mark, title, detail] = WATCH_MESSAGES[view.status];
      if (element.messageTitle.textContent !== title) {
        element.messageMark.textContent = mark;
        element.messageTitle.textContent = title;
        element.messageDetail.textContent = detail;
      }
      element.watchMessage.dataset.tone = ["gps", "offline", "expired"].includes(view.status) ? "warning" : "normal";
      return;
    }

    const [distance, unit] = distanceParts(view.turnDistance);
    const distanceUnit = document.createElement("small");
    distanceUnit.textContent = unit;
    element.distance.replaceChildren(distance, distanceUnit);
    element.maneuverLabel.textContent = MANEUVER_LABELS[view.maneuver];
    element.street.textContent = view.street;
    element.street.title = view.street;
    element.speed.textContent = view.speedKmh + " km/h";
    element.remaining.textContent = distanceParts(view.remaining).join(" ");
    element.eta.textContent = timeFormat.format(new Date(date.getTime() + view.etaSeconds * 1000));
    drawManeuver(element.arrow, view.maneuver, canvasColors.accent);
    drawRoute(element.route, view, canvasColors);
  }

  return { render, renderClock, setTheme };
}
