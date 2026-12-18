"use strict";

const SCENARIOS = {
  left: {
    maneuver: "left",
    street: "Đường Nguyễn Huệ",
    totalMeters: 720,
    speedKmh: 24,
    turnAt: 0.65,
    route: [[34, 104], [73, 78], [116, 78], [151, 54], [151, 30], [225, 30], [250, 15]]
  },
  right: {
    maneuver: "right",
    street: "Đường Đồng Khởi",
    totalMeters: 950,
    speedKmh: 28,
    turnAt: 0.59,
    route: [[29, 97], [97, 97], [123, 71], [123, 45], [192, 45], [228, 23], [253, 23]]
  },
  straight: {
    maneuver: "straight",
    street: "Đường Nguyễn Thị Minh Khai – hướng Công viên Văn hóa Tao Đàn và Đại lộ Nguyễn Văn Linh",
    totalMeters: 1450,
    speedKmh: 32,
    turnAt: 0.78,
    route: [[23, 84], [83, 75], [131, 62], [184, 53], [251, 35]]
  },
  uturn: {
    maneuver: "uturn",
    street: "Đại lộ Võ Văn Kiệt",
    totalMeters: 1200,
    speedKmh: 22,
    turnAt: 0.46,
    route: [[28, 93], [213, 93], [235, 80], [232, 62], [212, 49], [107, 49], [72, 22]]
  },
  roundabout: {
    maneuver: "roundabout",
    street: "Vòng xoay Công trường Dân Chủ",
    totalMeters: 1100,
    speedKmh: 18,
    turnAt: 0.66,
    route: [[32, 93], [106, 93], [119, 72], [113, 54], [125, 32], [151, 26], [174, 38], [180, 58], [168, 71], [250, 71]]
  }
};

const ALTERNATE_ROUTE = {
  maneuver: "right",
  street: "Đường Lê Thánh Tôn",
  totalMeters: 1380,
  speedKmh: 25,
  turnAt: 0.52,
  route: [[25, 91], [83, 91], [107, 67], [144, 67], [165, 42], [224, 42], [254, 23]]
};

const MANEUVER_LABELS = {
  left: "Rẽ trái",
  right: "Rẽ phải",
  straight: "Đi thẳng",
  uturn: "Quay đầu",
  roundabout: "Vào vòng xuyến"
};
