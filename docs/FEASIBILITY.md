# F0 — Tính khả thi của firmware WristNav-OS

**V0.0.1 · 18/12/2026 · F0 hoàn tất về nghiên cứu tài liệu**

**GO** cho F1 nghiên cứu offline sau khi người dùng duyệt. **NO-GO** cho nạp firmware tùy chỉnh, thử khởi động custom image hoặc thử phục hồi trên Redmi Watch 5 Active M2351W1 chạy 2.2.111.

| Câu hỏi | Kết quả F0 | Mức bằng chứng |
|---|---|---|
| Có thể nạp custom firmware qua OTA? | ProbeWatch quan sát kênh cập nhật SPP trên 2.2.111 và báo cáo xác minh RSA-2048 trong phân tích firmware. Chưa có custom image được thiết bị chấp nhận và khởi động. | Phần cứng upstream cho kênh truyền, phân tích tĩnh upstream cho xác minh chữ ký. |
| WatchU OS đã chạy trên đồng hồ thật? | Chưa xác minh được trên cả 2.2.110 và 2.2.111. Mã ở commit đã kiểm tra tạo và gửi watchface dưới tên WatchU OS. Giao diện báo thành công mà chưa xác nhận OS boot. | Phân tích tĩnh của F0 trên mã upstream, đặc tả và metadata kho. |
| Có đường nạp qua phần cứng? | Byterialab báo cáo đọc chip nhớ trên Watch 5 Active. Chưa có bằng chứng ghi và boot custom image hoặc phục hồi stock firmware. | Thực nghiệm phần cứng upstream cho thao tác đọc. Firmware của mẫu chưa được xác định trong bài. |
| Có BSP cho đúng board? | SDK SiFli hỗ trợ họ SF32LB55 và có cấu hình kit 551-HDK. Chưa tìm thấy BSP công khai cho M2351W1 trong danh sách board upstream đã kiểm tra. | Tài liệu chính thức của SiFli. |
| Có thể phục hồi firmware gốc khi đồng hồ không boot? | Chưa tìm thấy quy trình hoặc kết quả end-to-end đúng model, revision và firmware/vùng. | FAQ Xiaomi mô tả cập nhật thông thường và đặt lại cài đặt. Byterialab báo cáo đọc dữ liệu. |

Chi tiết và phiên bản cố định nằm trong [danh mục bằng chứng](../research/EVIDENCE.md), [phân tích firmware](FIRMWARE_ANALYSIS.md) và [điều kiện phục hồi](RECOVERY_PLAN.md).

## Phạm vi và nghiệm thu

- Thiết bị chính là iPhone. Redmi Note 9 Pro chạy Android 12 là thiết bị dự phòng. Windows và VS Code là môi trường phát triển.
- Mục tiêu là hiển thị hướng rẽ, khoảng cách, tên đường, ETA và sơ đồ tuyến từ WristNav trên iPhone. Chức năng sức khỏe nằm ngoài yêu cầu. Dẫn đường trực tiếp từ iPhone tới firmware tùy chỉnh vẫn là giả thuyết thiết kế.
- Hồ sơ WristNav trước F0 ghi nhận nhận diện FDAB, khám phá 5 service và 13 characteristic cùng thông báo hoạt động. Đây là quan sát phần cứng được ghi lại từ trước, chưa được tái kiểm trong F0. Chưa xác minh kênh dữ liệu dẫn đường qua BLE hoặc SPP.
- Tiêu chí F0 đạt khi bốn upstream được đối chiếu, mỗi phát hiện có phạm vi và mức bằng chứng, các cổng nạp, boot, BSP và phục hồi có quyết định riêng. F0 chỉ đọc nguồn và kiểm tra tĩnh, không phát sinh kết quả trên đồng hồ. Chi phí phát sinh **0**.
- Đề xuất F1 lập hồ sơ nguồn cho đường nạp được hỗ trợ, BSP và phục hồi khi thiết bị không boot. Ghi từng bằng chứng còn thiếu theo [điều kiện phục hồi](RECOVERY_PLAN.md). Bắt đầu sau khi người dùng duyệt.
