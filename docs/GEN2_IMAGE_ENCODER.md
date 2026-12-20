# W0.6 — Mã hóa ảnh Gen2 độc lập

20/12/2026 · Windows x64 · Python 3.13.18 · MIT · 0 đồng

Đích nghiên cứu là Redmi Watch 5 Active M2351W1, Global HyperOS V2.2.111, profile 3651, 320 × 385. **13/13 ảnh WristNav khớp 170.304/170.304 pixel RGBA sau chuẩn hóa.** Chỉ tạo khung ảnh trong RAM. Chưa tạo descriptor, widget, gói cài đặt hoặc dữ liệu truyền tới đồng hồ.

## Tái lập

Từ gốc repo, dùng Python có sẵn và thư viện chuẩn. [Bộ kiểm thử](../watchface/test_gen2_encoder.py) tự vẽ nền tuyến, chữ số 18 giờ 25 phút, pin, mũi tên, dải màu và gradient. Không tải tài nguyên.

```powershell
python -I -B -W error watchface/test_gen2_encoder.py
python -I -B -W error watchface/test_gen2_encoder.py --bench
```

Để đối chiếu riêng khi đã có hai tệp đúng SHA-256 theo [W0.5](GEN2_ASSET_DECODER.md), đặt `tech-hud-vi.bin` và `two-skies-pop.bin` trong `build/w05/`, chạy `python -I -B watchface/test_gen2_encoder.py --compare`. Chỉ đọc cấu trúc và so sánh đầu ra hai bộ đọc. Không dùng ảnh trong các tệp đó làm đầu vào encoder. CI chạy 12 test Bounds của W0.5 và 6 test W0.6, không cần các mẫu này.

## Hợp đồng khung

[encode(w, h, rgba, split=False)](../watchface/gen2_encoder.py) nhận bytes RGBA8, giữ cả RGB khi alpha bằng 0. Mỗi màu mới được cấp chỉ số theo lần xuất hiện đầu tiên. Từ chối quá 256 màu, ảnh ngoài 1–320 × 1–385, sai số byte hoặc khung quá 65.536 byte. Đây là giới hạn nghiên cứu. Không suy ra giới hạn thiết bị.

| Vị trí byte | Quy tắc áp dụng |
|---|---|
| 0, 4 | Hai u32 LE, số pixel và giá trị 0 quan sát được. Chưa biết ý nghĩa trường thứ hai. |
| 8, 12 | u32 BE tính từ byte 8 tới cuối dữ liệu, tiếp theo là `43 08 20 00`. Với một dải, độ dài gồm đệm tới bội số 4 byte. Với hai dải, loại đệm căn cuối khung. |
| 16, 20 | Rộng và cao u16 BE, sau đó cặp u16 BE (N, 0) hoặc (0, 256). Trường hợp 256 màu dựa trên hai sprite W0.5. |
| 24 | N mục BGRA, mỗi mục 4 byte. |
| 24 + 4N | Số dòng mỗi dải và số dải u16 BE. Tiếp theo là một u32 BE cho mỗi điểm bắt đầu dải tính từ byte 8. |
| Sau bảng offset | Một mô tả cây động dùng chung, đệm 0 tới bội số 32 bit. Mỗi dải bắt đầu ở biên 4 byte với 3 bit điều khiển có giá trị 4 hoặc 5 (cuối), rồi đến dữ liệu và mã kết thúc 256. Mỗi hàng giải nén bắt đầu bằng byte 0. |

Encoder chọn một dải mặc định, kể cả nền 385 dòng. Chỉ bật `split=True` cho 129–256 dòng, tách sau dòng 128. Hai mẫu thử 129 và 256 kiểm tra biên của mô hình quan sát ở 172 và 213 dòng. Chưa có đối chứng cho 4 dải trên nền 385 dòng. Không suy rộng tổ hợp bảng 256 màu và hai dải thành cấu hình đã được thiết bị hỗ trợ.

