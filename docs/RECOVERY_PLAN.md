# Phục hồi firmware gốc

**Quyết định hiện hành ở [F4.2](DEPLOYMENT_INVESTIGATION.md#phép-kiểm-tra-tiếp-theo).** Các điều kiện kỹ thuật F4.0 tiếp tục áp dụng.

## Kết quả F1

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

## F4.0 — Điều kiện xác thực, sao lưu và phục hồi

Xiaomi tài liệu hóa Mi Fitness cho **cập nhật stock khi đồng hồ đang hoạt động**. ProbeWatch báo cáo OTA qua Bluetooth Classic SPP trên **M2351W1 / 2.2.111** và nhận diện RSA-2048 cùng chuỗi chứng thư trong phân tích tĩnh của gói và mã DFU. Điều kiện để dùng kênh này là image được cơ chế xác thực của thiết bị chấp nhận theo luồng được nhà sản xuất hỗ trợ. Định dạng container, checksum, phản hồi nhận gói hoặc thành công của luồng watchface chưa xác nhận quyền cài firmware. Chưa kiểm chứng đầy đủ chống rollback, xác thực mỗi lần boot và hành vi khi mất điện trên đúng revision. [Xiaomi Mi Fitness OTA](https://www.mi.com/global/support/faq/details/KA-484667/) · [ProbeWatch phân tích 2.2.111](https://cperales.github.io/probewatch/firmware/) · [Tổng hợp các đường triển khai](https://cperales.github.io/probewatch/firmware-flashing/).

| Mức bằng chứng | Kết quả đối chiếu F4.0 |
|---|---|
| Gói cập nhật | Gói Global `n65agl` 2.2.111 có metadata và cấu trúc được phân tích. Phạm vi bao phủ vùng boot, hiệu chuẩn và trạng thái riêng của chiếc đồng hồ chưa đủ để coi là bản sao phục hồi toàn thiết bị. |
| Bản đọc hai chip NOR | Byterialab báo cáo **16.777.216 B + 8.388.608 B** và so khớp phần ứng dụng từ bản backup nén ở chip dữ liệu với ứng dụng trên chip chính. Hồ sơ này chứng minh phạm vi hai chip trên mẫu của họ. Chưa có danh mục đầy đủ vùng cấu hình và bảo vệ của SoC, nguồn gốc gắn firmware 2.2.111/revision, hoặc xác minh chỉ báo toàn vẹn độc lập. |
| Khởi động với chip gốc | Bài Byterialab ghi máy lên nguồn sau khi lắp lại hai chip gốc. Việc khởi động với nội dung nguyên gốc không kiểm định kết quả với nội dung đã sửa hoặc phục hồi từ bản sao. Chưa tìm thấy thử nghiệm công khai từ trạng thái không boot trở lại stock đúng model, revision, vùng và phiên bản này. |
| Khả năng phục hồi không boot | Xiaomi chỉ dẫn chuyển hậu mãi nếu thiết bị vẫn không lên. Chưa có đường nạp lại dành cho người dùng được Xiaomi công bố cho tình huống này. Hỏi hậu mãi về phạm vi phục hồi, khả năng giữ dữ liệu và phiên bản trả về trước khi lập kế hoạch. |

Nguồn đối chiếu. [Danh mục OTA 2.2.111](https://xmfirmwareupdater.com/wearables/redmi-watch-5-active/n65agl/2.2.111/) · [Byterialab, đọc hai NOR và backup nén](https://blog.byterialab.com/reversing-the-xiaomi-redmi-watch-through-crafted-watchfaces/#0x02-hardware) · [FAQ không lên nguồn](https://www.mi.com/global/support/faq/details/KA-484834/) · [Hậu mãi Xiaomi Việt Nam](https://www.mi.com/vn/support/warranty/).

Cổng trước khi thử ghi vẫn là **NO-GO**. Cần hồ sơ đúng board và vùng, đường cứu hộ còn hoạt động khi ứng dụng không boot, image stock được hỗ trợ, danh mục các miền cần giữ cùng bằng chứng độ bao phủ/toàn vẹn, và một lần tái lập phục hồi đã được xác nhận trên cấu hình tương ứng. Phép thử phục hồi sau này cần xác nhận boot lại được và kiểm tra LCD, cảm ứng, nút, rung, Bluetooth, pin và sạc. Ghi metadata và kết quả kiểm chứng trong repo. Bản sao có thể chứa dữ liệu riêng, hiệu chuẩn và thông tin ghép nối, nên cần phương án bảo quản riêng nếu có một phase sao lưu được duyệt.
