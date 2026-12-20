# W0.7 — Kiểm tra gói watchface Gen2 độc lập

20/12/2026 · Windows x64 · Python 3.13.18 · MIT · 0 đồng

Đích nghiên cứu là Redmi Watch 5 Active M2351W1, Global HyperOS V2.2.111, profile 3651, 320 × 385. **Cả ba gói nhận WARNING.** Kiểm tra tĩnh không xác nhận firmware của người thử upstream, khả năng cài, hiển thị, gỡ hay phục hồi trên đồng hồ.

## Chạy chỉ đọc

Từ gốc repo, dùng [validator](../watchface/gen2_validator.py) và [test](../watchface/test_gen2_validator.py) với Python chuẩn. Các lệnh đọc mẫu yêu cầu tệp cục bộ do người nghiên cứu cung cấp. CI chỉ dùng các phần dữ liệu riêng lẻ tự tạo trong RAM.

```powershell
python -I -B -W error watchface/test_gen2_validator.py
python -I -B watchface/gen2_validator.py build/w05/tech-hud-vi.bin --source build/w05/tech.zip
python -I -B watchface/gen2_validator.py build/w05/two-skies-pop.bin --json
python -I -B watchface/gen2_validator.py build/w07/n.bin --source build/w07/n.fprj --json
```

JSON gửi ra stdout. Các trường chính gồm sha256, groups, checks, source_checked, widgets, frames, frame_counts, warnings và error khi thất bại. Chỉ nhận ZIP hoặc XML nguồn đúng hash đi cùng đúng BIN. Với đầu vào khác, không gán tên mẫu và không áp dụng ngoại lệ EOB. Không có chức năng sửa hoặc ghi gói.

| Mức | Cách đọc |
|---|---|
| PASS | Kiểm tra cụ thể hoặc khung có đủ bằng chứng trong phạm vi đã mô hình hóa. |
| WARNING | Đọc được nhưng còn ngoại lệ hoặc chưa biết ý nghĩa. Toàn gói luôn giữ tối thiểu mức này vì còn metadata chưa xác minh. |
| FAIL | Vi phạm cấu trúc, liên kết, giới hạn nghiên cứu, giải nén hoặc yêu cầu đối chứng. Dừng tại lỗi đầu tiên. Các số đếm trước lỗi chỉ là một phần. |

Mã thoát 1 cho FAIL, 0 cho báo cáo hoàn tất kể cả WARNING. Khi tự động hóa cần đọc status và warnings. Không dùng mã thoát để cho phép cài đặt.

## Phạm vi và bằng chứng

