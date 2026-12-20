# W0.5 — Giải mã độc lập tài nguyên ảnh Gen2

20/12/2026 · Windows x64 · Python 3.13.18 · 0 đồng · Đích nghiên cứu Redmi Watch 5 Active M2351W1, Global HyperOS V2.2.111, profile 3651, 320 × 385

**Đã khôi phục chính xác 53 ảnh Tech HUD VI, gồm cả preview cuối tệp.** [W0.4](GEN2_COMPILER_VALIDATION.md) mới đối chiếu tập màu. W0.5 xác nhận thứ tự pixel và alpha bằng 337.348 phép so sánh RGBA. Mẫu thứ hai cho thấy một ảnh có thể dùng nhiều dải nén. Chưa có bằng chứng cho phép triển khai trên đồng hồ.

## Kết quả theo mức bằng chứng

Một khung trong danh sách ảnh được tính là một ảnh. Một widget dùng chung danh sách với widget khác không làm tăng số ảnh. Với Tech HUD, XML ánh xạ thứ tự Widget tới mục vị trí nhóm 0, rồi tới ảnh nhóm 2 hoặc qua nhóm 7 tới danh sách nhóm 3. Tên trong BitmapList quyết định thứ tự PNG đối chứng. Đây là bước tiếp theo của [W0.3](DYNAMIC_WATCHFACE_PACKAGE.md).

| Tech HUD VI v1.1.5 | Khung | Kích thước | Pixel RGBA khớp | Sai |
|---|---:|---|---:|---:|
| Nền 02000000 | 1 | 320 × 385 | 123.200 | 0 |
| Thứ 03000000 | 7 | 110 × 26 | 20.020 | 0 |
| Ngày và tháng 03000001 | 11 | 10 × 24 | 2.640 | 0 |
| Pin 03000002 | 11 | 10 × 24 | 2.640 | 0 |
| Giờ và phút 03000003 | 11 | 64 × 88 | 61.952 | 0 |
| Số phụ 03000004 | 11 | 14 × 24 | 3.696 | 0 |
| Preview tại byte 67.792 | 1 | 320 × 385 | 123.200 | 0 |
| **Tổng** | **53** | | **337.348** | **0** |

Đọc lại 53 PNG xuất ra bằng Python, sau đó dùng System.Drawing trên Windows mở riêng từng PNG đầu ra và PNG trong ZIP, kiểm tra chiều rộng, chiều cao và so GetPixel(x,y).ToArgb() tại mọi vị trí. Cả hai phép kiểm đều đạt. Mỗi sai khác dù chỉ một kênh, kể cả ở pixel trong suốt, đều được tính.

