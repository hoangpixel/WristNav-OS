# Quy tắc làm việc

- Chỉ làm trong repo WristNav-OS. Không sửa repo WristNav iOS, PR #7 hoặc pipeline IPA.
- Bắt đầu ở F0. Đọc README và toàn bộ tài liệu trong docs và research trước khi làm.
- Phân biệt kết quả trên phần cứng, phân tích tĩnh, thông tin upstream, giả thuyết và mock. Không nâng mức bằng chứng nếu chưa có kết quả mới.
- Ưu tiên nguồn gốc chính thức, ghi URL, model/firmware, ngày và giới hạn. Không sao chép firmware, mã bên thứ ba, khóa, token, serial, MAC đầy đủ hoặc packet capture.
- Chỉ đọc tài liệu và thực hiện kiểm tra offline trong F0/F1. Không gửi lệnh Bluetooth, OTA, flash/erase, mở thiết bị, thay đổi bootloader, hạ phiên bản hay dùng firmware khác model.
- Không kích hoạt GitHub Actions, build cloud, mua phần cứng hoặc cài toolchain khi chưa được duyệt.
- Repo mới phải Private; không đổi quyền repo cũ. Push chỉ sau khi xác nhận đúng origin và quyền riêng tư.
- Mỗi phase có báo cáo bằng chứng, hạn chế, chi phí, trạng thái GO/NO-GO và điều kiện nghiệm thu. Dừng để người dùng duyệt trước phase kế tiếp có thay đổi thiết bị hoặc chi phí.