Theo [RFC 1951](https://www.rfc-editor.org/rfc/rfc1951.html#section-3.2.7), encoder ghi các độ dài mã trực tiếp, dùng mã Huffman chuẩn tắc cân bằng, ưu tiên mã ngắn cho ký hiệu thường gặp. Hai lượt duyệt thu tần suất chung rồi ghi mã. LZ77 chỉ tìm chuỗi lặp cách 1 byte hoặc 1, 2, 4, 8 hàng, tối đa 258 byte và đặt lại lịch sử mỗi dải. Đây là lựa chọn riêng của WristNav. Cây tạo ra dài 334–694 bit, khác cây 790 bit một dải và 258–286 bit hai dải của mẫu. Chưa biết firmware có ràng buộc riêng về cây, bảng màu hoặc bộ nén. Không suy đoán checksum, thứ tự kênh của `4c 18 20 00` hay trường cấp gói.

## Kiểm chứng độc lập

[Bộ đọc bit](../watchface/gen2_audit.py) tự đọc trường, mã lặp độ dài, literal, khoảng lùi, giới hạn từng dải, EOB và đệm. Nó ghép lại một luồng DEFLATE liên tục giữ nguyên BFINAL, rồi kiểm tra bằng zlib raw với giới hạn (w+1) × h cộng một byte phát hiện tràn. [Decoder W0.5](../watchface/gen2_assets.py) giải từng dải riêng. Hai cách đều dùng zlib, chỉ bộ đọc mới đếm độ dài và xác định EOB từng bit độc lập trước khi giải nén.

| Đối chứng khóa hash W0.5 | Một dải đạt nghiêm ngặt | Hai dải đạt nghiêm ngặt | Cần thêm bit 0 để kết thúc |
|---|---:|---:|---:|
| Tech HUD VI | 48 | 0 | 2 thiếu 1 bit, 3 thiếu 2 bit |
| Two Skies Pop | 1.091 | 48 | 14 thiếu 1 bit |

**1.187/1.206 khung bảng màu đạt kiểm tra nghiêm ngặt.** Riêng 19 ngoại lệ, phép chẩn đoán trong RAM cho phép đọc thêm tối đa một byte 0 và đo số bit thực sự dùng. W0.5 khi ghép lại cây có sẵn bit 0 ở cuối do làm tròn số byte. Điều này giải thích vì sao zlib có thể trả đúng pixel. Chưa xác định quy ước của compiler hay cách firmware xử lý. Không kết luận các mẫu bị lỗi. Tất cả 1.206 đầu ra sau đối chiếu trùng decoder cũ, chỉ Tech HUD có PNG nguồn. Bỏ qua preview ba byte mỗi pixel của Two Skies. Encoder luôn ghi đủ EOB và cả 13 khung mới đều qua kiểm tra nghiêm ngặt.

Các ca âm bao gồm quá số màu, kích thước, giới hạn nén, sai header, offset trùng, sai cây, điều khiển, đệm, cắt cụt ở mọi byte của khung 1 × 1 và khai báo kích thước nhỏ hơn đầu ra thực. Kiểm tra cấu trúc không phát hiện mọi thay đổi hợp lệ về màu hoặc nội dung. SHA-256 của chuỗi 13 khung theo thứ tự fixture qua nhiều lần chạy là `41818c4a70a84031faa95b218aaea5a96a5c10ecf3acd740db2b46dc62f1723b`.

## Đo trên Windows

PNG nguồn được tạo và đọc lại trước mã hóa. Mỗi ảnh được mã hóa hai lần, kiểm tra bằng cả hai bộ đọc rồi ghi và đọc PNG đầu ra trong RAM. Chỉ gradient 64 × 64 cần giảm màu. Phép cắt RGB332 giữ nguyên alpha làm đổi 4.080/4.096 pixel trước encoder. 12 ảnh còn lại giữ nguyên toàn bộ màu, kể cả trong suốt và bán trong suốt. Sai khác sau chuẩn hóa bằng 0.

Đơn vị kích thước và đỉnh cấp phát là byte. Tỷ lệ bằng khung chia PNG gốc, lớn hơn 1 nghĩa là tốn thêm dung lượng. Tỷ lệ gradient bao gồm giảm màu. Thời gian là trung vị 5 lần gọi mỗi hàm, tính bằng ms, không tính PNG, kiểm tra độc lập hay giảm màu. Đỉnh tracemalloc đo trong lượt riêng, không đại diện cho tổng RAM tiến trình hoặc đồng hồ.

| Ảnh | PNG | Khung | Tỷ lệ | Mã hóa | Giải mã | Đỉnh mã | Đỉnh giải | Bit cây |
|---|---:|---:|---:|---:|---:|---:|---:|---:|
| route | 3772 | 1456 | 0.386 | 48.336 | 8.676 | 267993 | 11617271 | 694 |
| H1 | 126 | 140 | 1.111 | 0.597 | 0.260 | 10060 | 122886 | 678 |
| H8 | 150 | 160 | 1.067 | 0.721 | 0.299 | 10796 | 122906 | 675 |
| M2 | 149 | 156 | 1.047 | 0.819 | 0.250 | 10764 | 122902 | 678 |
| M5 | 145 | 148 | 1.021 | 0.751 | 0.247 | 10700 | 122894 | 663 |
| battery | 124 | 148 | 1.194 | 0.501 | 0.232 | 9992 | 91322 | 667 |
| arrow | 249 | 204 | 0.819 | 1.938 | 0.377 | 17853 | 386222 | 669 |
| ramp64-127 | 412 | 448 | 1.087 | 1.656 | 0.399 | 27020 | 386610 | 669 |
| ramp256-128 | 1259 | 1444 | 1.147 | 1.953 | 0.564 | 80229 | 398295 | 677 |
| ramp64-129 | 413 | 484 | 1.172 | 1.526 | 0.407 | 27143 | 391946 | 669 |
| ramp256-256 | 1369 | 1748 | 1.277 | 3.415 | 0.874 | 89039 | 781218 | 677 |
| ramp64-385 | 560 | 500 | 0.893 | 4.136 | 1.103 | 45442 | 1172088 | 669 |
| gradient | 12073 | 840 | 0.070 | 2.264 | 0.361 | 34717 | 390231 | 643 |

Hồi quy Windows đạt CTest C++17 và JS 2/2, web 14/14, RGB565, widget 17/17, LVGL headless, mock tham chiếu, W0.5 19/19 và W0.6 6/6. Không chạy compiler đóng.

## Quyết định

**GO có điều kiện cho W0.7 sau nghiệm thu** để viết validator chỉ đọc. Kiểm tra biên bảng, vùng chồng lấn, liên kết widget và khung, phân loại riêng 19 trường hợp cần bit bổ sung và trường chưa hiểu. Chưa dùng kết quả để cấp phép cài gói.

**NO-GO cho đồng hồ thật và dẫn đường realtime từ iPhone.** Còn thiếu kiểm chứng định dạng trên đúng firmware, đường cài và phục hồi phần mềm an toàn giữ Mi Fitness, cùng API chính thức cho nguồn dữ liệu tùy chỉnh. Không thay đổi HyperOS, firmware V0.0.6 hoặc thiết bị.
