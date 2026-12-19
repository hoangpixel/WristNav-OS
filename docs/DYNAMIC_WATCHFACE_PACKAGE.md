# W0.3 — Đối chiếu gói watchface động trên profile 3651

19/12/2026 · Redmi Watch 5 Active M2351W1 · Global V2.2.111 · 320 × 385 · 0 đồng

**GO cho đối chiếu offline. NO-GO cho xuất WristNav V0.0.3 và cài trên thiết bị.** Đã nối được trường pin và tháng từ XML đến bảng tài nguyên trong hai gói độc lập. Chưa có trình biên dịch xác minh được quyền dùng và hỗ trợ đúng đích để tái tạo các gói. Chưa chứng minh khả năng giải mã ảnh an toàn trên firmware đích. Giữ [V0.0.2](DYNAMIC_WIDGET_RESEARCH.md) làm bản xem trước với pin mô phỏng.

## Hai cặp nguồn và gói

1. [Tech HUD VI của khahdihdz](https://github.com/khahdihdz/redmi-watch-5-active-tech-hud-vi/tree/45dd5e4a7bd95eee07433abdd465ddc877d4a5d3) · [v1.1.5 pre-release](https://github.com/khahdihdz/redmi-watch-5-active-tech-hud-vi/releases/tag/v1.1.5). BUILD-INFO ghi ngày 23/10/2026, commit 45dd5e4, compiler của Mi Create tại 586a917dec69626447254adc965daabb97fb30dc, SHA-256 `bf0f7230f4fd08ed45d9a9fd1b8359a679b04b87998825a259e0ef49ba239f30`. Khớp [compiler-pin.json](https://github.com/khahdihdz/redmi-watch-5-active-tech-hud-vi/tree/45dd5e4a7bd95eee07433abdd465ddc877d4a5d3/docs/compiler-pin.json). Đây là định danh do dự án công bố, chưa kiểm tra file thực thi hoặc phiên bản sản phẩm. Ba SHA-256 của ZIP nguồn, BIN và BUILD-INFO trùng metadata release. Mã và thiết kế MIT, font Lora và DSEG7 theo OFL 1.1, compiler đóng thuộc bên thứ ba.
2. [NothingRus V2 của drhack999](https://github.com/drhack999/redmi-watch-5-active-ai/tree/c77b4582fd1cee59d9542996f49c92d930e40f49/watchface) · c77b458, MIT ở cấp repo. FPRJ và BIN cùng commit, BIN trong ứng dụng Android có cùng Git blob. Script mô tả EasyFace Gen2 và bước đổi ID sau build. Thiếu bản compiler cụ thể, hash compiler và bộ PNG sinh ra. Chưa tái tạo từ nguồn. README nhắc firmware 2.2.111 khi mô tả giao tiếp, chưa ràng buộc kiểm thử hiển thị của đúng SHA-256 với SKU Global.

**Rủi ro thực tế.** [Nhật ký Tech HUD](https://github.com/khahdihdz/redmi-watch-5-active-tech-hud-vi/tree/45dd5e4a7bd95eee07433abdd465ddc877d4a5d3/docs/device-test.md) ghi nhận một số bản cũ gây reboot và tác giả quy nguyên nhân cho cách nén nền. Tác giả báo cấu hình chẩn đoán chạy được. [Trạng thái thử nghiệm](https://github.com/khahdihdz/redmi-watch-5-active-tech-hud-vi/tree/45dd5e4a7bd95eee07433abdd465ddc877d4a5d3/tests/device_verification.json) vẫn ghi `verified=false`, firmware trống, BUILD-INFO cũng chưa xác nhận BIN phát hành. Không dùng các gói gây lỗi để thử. Kiểm tra bảng tham chiếu không loại trừ lỗi khi giải mã.

## Kết quả kiểm tra độc lập

[check_pairs.py](../watchface/check_pairs.py) dùng thư viện chuẩn Python, chỉ đọc bốn tệp có hash đã chốt. Phân tích trên Windows, không chạy mã từ kho mẫu. Cả hai XML khai báo DeviceType 3651. Mã này thuộc công cụ, chưa xác minh là trường nhận dạng bên trong BIN.

| Chỉ số | Tech HUD VI | NothingRus V2 |
|---|---:|---:|
| Tổng byte | 80.460 | 101.004 |
| Mục nhóm 0 / 2 / 3 / 7 | 13 / 1 / 5 / 12 | 13 / 2 / 11 / 11 |
| Khoảng liên tục sau bảng | 31 | 37 |
| Vị trí XML khớp theo quy ước quan sát | 13 | 13 |
| Liên kết dữ liệu tới danh sách ảnh | 12 | 11 |
| Biên ở offset 32 / byte sau biên chưa giải thích | 67.792 / 12.668 | 89.700 / 11.304 |
| PNG riêng đối chiếu kích thước IHDR | 52 | 0, thiếu ảnh rời |

Mười cặp số đếm và vị trí từ byte 176 trỏ vào bảng từ byte 256. Kiểm tra ID nhóm, biên, không hở hay chồng lấn tới biên đã nêu, và mọi mục được tham chiếu. Theo thứ tự XML, nhóm 0 trỏ ảnh đơn nhóm 2 hoặc bản ghi nhóm 7. Ở nhóm 7, đối chiếu hai byte đầu với nguồn, byte +2 với số chữ số, +13 với khoảng cách cho trường số, và tham chiếu +8 tới nhóm 3. Số ảnh trong BitmapList khớp byte +1 của nhóm 3. Kích thước tại +4/+6 khớp PNG nguồn Tech HUD. Chưa đối chiếu nội dung pixel đã nén, thứ tự thực khi vẽ, mọi cờ, phần cuối tệp hoặc chu kỳ cập nhật.

| Trường | Tech HUD VI | NothingRus V2 |
|---|---|---|
| Giờ, phút | Tách 4 chữ số tại X 24, 88, 168, 232 và Y 148. Cùng bộ 64 × 88. Cặp byte 0a11, 0911, 1211, 1111 | 0811 và 1011 tại (112,36), (202,36), hai bộ 38 × 62 |
| Thứ | 2012, 7 ảnh 110 × 26 | 2012, 7 ảnh 68 × 68 |
| Ngày, tháng | 1812, 1012 tại (238,24), (272,24), chung bộ 10 × 24 | 1812, 1012 tại điểm neo (94,290), (105,290), hai bộ 20 × 27 |
| Pin phần trăm | 0841, 3 chữ số, (226,6), 11 ảnh 10 × 24 | 0841, 3 chữ số, (76,186), 11 ảnh 20 × 27 |
| Giây, năm | Đều thiếu | Đều thiếu |

- Cặp byte viết theo thứ tự lưu. Đối chiếu chuỗi nguồn bổ sung số 0 đầu, riêng `1000911` khớp `0a11` trong mẫu Tech HUD. Không tổng quát hóa phép chuyển đổi. Trường giây mới có ứng viên trong Two Skies ở W0.2. Chưa xác nhận hiển thị pin 0–100% trên thiết bị.
- Với Alignment 2, X lưu bằng X + Width ở cả ba trường pin, nhiệt độ, ngày của NothingRus. Ví dụ pin 16 + 60 = 76. Alignment 0 giữ X. Cặp (Alignment, Blanking) (0,0), (0,1), (2,0), (2,1) tương ứng byte +3 là 15, 11, 14, 10 hệ hex trong hai mẫu. Chưa suy ra cách căn giữa. Ảnh thứ 11 của bộ pin Tech HUD có tên chỉ dấu trừ, NothingRus lặp ảnh số 0. Chưa rõ firmware chọn ảnh này khi nào.
- Đối chứng âm trên XML NothingRus trong bộ nhớ, thay riêng X, Value_Src, Digits, Spacing, Blanking và BitmapList của pin. Phát hiện 6/6 sai khác qua hàm compare. Không sửa BIN, không xuất gói thử.

## Tái lập trên máy tính

Đặt dữ liệu công khai vào thư mục riêng ngoài phần theo dõi Git theo bảng. Chỉ cần Python 3.10+ và bốn tệp. Không giải nén ZIP ra đĩa. Chạy từ thư mục gốc bằng `python -I -B watchface/check_pairs.py build/w03`. SHA-256 đầy đủ có trong script. Kết quả mỗi dòng gồm tên trường, nguồn XML, cặp byte, X, Y, chỉ số nhóm 3, số ảnh và kích thước.

| Nguồn | Tên cục bộ |
|---|---|
| [Release v1.1.5](https://github.com/khahdihdz/redmi-watch-5-active-tech-hud-vi/releases/tag/v1.1.5) · redmi-watch-5-active-tech-hud-vi-source.zip và tech-hud-vi.bin | tech.zip và tech-hud-vi.bin |
| [Thư mục watchface](https://github.com/drhack999/redmi-watch-5-active-ai/tree/c77b4582fd1cee59d9542996f49c92d930e40f49/watchface) · NothingRus_V2.fprj và NothingRus_V2.bin | n.fprj và n.bin |

## Đánh giá khả năng tái sử dụng

| Nguồn | Kết luận tại mốc đã xem |
|---|---|
| [ProbeWatch e0f9ef2](https://github.com/cperales/probewatch/blob/e0f9ef229ca84c3db47eab9c61b09f046383c563/docs/watchface-installers.md) | AGPL-3.0-or-later. Đối chứng ảnh phẳng W0.1, chưa xác minh trình tạo bảng động. |
| [Mi Create d7aa9e6](https://github.com/ooflet/Mi-Create/tree/d7aa9e682d43a2454363dbaaba809125901f7b06) và [EasyFace b3255e1](https://github.com/m0tral/EasyFace/tree/b3255e12246181a6287329221f3bed51411d9ba8) | Editor Mi Create GPLv3, compiler đóng. EasyFace liệt kê Active cho Gen2, chưa xác minh điều khoản sử dụng bản compiler cụ thể. Không suy quyền từ giấy phép editor. |
| [py-moodface 46e15fe](https://github.com/changyy/py-moodface/blob/46e15fe8f4dae48fed709c4c4b86f6bf077ae87f/src/moodface/compiler.py) | MIT, gọi compiler bên ngoài. [Tài liệu](https://github.com/changyy/py-moodface/blob/46e15fe8f4dae48fed709c4c4b86f6bf077ae87f/docs/reference.md) nêu cần bản mới hơn cho 3651. |
| [watchface-designer e3aceca](https://github.com/calinhoria/watchface-designer/tree/e3aceca62491ac97b133d0496c60ddedfa8d40c9) | Có 3651 trong danh mục màn hình, danh sách đích của DefaultPacker JavaScript không có 3651. Chưa thấy giấy phép chung. Không đồng nhất 365 và 3651. |
| [Steampunk 35c79d6](https://github.com/khahdihdz/steampunk-watchface-rw5a/tree/35c79d6ed20bc0c2580bf74f27736e9e7521c48e/docs/watchface-bin.md) | MIT cho dự án, phụ thuộc compiler ngoài. ZIP 3.1.0 không có FPRJ hay BIN, BIN phát hành riêng. Tác giả chưa thử phần cứng. |

Chỉ dùng dữ liệu công khai để đối chiếu. Không đưa gói, ảnh, compiler hay mã bên thứ ba vào Git.

## Điều kiện mở lại

1. Xác minh quyền sử dụng, nguồn và định danh compiler Gen2 hỗ trợ 3651 hoặc tìm trình đóng gói mở có kiểm thử đúng model. Ưu tiên tái tạo Tech HUD từ nguồn offline và giải thích khác biệt trước khi dùng đồ họa WristNav. Cần kiểm chứng thêm giây, năm và dữ liệu ảnh nén bằng bộ đọc độc lập.
2. **NO-GO dữ liệu điện thoại.** Các liên kết quan sát chỉ chọn trường hệ thống. [Interconnect](https://iot.mi.com/vela/quickapp/en/features/network/interconnect.html) mô tả Android và QuickApp. [Mi Fitness](https://www.mi.com/global/support/faq/details/KA-484713/) cho phép đổi nền album. Chưa xác minh API cho iPhone ghi nguồn riêng vào mặt 3651 khi giữ Mi Fitness, hoặc tự ẩn chỉ dẫn cũ. Không tải lại mặt liên tục hay dùng dữ liệu sức khỏe, thời tiết làm kênh thay thế.
3. **NO-GO thiết bị.** Cần bằng chứng đúng model, firmware, hash gói và đường phục hồi phần mềm an toàn khi giao diện không khởi động, cùng phê duyệt riêng. Không tương tác đồng hồ, phân tích OTA hoặc sửa HyperOS. Dừng tại W0.3.
