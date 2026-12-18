# WristNav OS

**V0.0.2.1 · Phase F2.1 · Offline Simulator**

Dự án nghiên cứu độc lập với mục tiêu hiển thị chỉ dẫn từ WristNav trên iPhone lên Redmi Watch 5 Active. Bản V0.0.2.1 mô phỏng màn hình 320 × 385 pixel bằng tuyến, tín hiệu và thao tác thiết bị giả lập.

## Mở simulator trên Windows

1. Mở thư mục `simulator` trong File Explorer rồi nhấp đúp [index.html](simulator/index.html). Dùng Edge, Chrome hoặc trình duyệt hiện đại khác. Trang chạy trực tiếp từ tệp cục bộ.
2. Chọn một trong năm chỉ dẫn. Kéo **Tiến độ tuyến**, bấm **Tiến +5%** hoặc **Chạy tuyến** để xem khoảng cách, ETA và sơ đồ thay đổi. Đoạn đã đi màu xám. Đoạn còn lại dùng xanh mint ở chế độ Tối và xanh đậm ở chế độ Sáng.
3. Chọn **Tính lại tuyến**, **Mất GPS**, **Mất kết nối**, **Đến nơi** hoặc **Chỉ dẫn hết hạn**. **Gửi ngay** cập nhật dữ liệu mô phỏng. **Gửi trễ 16 giây** thử một gói đến sau thời hạn 15 giây.
4. Chạm mặt kính hoặc bấm nút bên hông để chuyển giữa màn hình đồng hồ và dẫn đường. Các nút bên dưới đồng hồ mô phỏng cùng thao tác và có **Thử rung** để kiểm tra phản hồi trực quan.

## Chế độ Sáng, Tối và Tự động

Trong **Điều khiển mô phỏng → Giao diện đồng hồ**, chọn **Sáng** để dùng nền trắng, chữ đậm và chỉ dẫn xanh đậm, hoặc **Tối** để dùng nền tối và chỉ dẫn xanh mint. Bảng điều khiển giữ giao diện tối.

**Tự động** dùng **Giờ mô phỏng**. Chế độ Sáng có hiệu lực từ 06:00 đến trước 18:00. Nhập 12:00 hoặc 22:00 để thử nhanh ngày hoặc đêm. Giờ nhập cũng cập nhật mặt đồng hồ và ETA đang hiển thị. Đồng hồ bắt đầu từ giờ Windows mỗi lần mở trang, rồi tiếp tục chạy từ giờ đã nhập. Cơ chế tự động dùng mốc giờ, không cần cảm biến ánh sáng.

Tùy chọn Sáng, Tối hoặc Tự động được lưu bằng localStorage khi trình duyệt cho phép. Nếu bị chặn, lựa chọn có hiệu lực trong phiên hiện tại. Lần mở mới mặc định dùng Tối khi không có tùy chọn đã lưu. Việc đổi chế độ chỉ cập nhật mặt đồng hồ và canvas, giữ nguyên tiến độ, timer dẫn đường, kết nối và gói đang chờ.

Mở [trang kiểm thử HTML](tests/simulator.html) theo cách tương tự để chạy các bài kiểm thử logic ngay trong trình duyệt. Cả hai trang dùng HTML, CSS và JavaScript thuần, chạy offline và chỉ cần trình duyệt.

F2.1 đạt 14/14 bài kiểm thử logic. Trên Edge với mạng tắt, hai chế độ đều giữ khung 320 × 385, hiển thị tên đường dài trong hai dòng và giữ trạng thái khi đổi giao diện giữa lúc chạy tuyến, tính lại tuyến, mất kết nối, mất GPS hoặc hết hạn chỉ dẫn. Mức tương phản thấp nhất đo được cho chữ trên màn hình dẫn đường là khoảng 8,84:1 ở chế độ Sáng và 7,25:1 ở chế độ Tối. Kết quả đo áp dụng cho CSS trong trình duyệt. Độ đọc ngoài trời trên đồng hồ thật chưa được kiểm chứng.

## Kiến trúc simulator

| Tệp | Vai trò |
|---|---|
| [scenarios.js](simulator/scenarios.js) | Tuyến và dữ liệu chỉ dẫn tổng hợp. |
| [navigation-state.js](simulator/navigation-state.js) | Trạng thái cập nhật, thứ tự gói, hết hạn, tiến độ, khoảng cách và ETA. Logic nhận thời gian đơn điệu và dùng mét, giây, km/h để có thể chuyển sang C/C++ sau này. |
| [mock-transport.js](simulator/mock-transport.js) | Sinh số thứ tự, đóng dấu thời điểm gửi và lập lịch chuyển gói mô phỏng. |
| [watch-theme.js](simulator/watch-theme.js) | Tùy chọn giao diện và đồng hồ mô phỏng dùng cho chế độ Tự động. |
| [renderer.js](simulator/renderer.js) | Hiển thị đồng hồ, chỉ dẫn, tuyến và cảnh báo. |
| [app.js](simulator/app.js) | Điều khiển UI, phát tuyến, tính lại tuyến và phản hồi thao tác mô phỏng. |

## Thiết bị đích và quyết định hiện tại

- Redmi Watch 5 Active M2351W1, firmware 2.2.111. Vùng n65agl Global dự kiến, chưa xác minh trên máy người dùng.
- Windows và VS Code là môi trường phát triển. iPhone là thiết bị sử dụng chính. Chức năng sức khỏe nằm ngoài yêu cầu.
- F2.1 **GO kiểm thử giao diện offline**, chi phí **0 đồng**. Nạp firmware, thử khởi động và phục hồi trên đồng hồ thật vẫn **NO-GO** theo cổng F1. Kết quả simulator có giá trị ở mức mô phỏng. Bluetooth và khả năng chạy firmware trên thiết bị thật cần bằng chứng riêng. [Cổng F1](docs/FEASIBILITY.md) · [Kế hoạch phục hồi](docs/RECOVERY_PLAN.md).

## Tài liệu

- [Lộ trình và nghiệm thu](docs/ROADMAP.md)
- [Phần cứng](docs/HARDWARE.md)
- [Phân tích firmware](docs/FIRMWARE_ANALYSIS.md)
- [Bằng chứng và nguồn](research/EVIDENCE.md)
- [WristNav iOS](https://github.com/hoangpixel/WristNav)