**Hai mốc so sánh nền.** Đối chiếu với src/watchface/images/background.png, 64 màu, khớp 123.200/123.200. So với assets/backgrounds/background.png trước bước xử lý ảnh, 2.114 màu, khớp 100.309 và khác 22.891, không khác alpha. Chênh lệch đã có trong PNG được chuẩn bị cho compiler. Kết quả phù hợp với bước giảm màu và dithering được [tác giả mô tả](https://github.com/khahdihdz/redmi-watch-5-active-tech-hud-vi/blob/45dd5e4a7bd95eee07433abdd465ddc877d4a5d3/scripts/generate_assets.py). Chưa tách được đóng góp riêng của từng thao tác.

### Đối chứng Two Skies Pop

| Loại | Khung | Pixel | Kết luận |
|---|---:|---:|---|
| 43 08 20 00, một dải | 1.105 | 2.663.342 | Giải nén đủ, chỉ số màu trong phạm vi |
| 43 08 20 00, hai dải | 48 | 2.956.800 | 24 ảnh 320 × 213 và 24 ảnh 320 × 172. Mỗi ảnh có dải đầu 128 dòng và dải sau 85 hoặc 44 dòng |
| 4c 18 20 00, hai dải | 1 | 38.880 | Khối cuối 180 × 216. Khôi phục 116.640 byte sau khi bỏ byte lọc của 128 + 88 dòng. Chưa xác nhận thứ tự màu |

Trong 1.154 khung, 1.153 khung bảng màu giải được thành RGBA theo quy tắc Tech HUD. Một khung cuối chỉ kiểm tra được dòng byte. Không có bộ PNG nguồn tương ứng nên **không có số pixel đúng/sai** cho Two Skies. Không xuất đồ họa của mẫu này. Tác giả ghi tên sản phẩm, chưa có FPRJ chứng minh mã 3651 hoặc bản firmware. Không suy từ kết quả này ra hỗ trợ chung của mọi firmware Global.

## Cách đọc đã kiểm tra

Đối chiếu [RFC 1951, mục 3.2.7](https://www.rfc-editor.org/rfc/rfc1951.html#section-3.2.7) và [PNG](https://www.w3.org/TR/png-3/). Các vị trí sau thuộc **hai mẫu đã khóa hash**. Đây là quy tắc đọc có giới hạn.

1. Mười cặp số đếm và offset u32 little-endian bắt đầu tại byte 176. Bảng mục 16 byte bắt đầu tại 256. ID chứa nhóm và chỉ số. Các khoảng nối tiếp không chồng lấn đến biên u32 tại byte 32. Sau biên là một descriptor ảnh đơn. Với Tech HUD, toàn bộ 12.668 byte cuối được tính vào descriptor preview và dữ liệu của nó.
2. Descriptor 12 byte chứa kích thước u16 LE tại +4, +6 và tổng byte khung u32 LE tại +8. Ảnh đơn có dấu 28 0c 00 00. Danh sách 28 N 0c 00 có N độ dài u32 LE trước dữ liệu. Kiểm tra tổng, kích thước lặp lại bên trong và phần đệm.
3. Từ đầu mỗi khung, +0 là số byte pixel u32 LE, +4 bằng 0 trong hai mẫu. Biên stream là 8 cộng số u32 big-endian tại +8. Tại +12 là dấu định dạng. +16, +18 là chiều rộng và cao u16 BE. Loại 43 08 20 00 dùng một byte chỉ số mỗi pixel. Từ +20 thường là số màu u16 BE rồi hai byte 0. Hai sprite Two Skies có 00 00 01 00 khớp 256 phần tử. Tại +24, đổi BGRA sang RGBA cho từng màu. Thứ tự này đã kiểm chứng từng pixel trên Tech HUD.
4. Sau palette là số dòng mỗi dải, số dải (u16 BE), rồi các offset u32 BE tính từ +8. Với loại 4c 18 20 00 quan sát được, không có palette. Mỗi dải chứa một khối DEFLATE động. Phần mô tả cây Huffman nằm giữa bảng offset và dải đầu. Đọc bảng độ dài mã theo RFC để tìm đúng số bit có nghĩa, kiểm tra phần đệm bằng 0. Cả 53 ảnh Tech HUD dùng cây 790 bit trong 100 byte. Two Skies dùng 790 bit cho ảnh một dải, 258–286 bit cho nhóm hai dải bảng màu, 958 bit ở preview.
5. Kiểm tra ba bit thấp đầu dải, 4 cho dải chưa cuối và 5 cho dải cuối. Để đọc độc lập trong RAM, ghép ba bit điều khiển với cây chung bỏ đệm và phần dữ liệu còn lại, đánh dấu luồng tạm là cuối. Dùng zlib raw DEFLATE, yêu cầu đủ chính xác số dòng nhân với (1 + chiều rộng × số byte mỗi pixel), có kết thúc stream. Mọi dòng quan sát được bắt đầu bằng byte lọc 0. Những kiểu lọc Gen2 khác bị từ chối. Bộ đọc PNG nguồn riêng hỗ trợ bộ lọc 0–4.
6. Tech HUD có hai ảnh cao 385 dòng nhưng mỗi ảnh chỉ có **một dải**. Không áp giới hạn 128 dòng một cách phổ quát. Trên 49 khung nhiều dải của Two Skies, giá trị bốn byte cuối stream không khớp Adler-32 big-endian tính trên các dòng đã giải nén gồm byte lọc. Không tự coi bốn byte này là checksum, cũng không kết luận mọi mẫu đều thiếu xác thực. Chưa xác minh giới hạn cây, cửa sổ hoặc cách phần cứng xử lý đệm.

## Nguồn và quyền sử dụng

| Nguồn đã chốt | Phạm vi |
|---|---|
| [Tech HUD VI 45dd5e4](https://github.com/khahdihdz/redmi-watch-5-active-tech-hud-vi/blob/45dd5e4a7bd95eee07433abdd465ddc877d4a5d3/src/watchface/tech_hud_vi.fprj) · [Giấy phép](https://github.com/khahdihdz/redmi-watch-5-active-tech-hud-vi/blob/45dd5e4a7bd95eee07433abdd465ddc877d4a5d3/LICENSE) | FPRJ 3651, thiết kế và mã MIT, font có điều khoản riêng. [Bản v1.1.5](https://github.com/khahdihdz/redmi-watch-5-active-tech-hud-vi/releases/tag/v1.1.5) là pre-release, chưa xác nhận trên máy thật. Chỉ đọc ZIP và BIN, không chạy script hoặc compiler. |
| [xag 169d391](https://github.com/xag/watch-faces/blob/169d3913a4e23b060913a3fcfc89d5f81c1db561/redmi-watch-5-active/two-skies/README.md) | Mẫu cộng đồng Watch 5 Active. Không thấy giấy phép chung, chỉ kiểm tra cục bộ. |
| [Mi Create d7aa9e6](https://github.com/ooflet/Mi-Create/blob/d7aa9e682d43a2454363dbaaba809125901f7b06/src/data/sources.json) · [Issue #140](https://github.com/ooflet/Mi-Create/issues/140#issuecomment-6240001974) | Editor GPLv3, compiler bên thứ ba. Báo cáo cộng đồng mô tả preview RGB565 LE kèm alpha và dải 128 dòng. Chưa có stock đối chứng cùng firmware. Không tái tạo gói từng gây reboot. |
| [Tri Wahyu 7eee280](https://github.com/triwahyu45/RE_Redmi-Watch-5-Active/blob/7eee280719fe747a6c7dcea90dab90f4007d2a34/docs/WATCHFACE_SPEC.md) | MIT. Nêu n65agl nhưng bảng từ 0x1C0 không khớp hai gói này. |
| [small2cats 305ef1d](https://github.com/small2cats/xiaomi-watchface-toolkit/blob/305ef1dee1a98cd84f2471b4b378aff318636d15/docs/FORMAT_SPEC.md) | GPLv3. Mô tả Watch 5 Lite 3652, 410 × 502, FW 5.2.154. Dùng khái niệm tách cây, dải và offset để kiểm tra. Không áp quy tắc checksum, độ cao hoặc giới hạn mã của Lite cho Active. |
| [ProbeWatch e0f9ef2](https://github.com/cperales/probewatch/blob/e0f9ef229ca84c3db47eab9c61b09f046383c563/docs/watchface-installers.md) | AGPL-3.0-or-later. Mô hình ảnh phẳng và bảng tại 0x1C0 hữu ích cho W0.1. Không dùng để xác nhận khung Gen2 có danh sách ảnh ở đây. |

Mã WristNav viết độc lập bằng thư viện chuẩn theo [giấy phép dự án](../LICENSE). Không sao chép mã upstream hoặc đưa tài nguyên vào Git. Không đọc firmware, không thử cài đặt. Hash là định danh tệp, không xác minh khả năng hiển thị trên thiết bị.

## Tái lập offline

Dùng Python 3.10+ và bản sao hợp lệ của các tệp sau trong thư mục Git bỏ qua `build/w05/`. Giữ nguyên ZIP nguồn. Decoder không tải dữ liệu. File BIN và ZIP Tech HUD khớp digest của release, Two Skies khớp hash đã ghi ở [W0.2](DYNAMIC_WIDGET_RESEARCH.md).

| Tệp cục bộ | Byte | SHA-256 |
|---|---:|---|
| tech.zip (redmi-watch-5-active-tech-hud-vi-source.zip) | 743.209 | `d190d4f7850264ad213dcc5bf0c44b140a70246da363c3fdb5e7d803a40d2f84` |
| tech-hud-vi.bin | 80.460 | `6499c8028245a4c6f0a5b2f352fabb14f639667a4587af0c587d67e94bfe135b` |
| two-skies-pop.bin | 449.052 | `6a461ee1df39a0c23fa290a3b6678caf367d4a0a5eb3122d3dd1fe2b2a7c18f1` |

```powershell
python -I -B watchface/gen2_assets.py build/w05
python -I -B watchface/gen2_assets.py build/w05 --skies
python -I -B -W error watchface/test_gen2_assets.py
```

[Decoder](../watchface/gen2_assets.py) ghi 53 PNG và report.json vào build/w05/tech. Chế độ --skies chỉ ghi build/w05/skies/report.json. Tệp JSON liệt kê kích thước, số dải, độ dài cây và kết quả từng ảnh. Trường comparison rỗng nghĩa là thiếu ảnh đối chứng. Không có chức năng đóng gói hoặc giao tiếp thiết bị.

**Giới hạn chủ động của công cụ.** Chỉ nhận tệp đúng độ dài và SHA-256. Mỗi khung tối đa 65.536 byte, hình tối đa 320 × 385, tổng tối đa 6 triệu pixel. Chỉ cho một dải nguyên ảnh hoặc hai dải với dải đầu 128 dòng. Giới hạn giải nén trước khi đọc, dùng tối đa một byte vượt số mong đợi để phát hiện tràn, kiểm tra EOF, màu và chiều dài. Các ngưỡng này do WristNav chọn cho mẫu đã kiểm chứng.

**Kiểm thử Windows.** [19/19 bài](../watchface/test_gen2_assets.py) đạt với đủ ba tệp, không SKIP. Có 12 bài không cần mẫu, 7 bài phụ thuộc mẫu. Đối chứng âm gồm sai hash, tệp cắt, chồng vùng, sai tổng độ dài, sai định dạng, kích thước, offset, bảng màu, cờ dải, cây thiếu, CRC và giải nén quá mức. Chỉ thay đổi dữ liệu kiểm thử trong bộ nhớ. Không lưu tệp lỗi. CI hiện có không tải các mẫu và không thay thế kiểm thử cục bộ này.

**Hồi quy cục bộ.** CTest host đạt 2/2 gồm C++17 và JavaScript. Kiểm tra cú pháp JavaScript, Edge 14/14, W0.1 RGB565 246.872 byte và widget W0.2 17/17 đều đạt. Chạy lại self-test native và reference mock trên máy tính với executable Windows sẵn có, đều đạt. Không build firmware.

## Quyết định

- **GO có giới hạn cho W0.6 sau khi được duyệt.** Nghiên cứu encoder ảnh độc lập với đồ họa WristNav tự tạo, đo round-trip PNG → dữ liệu ảnh → PNG bằng đối chứng độc lập. Tập trung trước vào ảnh bảng màu, một dải và nhiều dải. Tách việc đo sai khác do giảm màu khỏi sai khác do codec.
- **NO-GO cho gói cài đặt và thiết bị.** Còn thiếu mẫu 4c kèm ảnh gốc để chốt thứ tự kênh, bằng chứng về ràng buộc của bộ giải mã máy thật, API iPhone, đường triển khai và phục hồi phần mềm giữ nguyên ghép nối. Chưa xác minh quyền dùng compiler đóng và không cần chạy nó để tiếp tục nghiên cứu ảnh. Không thay đổi [quyết định W0.4](GEN2_COMPILER_VALIDATION.md). Dừng tại W0.5.
