# WristNav OS

**V0.0.2 · Phase F2 · Offline Simulator**

Dự án nghiên cứu độc lập với mục tiêu hiển thị chỉ dẫn từ WristNav trên iPhone lên Redmi Watch 5 Active. Bản V0.0.2 mô phỏng màn hình 320 × 385 pixel bằng tuyến, tín hiệu và thao tác thiết bị giả lập.

## Mở simulator trên Windows

1. Mở thư mục `simulator` trong File Explorer rồi nhấp đúp [index.html](simulator/index.html). Dùng Edge, Chrome hoặc trình duyệt hiện đại khác. Trang chạy trực tiếp từ tệp cục bộ.
2. Chọn một trong năm chỉ dẫn. Kéo **Tiến độ tuyến**, bấm **Tiến +5%** hoặc **Chạy tuyến** để xem khoảng cách, ETA và sơ đồ thay đổi. Đoạn đã đi màu xám, đoạn còn lại màu xanh mint.
3. Chọn **Tính lại tuyến**, **Mất GPS**, **Mất kết nối**, **Đến nơi** hoặc **Chỉ dẫn hết hạn**. **Gửi ngay** cập nhật dữ liệu mô phỏng. **Gửi trễ 16 giây** thử một gói đến sau thời hạn 15 giây.
4. Chạm mặt kính hoặc bấm nút bên hông để chuyển giữa màn hình đồng hồ và dẫn đường. Các nút bên dưới đồng hồ mô phỏng cùng thao tác và có **Thử rung** để kiểm tra phản hồi trực quan.

Mở [trang kiểm thử HTML](tests/simulator.html) theo cách tương tự để chạy các bài kiểm thử logic ngay trong trình duyệt. Cả hai trang dùng HTML, CSS và JavaScript thuần, chạy offline và chỉ cần trình duyệt.

## Kiến trúc simulator

| Tệp | Vai trò |
|---|---|
| [scenarios.js](simulator/scenarios.js) | Tuyến và dữ liệu chỉ dẫn tổng hợp. |
| [navigation-state.js](simulator/navigation-state.js) | Trạng thái cập nhật, thứ tự gói, hết hạn, tiến độ, khoảng cách và ETA. Logic nhận thời gian đơn điệu và dùng mét, giây, km/h để có thể chuyển sang C/C++ sau này. |
| [mock-transport.js](simulator/mock-transport.js) | Sinh số thứ tự, đóng dấu thời điểm gửi và lập lịch chuyển gói mô phỏng. |
| [renderer.js](simulator/renderer.js) | Hiển thị đồng hồ, chỉ dẫn, tuyến và cảnh báo. |
| [app.js](simulator/app.js) | Điều khiển UI, phát tuyến, tính lại tuyến và phản hồi thao tác mô phỏng. |

## Thiết bị đích và quyết định hiện tại

- Redmi Watch 5 Active M2351W1, firmware 2.2.111. Vùng n65agl Global dự kiến, chưa xác minh trên máy người dùng.
- Windows và VS Code là môi trường phát triển. iPhone là thiết bị sử dụng chính. Chức năng sức khỏe nằm ngoài yêu cầu.
- F2 **GO kiểm thử giao diện offline**. Nạp firmware, thử khởi động và phục hồi trên đồng hồ thật vẫn **NO-GO** theo cổng F1. Kết quả simulator có giá trị ở mức mô phỏng. Bluetooth và khả năng chạy firmware trên thiết bị thật cần bằng chứng riêng. [Cổng F1](docs/FEASIBILITY.md) · [Kế hoạch phục hồi](docs/RECOVERY_PLAN.md).

## Tài liệu

- [Lộ trình và nghiệm thu](docs/ROADMAP.md)
- [Phần cứng](docs/HARDWARE.md)
- [Phân tích firmware](docs/FIRMWARE_ANALYSIS.md)
- [Bằng chứng và nguồn](research/EVIDENCE.md)
- [WristNav iOS](https://github.com/hoangpixel/WristNav)
