# Phục hồi firmware gốc — cổng F1

**NO-GO cho thử phục hồi trên thiết bị thật.** Tại cuối F0, chưa có bằng chứng công khai được xác minh về việc đưa M2351W1 không boot bình thường trở lại firmware gốc đúng revision và vùng.

| Bằng chứng F0 | Phạm vi xác nhận |
|---|---|
| Xiaomi mô tả nâng cấp firmware qua Mi Fitness và đặt lại cài đặt từ hệ thống. | Luồng sử dụng thông thường khi đồng hồ còn hoạt động. FAQ không mô tả một quy trình phục hồi firmware cho thiết bị không khởi động. |
| Danh mục bên thứ ba ghi gói cập nhật Global `n65agl` 2.2.111. | Nguồn đối chiếu phiên bản và vùng. Chưa xác minh bản sao đầy đủ, phân vùng cần giữ hoặc bản khôi phục phù hợp cho máy người dùng. |
| Byterialab báo cáo đọc flash và giải nén bản sao ứng dụng. | Bằng chứng đọc trên mẫu upstream. Chưa thấy kết quả ghi lại các phân vùng và xác minh hoạt động đầy đủ sau phục hồi. |

[Dữ liệu nguồn](../research/EVIDENCE.md).

## Đầu ra đề xuất cho F1

1. Lập bảng theo model, firmware, vùng và revision. Với mỗi nguồn ghi ngày, phiên bản, phạm vi bản sao, trạng thái xác thực và bằng chứng còn thiếu.
2. Tìm tài liệu từ Xiaomi hoặc báo cáo thực nghiệm công khai mô tả tình huống không boot, cách phục hồi được hỗ trợ và lần phục hồi thành công trên đúng model/revision. Ghi rõ dữ liệu cấu hình, hiệu chuẩn, ghép nối và bí mật thiết bị cần bảo toàn ở mức danh mục.
3. Ghi tiêu chí để xem xét một lần thử sau này gồm đường nạp phù hợp, boot custom image định danh được, phục hồi stock đã có bằng chứng, màn hình, Bluetooth, nguồn và sạc hoạt động sau phục hồi. Đánh giá riêng rủi ro hỏng thiết bị và chi phí trước khi xem xét cấp phép phần cứng.

F1 đạt nghiệm thu nghiên cứu khi từng mục có nguồn đạt yêu cầu hoặc được ghi rõ là thiếu kèm quyết định. Ngân sách đề xuất **0**. Chỉ đọc tài liệu và đối chiếu metadata offline sau khi người dùng duyệt F1.