- [W0.3](DYNAMIC_WATCHFACE_PACKAGE.md) và [check_pairs](../watchface/check_pairs.py) cung cấp hai cặp nguồn. [W0.4](GEN2_COMPILER_VALIDATION.md) ghi giới hạn compiler. Không dùng compiler. [W0.5](GEN2_ASSET_DECODER.md) ghi nguồn và SHA-256 của [Tech HUD VI v1.1.5](https://github.com/khahdihdz/redmi-watch-5-active-tech-hud-vi/releases/tag/v1.1.5) và [Two Skies Pop](https://github.com/xag/watch-faces/tree/169d3913a4e23b060913a3fcfc89d5f81c1db561/redmi-watch-5-active/two-skies).
- [NothingRus V2](https://github.com/drhack999/redmi-watch-5-active-ai/tree/c77b4582fd1cee59d9542996f49c92d930e40f49/watchface) khớp lại BIN SHA-256 `23d334eca378f97348413e93ff74424287b77e6c878b14c957326a150b0dbc9b` và FPRJ `6b67d11894d2c34b2b628f809b27087a8f6db9d36e759ffe005e1ee120db72b3`. BitmapList của widget_DistKm và descriptor cùng ghi 61 ảnh. Validator mở rộng kiểm tra bảng chiều dài đến 61, giữ nguyên giới hạn 43 của decoder cũ.
- [gen2_assets](../watchface/gen2_assets.py) kiểm tra tiền tố 8 byte, ranh giới preview ở +32, 10 cặp count/start từ +176, mục 16 byte từ +256, ID theo nhóm và thứ tự, vùng dữ liệu liên tục không trùng. Kiểm tra kích thước thực qua phạm vi, tổng độ dài và preview tới EOF. Không gán nghĩa cho toàn bộ header, từ thứ hai của mục, checksum hoặc mã model trong BIN.
- Giới hạn nội bộ gồm 450.000 byte/gói, 64 mục/nhóm, nhóm có dữ liệu 0/2/3/7, 65.536 byte/khung, 1.500 khung và 6.500.000 pixel/gói. Đây là ngân sách kiểm tra offline. Dữ liệu ngoài phạm vi có thể thuộc biến thể chưa hỗ trợ.
- Mục vị trí nhóm 0 dẫn tới ảnh nhóm 2 hoặc qua nhóm 7 tới danh sách nhóm 3. Kiểm tra nguồn quan sát, điểm neo, số chữ số, kích thước, bước cách và biên màn hình. Với dạng chỉ mục, so chiều dài quan sát 16 + 4N, chưa diễn giải các giá trị chọn ảnh. Chưa có XML thì mã nguồn dữ liệu chỉ là đối chiếu theo mẫu. FPRJ của Tech HUD và NothingRus xác nhận profile 3651, không suy ra profile từ kích thước BIN.
- [gen2_audit](../watchface/gen2_audit.py) đối chiếu luồng liên tục với kết quả giải nén từng dải, bảng màu BGRA, alpha, chỉ số, bit đệm và giới hạn đầu ra. Preview ba byte mỗi pixel có kiểm tra cây và EOB nhưng chưa kết luận thứ tự kênh. [Encoder](../watchface/gen2_encoder.py) chỉ tạo ảnh test độc lập.

## Kết quả theo mẫu

| Mẫu | Byte | Mục 0/2/3/7 | Vị trí hoạt động theo liên kết | Liên kết dữ liệu | Khung PASS | Khung WARNING |
|---|---:|---|---:|---:|---:|---:|
| Tech HUD VI | 80.460 | 13/1/5/12 | 13 | 12 | 48 | 5 |
| Two Skies Pop | 449.052 | 64/5/50/59 | 63 | 59 | 1.139 | 15 |
| NothingRus V2 | 101.004 | 13/2/11/11 | 13 | 11 | 188 | 8 |
| Tổng | | 246 mục | 89 | 82 | 1.375 | 28 |

Ba bảng và toàn bộ descriptor qua kiểm tra. 74 mục ảnh gồm 8 ảnh đơn và 66 danh sách. Trong 1.403 khung có 3 preview ngoài bảng và 49 khung hai dải. 26 vị trí và 23 liên kết dữ liệu có đối chứng XML. Không tính số liên kết thành số nguồn dữ liệu riêng biệt.

Two Skies có vị trí 63 toàn số 0 và ảnh 02000003 không thấy liên kết. Chưa xác định đây là mục dự phòng hay thiếu tham chiếu. Năm vị trí 53, 55, 56, 58, 62 có byte khoảng cách FC, FD hoặc FE. Chỉ kiểm tra ô đầu tiên, không giả định số có dấu. 84/89 vị trí kiểm tra được toàn bộ hình chữ nhật theo mô hình. Preview 180 × 216 dạng `4c 18 20 00` là cảnh báo khung duy nhất ngoài nhóm EOB.

## Điều tra kết thúc khối

Theo [RFC 1951 §3.2.3 và §3.2.7](https://www.rfc-editor.org/rfc/rfc1951.html#section-3.2.3), ký hiệu 256 kết thúc dữ liệu khối. RFC mô tả DEFLATE, không quy định cách Gen2 tách cây. [W0.6](GEN2_IMAGE_ENCODER.md) phát hiện 19 trường hợp trên hai mẫu. W0.7 đo điểm bắt đầu mã 256 và thêm 8 trường hợp NothingRus.

Tất cả 27 trường hợp là một dải, cây 790 bit, mã 256 dài 14 bit. W0.5 ghép lại cây với ceil(790/8) = 99 byte, tạo dư 2 bit 0. W0.6 giới hạn trình đọc ở biên khối lưu trữ. W0.7 ghi offset từ bit điều khiển đầu dải, đếm đến hết mã cuối và xác nhận phần thiếu chỉ nằm trong mã 256. Số bit thiếu bằng offset + 14 trừ số bit lưu. Trong JSON, padding âm biểu thị thiếu bit. Trường strip_byte tính từ đầu khung.

| Mẫu | ID hex | Chỉ số khung từ 0 | Offset bit | Thiếu bit 0 |
|---|---|---|---:|---:|
| Tech | 03000000 | 4 | 10004 | 2 |
| Tech | 03000001 | 3 | 1396 | 2 |
| Tech | 03000003 | 8 | 10419 | 1 |
| Tech | 03000004 | 0 | 2323 | 1 |
| Tech | 03000004 | 5 | 2068 | 2 |
| Skies | 0300002b | 3, 7, 8, 9, 11, 21, 22, 24, 25, 42 | 6259 | 1 |
| Skies | 0300002d | 4, 5 | 2099, 2227 | 1 |
| Skies | 0300002f, 03000030 | 2 mỗi danh sách | 1971 | 1 |
| NothingRus | 03000003, 03000007, 03000008, 03000009 | 4 mỗi danh sách | 468 | 2 |
| NothingRus | 03000005 | 11 | 1108 | 2 |
| NothingRus | 03000005 | 20 | 1043 | 1 |
| NothingRus | 03000005 | 33, 58 | 1076 | 2 |

Chỉ trên gói đúng hash, phép dò bổ sung số 0 trong RAM phải tái lập đúng kích thước, khoảng lùi, EOB và pixel của W0.5. 17 khung thiếu 1 bit, 10 khung thiếu 2 bit. Điều này giải thích khác biệt giữa hai công cụ. Chưa có cơ sở kết luận quy ước firmware, lỗi compiler hay tính an toàn. Các luồng khác thiếu bit vẫn FAIL.

## Hồi quy và quyết định

Windows đạt 14 test validator, 19 decoder, 6 encoder, CTest 2/2, web 14/14, RGB565, widget 17/17, LVGL headless và mock. Các test âm dùng dữ liệu rời trong bộ nhớ, kiểm tra đầu vào rỗng, header, giới hạn, ID, offset, chồng lấn, liên kết, biên, descriptor, cắt cụt, bảng màu, cây và ngân sách giải nén. Kiểm tra JSON với cả ba mẫu và đầu vào XML sai loại. Không đưa mẫu vào CI.

**GO có điều kiện cho W0.8 sau duyệt** với mô hình dữ liệu, tính kích thước, bố trí offset và kiểm tra chéo từng phần bằng ảnh WristNav. **NO-GO cho xuất gói cài đặt hoàn chỉnh** tới khi xác minh metadata, liên kết, quy ước EOB, preview và có đối chứng độc lập ngoài bộ đọc cùng dự án.

**NO-GO cho triển khai trên M2351W1 và dẫn đường realtime từ iPhone.** Chưa xác minh đường cài và phục hồi an toàn trên đúng firmware hay API nhận dữ liệu riêng giữ nguyên Mi Fitness. Không tiếp xúc thiết bị, sửa firmware hoặc tạo gói.
