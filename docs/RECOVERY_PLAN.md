# Phục hồi firmware gốc — kết quả F1

**NO-GO cho sao lưu thử nghiệm, nạp custom image và phục hồi trên đồng hồ thật.** Đối chiếu 18/12/2026 cho Redmi Watch 5 Active M2351W1 / 2.2.111. Vùng và revision máy người dùng chưa được xác minh trực tiếp.

| Nguồn và phạm vi | Mức bằng chứng | Kết quả F1 |
|---|---|---|
| Xiaomi, hướng dẫn nâng cấp Mi Fitness và FAQ riêng cho Watch 5 Active không lên nguồn | Hỗ trợ chính thức | Mi Fitness có luồng cập nhật stock khi thiết bị hoạt động. FAQ lỗi nguồn mô tả chẩn đoán và chuyển trung tâm hậu mãi nếu đồng hồ vẫn không lên. Chưa thấy Xiaomi công bố quy trình phục hồi firmware stock cho người dùng khi đồng hồ không boot. [Cập nhật firmware](https://www.mi.com/global/support/faq/details/KA-484667/) · [FAQ không lên nguồn](https://www.mi.com/global/support/faq/details/KA-484834/). |
| XM Firmware Updater và ProbeWatch, `n65agl` / 2.2.111 | Metadata danh mục và phân tích tĩnh upstream | Có gói cập nhật Global và phân tích cơ chế kiểm tra chữ ký. Chưa xác định một bộ bản sao đủ để phục hồi cả thiết bị. [Danh mục 2.2.111](https://xmfirmwareupdater.com/wearables/redmi-watch-5-active/n65agl/2.2.111/) · [Phân tích gói](https://cperales.github.io/probewatch/firmware/). |
| Byterialab, Watch 5 Active / firmware và revision chưa nêu | Phần cứng upstream | Tác giả báo cáo đọc trọn hai chip flash ngoài 16 MiB và 8 MiB, rồi thấy đồng hồ lên nguồn sau khi lắp lại chip gốc. Báo cáo cũng ghi nhận lỗi màn hình sau nghiên cứu. Chưa có xác nhận độ bao phủ toàn bộ bộ nhớ, boot custom image, hoặc ghi và phục hồi stock từ trạng thái không boot. [Báo cáo gốc](https://blog.byterialab.com/reversing-the-xiaomi-redmi-watch-through-crafted-watchfaces/). |
| ProbeWatch và WatchU OS, M2351W1 / 2.2.111 và nền 2.2.110 | Phần cứng upstream cho kênh truyền và phân tích tĩnh | ProbeWatch quan sát OTA qua SPP. Mã WatchU OS đã rà soát gửi watchface. Chưa có báo cáo công khai đã xác minh về custom boot hoặc phục hồi stock đúng cấu hình đích. [Các đường nạp](https://cperales.github.io/probewatch/firmware-flashing/) · [Phân tích WatchU OS tại F0](FIRMWARE_ANALYSIS.md#watchu-os-của-tri-wahyu). |

Kết luận dựa trên FAQ và hồ sơ Xiaomi, tài liệu SiFli, các báo cáo upstream và tìm kiếm công khai theo M2351W1, `n65agl`, 2.2.111, WatchU OS và các cụm từ chỉ sao lưu, boot và phục hồi. Phạm vi tìm kiếm và phiên bản nguồn được lưu trong [danh mục bằng chứng](../research/EVIDENCE.md).

## Điều kiện trước khi trình duyệt thử nghiệm phần cứng

1. Nguồn xác định model, revision, vùng, biến thể SoC và firmware đích. Tài liệu phải chỉ ra đường triển khai được hỗ trợ và điều kiện xác thực của image.
2. Bản sao phục hồi phải có danh mục vùng đã bao phủ, nguồn gốc, kích thước, kiểm tra toàn vẹn và giới hạn. Danh mục cần xét firmware các lõi, tài nguyên, cấu hình boot, dữ liệu hiệu chuẩn và các vùng chứa cấu hình riêng của thiết bị. Hồ sơ dự án chỉ ghi loại dữ liệu và bằng chứng về phạm vi.
3. Bằng chứng custom boot phải liên kết model/revision/firmware nền với định danh image đã chạy, có log hoặc demo khởi động lại đủ để kiểm chứng.
4. Bằng chứng phục hồi phải bắt đầu từ một trường hợp không boot bình thường và xác nhận firmware stock đã chạy trở lại. Tiêu chí xác nhận gồm phiên bản gốc đúng vùng, khởi động lại ổn định, màn hình, cảm ứng, Bluetooth và pin/sạc hoạt động.
5. Có đánh giá bảo toàn dữ liệu, rủi ro nguồn/sạc và chi phí. Mọi thử nghiệm ghi hoặc làm thay đổi tình trạng thiết bị cần phê duyệt riêng.

Ở cuối F1, chưa đủ bằng chứng để đạt các điều kiện trên. Giai đoạn tiếp theo đề xuất dùng mô phỏng và dữ liệu tổng hợp.
