# Lộ trình

| Phase | Đầu ra | Trạng thái |
|---|---|---|
| F0 | Hồ sơ tài liệu, ma trận bằng chứng, GO/NO-GO và chi phí | Hoàn tất ngày 18/12/2026. Commit F0 đã xác minh trên `main` của kho Private. Chi phí 0 đồng. |
| F1 | Hồ sơ SiFli/BSP, đường triển khai được hỗ trợ và cổng phục hồi stock | Hoàn tất nghiên cứu ngày 18/12/2026. NO-GO cho thiết bị thật. Chi phí 0 đồng. |
| F2 | Mô hình dẫn đường offline chạy trên Windows với công cụ sẵn có. Ghi rõ điều kiện để dùng SDK trên một mục tiêu tham chiếu ở bước sau. | Đề xuất GO, 0 đồng. Chờ người dùng duyệt. |
| F3 | Mở rộng mô phỏng, kiểm thử hiển thị và trạng thái mất dữ liệu. Có thể đánh giá build SDK/LVGL cho mục tiêu tham chiếu khi được duyệt riêng. | Chưa bắt đầu. |
| F4 | Khởi động tối giản và kiểm tra phục hồi trên thiết bị đích | NO-GO. Cần bằng chứng đúng phần cứng, đánh giá chi phí và duyệt riêng. |
| F5 | Giao diện, rung, cảm ứng, quản lý nguồn | Phụ thuộc F4. |
| F6 | Protocol dẫn đường với iPhone, xử lý dữ liệu cũ và mất kết nối | Phụ thuộc F4. |
| F7 | Kiểm thử thực tế, ổn định, nghiệm thu | Chưa bắt đầu. |

## Đề xuất F2 — mô hình dẫn đường offline

- Dùng Windows, VS Code và trình duyệt sẵn có. Chạy mô hình cục bộ với khung 320 × 385 và dữ liệu tuyến tổng hợp. Tách logic dẫn đường khỏi phần hiển thị để có thể đánh giá lại khi có nền tảng firmware phù hợp.
- Nghiệm thu bằng đầu vào lặp lại được cho rẽ trái/phải, tiếp tục thẳng, đến nơi và hết dữ liệu. Đầu ra hiển thị hướng, khoảng cách, tên đường, ETA và sơ đồ tuyến. Khi dữ liệu hết hạn hoặc mất kết nối giả lập, mô hình báo trạng thái và ngừng dùng chỉ dẫn cũ.
- SiFli SDK có ví dụ LVGL chạy trên PC. Tài liệu kiểm thử hiện hành mô tả mục tiêu `qemu_sf32lb55x` cho kiểm thử với HAL mock. Các lựa chọn này chỉ được dùng ở bước sau khi đã xác nhận tag và phụ thuộc, rồi được duyệt cài đặt riêng. F2 dùng nhãn **mô phỏng** và ghi rõ giới hạn đối với ngoại vi, Bluetooth, boot, tiêu thụ pin và sạc. [Ví dụ PC/LVGL](https://docs.sifli.com/projects/sdk/latest/en/sf32lb52x/example/multimedia/lvgl/lvgl_v9_examples/README.html) · [Hướng dẫn HAL mock/QEMU](https://docs.sifli.com/projects/sdk/latest/en/sf32lb52x/app_note/autotest_guide.html).

| Khoản F2 dự kiến | Chi phí tiền mặt |
|---|---:|
| Windows, VS Code và trình duyệt đã có | 0 đồng |
| Dữ liệu tổng hợp và chạy/kiểm thử cục bộ | 0 đồng |
| Phần cứng, SDK bổ sung, giấy phép và dịch vụ đám mây | 0 đồng trong phạm vi đề xuất |
| **Tổng đề xuất** | **0 đồng** |

Ước tính công sức cho mẫu đầu và kiểm tra nghiệm thu là **1–2 ngày làm việc**, với giả định công cụ sẵn có đủ để chạy cục bộ. Chi phí kit, đầu dò, đồng hồ dự phòng hoặc dịch vụ sửa chữa thuộc quyết định riêng nếu sau này đủ điều kiện xem xét phần cứng.

[Quyết định F1](FEASIBILITY.md#f1--quyết-định-deployment-và-recovery) · [Cổng phục hồi](RECOVERY_PLAN.md).
