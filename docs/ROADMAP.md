# Lộ trình

| Phase | Đầu ra | Trạng thái |
|---|---|---|
| F0 | Hồ sơ tài liệu, ma trận bằng chứng, GO/NO-GO và chi phí | Hoàn tất ngày 18/12/2026. Commit F0 trên `main` của kho Private. Chi phí 0 đồng. |
| F1 | Hồ sơ SiFli/BSP, đường triển khai được hỗ trợ và cổng phục hồi stock | Hoàn tất nghiên cứu. Commit F1 trên `main`. NO-GO cho thiết bị thật. Chi phí 0 đồng. |
| F2 | Simulator offline V0.0.2 cho màn hình 320 × 385 với dữ liệu và thao tác giả lập | GO cho người dùng kiểm thử giao diện. Chi phí 0 đồng. |
| F3 | Mở rộng mô phỏng và có thể đánh giá build SDK/LVGL cho mục tiêu tham chiếu khi được duyệt riêng | Chờ người dùng kiểm thử F2 và duyệt bước tiếp theo. |
| F4 | Khởi động tối giản và kiểm tra phục hồi trên thiết bị đích | NO-GO. Cần bằng chứng đúng phần cứng, đánh giá chi phí và duyệt riêng. |
| F5 | Giao diện, rung, cảm ứng, quản lý nguồn | Phụ thuộc F4. |
| F6 | Protocol dẫn đường với iPhone, xử lý dữ liệu cũ và mất kết nối | Phụ thuộc F4. |
| F7 | Kiểm thử thực tế, ổn định, nghiệm thu | Chưa bắt đầu. |

## Đề xuất F2 — mô hình dẫn đường offline

Phạm vi đã duyệt được triển khai trong [simulator/index.html](../simulator/index.html). Simulator chạy trực tiếp từ tệp cục bộ trên Windows và có bộ điều khiển bên ngoài mặt đồng hồ. Hướng dẫn mở và dùng nằm trong [README](../README.md).

| Nghiệm thu F2 | Bằng chứng kiểm thử |
|---|---|
| Mặt đồng hồ và dẫn đường có khung 320 × 385 | Đo kích thước khung ở tỷ lệ desktop trong Edge. Ở cửa sổ hẹp, khung thu nhỏ theo tỷ lệ để vừa trang. |
| Năm kiểu chỉ dẫn, khoảng cách, ETA và tiến độ | Kiểm thử logic và thao tác trong Edge. Sơ đồ tuyến chia theo độ dài đường đi và di chuyển điểm hiện tại. |
| Tính lại tuyến, mất GPS, mất kết nối, đến nơi, chỉ dẫn hết hạn | Kiểm thử màn hình trạng thái và tuyến thay thế. Các trường chỉ dẫn được ẩn và xóa trong trạng thái tạm dừng hoặc hết hạn. |
| Gói đến trễ hoặc sai thứ tự | Kiểm thử gói trễ 16 giây và hết hạn từ 15 giây trong Edge. [Bộ kiểm thử trình duyệt](../tests/simulator.html) cũng kiểm tra thứ tự gói. |
| Tên đường tiếng Việt dài | Kiểm tra trong Edge với kịch bản **Đi thẳng**. Tên đường giới hạn hai dòng và các trường bên dưới vẫn nằm trong khung. |
| Chạm, nút vật lý và rung | Kiểm thử thao tác chuyển mặt đồng hồ và phản hồi rung trực quan. |

Ngân sách F2 thực tế **0 đồng**. Các phép thử xác nhận hành vi mô phỏng. Hỗ trợ BSP, Bluetooth, boot, ngoại vi, pin và sạc của M2351W1 vẫn phụ thuộc kết quả kiểm chứng trên phần cứng. [Quyết định F1](FEASIBILITY.md#f1--quyết-định-deployment-và-recovery) · [Cổng phục hồi](RECOVERY_PLAN.md).
