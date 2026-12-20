# W0.8 — Bố trí tài nguyên Gen2 cho WristNav Watchface V0.0.3

20/12/2026 · Windows x64 · Python 3.13.18 · MIT · 0 đồng

**GO cho mô hình offline. NO-GO cho xuất BIN.** Đích nghiên cứu là Redmi Watch 5 Active M2351W1, Global HyperOS V2.2.111, profile 3651, 320 × 385. Không xác nhận firmware của người dùng upstream. Không đánh giá cài đặt hoặc khôi phục bằng kết quả kiểm tra ảnh.

## Tái lập

[Builder](../watchface/gen2_builder.py) dùng thư viện chuẩn. [14 bài kiểm thử](../watchface/test_gen2_builder.py) chạy trong RAM. Đứng ở gốc repo với Python 3.13 đã có.

```powershell
python -I -B -W error watchface/test_gen2_builder.py
python -I -B watchface/gen2_builder.py --save
```

Lệnh thứ hai in đường dẫn tới thư mục mới trong `build/w08/model-*/`. Mỗi lần chạy lưu một `wristnav-v0.0.3.json` và 29 tệp `.frame` rời rồi đọc lại để kiểm tra. Git bỏ qua thư mục này. Không có tham số xuất BIN. SHA-256 của JSON UTF-8, LF, khóa sắp xếp là `ee948424c7b0ee8b579aecf6cd696c9fdebe710606247c8a9208ec73fb5da5a4`.

Đối chiếu tùy chọn bằng `python -I -B watchface/gen2_builder.py --compare` khi đã có đủ ba BIN, ZIP Tech và FPRJ NothingRus đúng đường dẫn và SHA-256 từ [W0.7](GEN2_PACKAGE_VALIDATOR.md). Chỉ đọc. Không tải mẫu trong CI. Không dùng compiler đã khảo sát ở [W0.4](GEN2_COMPILER_VALIDATION.md).

## Đối chiếu cấu trúc

Dùng độ dài từng mục từ [decoder W0.5](GEN2_ASSET_DECODER.md) để tính lại vị trí theo một quy tắc chung, rồi so với từng mục trong bảng gốc. Khớp cả 30 cặp số lượng/vị trí bảng nhóm và 246 bộ ID/offset/độ dài. Đây là kiểm tra bố trí khi biết kích thước, không tái biên dịch nguồn. [W0.3](DYNAMIC_WATCHFACE_PACKAGE.md) đối chiếu XML trên Tech và NothingRus. Two Skies thiếu dự án nguồn.

| Mẫu khóa hash | Số mục nhóm 0/2/3/7 | Đầu dữ liệu | Preview bắt đầu | Preview gồm descriptor | EOF | Cảnh báo EOB |
|---|---|---:|---:|---:|---:|---:|
| [Tech HUD VI](https://github.com/khahdihdz/redmi-watch-5-active-tech-hud-vi/releases/tag/v1.1.5) | 13/1/5/12 | 752 | 67.792 | 12.668 | 80.460 | 5 |
| [Two Skies Pop](https://github.com/xag/watch-faces/tree/169d3913a4e23b060913a3fcfc89d5f81c1db561/redmi-watch-5-active/two-skies) | 64/5/50/59 | 3.104 | 438.364 | 10.688 | 449.052 | 14 |
| [NothingRus V2](https://github.com/drhack999/redmi-watch-5-active-ai/tree/c77b4582fd1cee59d9542996f49c92d930e40f49/watchface) | 13/2/11/11 | 848 | 89.700 | 11.304 | 101.004 | 8 |

### Ma trận metadata

VERIFIED chỉ áp dụng cho phép kiểm tra nêu trong bảng. OBSERVED là mẫu lặp lại trong tệp. HYPOTHESIS cần đối chứng mới. UNKNOWN không có giá trị để ghi. Offset tính theo byte từ 0, các trường số cấp gói đọc little-endian.

| Trường | Mức | Bằng chứng và giới hạn |
|---|---|---|
| +0…7 | OBSERVED | Cùng tiền tố mà validator W0.7 nhận diện. Không suy ra phiên bản hay SKU. |
| +16, +20, +28 | OBSERVED | Đọc u32 được 2048, 65536, 1 ở cả ba. Chưa biết cờ hoặc đơn vị. |
| +32 | VERIFIED | Đúng cuối vùng mục, đầu descriptor preview và khớp biên EOF. |
| +40, +104 | OBSERVED | Chuỗi số ASCII 9 ký tự và chuỗi tên tương ứng từng mẫu. Chưa xác minh chiều dài cấp phát, quy tắc mã hóa hay phạm vi duy nhất. |
| Chuỗi số dùng làm ID cài đặt | HYPOTHESIS | Không cấp ID mới. Nếu là khóa nhận diện, trùng giá trị có thể ảnh hưởng lựa chọn hoặc thay thế mặt. |
| +172 | OBSERVED | Cùng giá trị với +32 trong cả ba. |
| +172 bắt buộc đồng bộ với +32 | HYPOTHESIS | Chưa biết phần mềm nào đọc trường này. Không ghi trường dự phòng. |
| Các byte còn lại trước +176, tính toàn vẹn, nhận dạng profile trong BIN | UNKNOWN | Không suy diễn byte 0 là mặc định, không tự tạo checksum hay giá trị xác thực. |
| +176…255 | VERIFIED | 10 cặp u32 số mục và vị trí tuyệt đối. Nhóm rỗng giữ con trỏ hiện tại. |
| Mục 16 byte từ +256, các vị trí +0/+8/+12 trong mục | VERIFIED | ID bằng nhóm dịch trái 24 bit cộng chỉ số, offset tuyệt đối và kích thước. Không chồng lấn hoặc hở vùng. |
| +4 trong mục | OBSERVED | 246 từ đều bằng 0. Ý nghĩa UNKNOWN. |
| Thứ tự vật lý và căn chỉnh | OBSERVED | Bảng theo 0, 2, 3, 7. Dữ liệu theo 0, 7, 2, 3, ID tăng trong nhóm, biên chia hết cho 4. Không kết luận bắt buộc với mọi compiler. |
| Nhóm 0 | VERIFIED | 16 byte, target u32 và điểm neo x/y u16 đối chiếu XML. Tám byte cuối UNKNOWN. |
| Nhóm 2 và 3 | VERIFIED | Descriptor 12 byte, danh sách thêm 4 byte chiều dài mỗi khung. Tổng chiều dài và số khung khớp. |
| Nhóm 7 | VERIFIED | Nguồn ở +0, số chữ số +2, kiểu số +3, ID danh sách +8, khoảng cách số +13 theo hai cặp XML. |
| Chọn thứ và giá trị đặc biệt | UNKNOWN | Quan sát 7 chỉ mục 0–6 cho nguồn 2012. Chưa biết ngày đầu tuần, cách xử lý số trống, pin không xác định hoặc các byte riêng của binding. |
| Preview | OBSERVED | Tech dùng 320 × 385, hai mẫu khác 180 × 216. Two Skies dùng ba byte/pixel chưa xác minh thứ tự kênh. Không suy ra yêu cầu runtime. |

Cả ba gói vẫn WARNING. 27 EOB cần thêm 1–2 bit 0 khi tái dựng vẫn chưa rõ quy ước. Không áp dụng ngoại lệ này cho bất kỳ khung WristNav nào.

## Mô hình JSON và tài nguyên gốc

`groups` mô tả 10 bảng, `records` theo thứ tự dữ liệu với ID số nguyên, slot trong bảng, offset và size. `images` ghi kích thước, nhãn, tệp, hash và vị trí từng khung tương đối từ đầu descriptor. Preview ngoài bảng có ID null. `widgets` liên kết vị trí với ảnh hoặc binding và danh sách. `metadata` giữ 8 nhóm chưa giải quyết dưới dạng UNKNOWN với giá trị null. Không ghi byte thay thế vào mô hình.

| Thành phần | ID hex | Offset | Byte dự kiến |
|---|---|---:|---:|
| Khoảng dành cho header và bảng | — | 0 | 528 |
| 7 vị trí | 00000000–00000006 | 528 | 112 |
| 5 binding số và 1 binding thứ | 07000000–07000005 | 640 | 144 |
| Nền và tuyến minh họa tĩnh | 02000000 | 784 | 1.000 |
| 10 chữ số lớn 44 × 72 | 03000000 | 1.784 | 1.452 |
| 10 chữ số nhỏ 16 × 28 | 03000001 | 3.236 | 1.428 |
| 7 nhãn thứ 40 × 28 | 03000002 | 4.664 | 1.096 |
| Preview 320 × 385 | — | 5.760 | 1.308 |

**7.068 byte là biên cuối tính toán.** Chưa có tệp gói tương ứng. Ảnh do WristNav tự vẽ, dùng màu mint, chữ số bảy đoạn và đường rẽ tĩnh. Preview minh họa 18 giờ 25, T2, ngày 07 tháng 09, pin 085%. Quy ước T2 đến CN và số 0 đầu là lựa chọn minh họa. Không có dữ liệu dẫn đường thật.

| Trường | Mã nguồn hex | Điểm neo trái | Khung hiển thị |
|---|---|---|---|
| Giờ, phút | 0811, 1011 | (60,76), (172,76) | 88 × 72 mỗi trường |
| Thứ | 2012 | (32,22) | 40 × 28 |
| Ngày, tháng | 1812, 1012 | (92,22), (136,22) | 32 × 28 mỗi trường |
| Pin | 0841 | (216,22) | 48 × 28, dấu % trên nền |

## Nghiệm thu và giới hạn

- [Encoder W0.6](GEN2_IMAGE_ENCODER.md), decoder, auditor và validator kiểm tra riêng 5 descriptor, 29 khung và 290.400 pixel RGBA. Không giảm màu, 0 pixel sai, không chấp nhận thiếu EOB. Hai lần tạo độc lập khớp từng byte.
- Kiểm tra 7 vị trí và 6 binding qua đầu vào rời của validator. Thay đổi các byte không đọc giữa hai mẫu đánh dấu 55 và AA hex để tránh phụ thuộc giá trị mặc định. Không nối các phần thành gói. Mô hình không được cấp PASS toàn gói.
- Kiểm thử phát hiện ID trùng, khoảng trống, chồng lấn, lệch biên, thiếu liên kết, tràn màn hình, thiếu metadata và tệp, ảnh sai kích thước hoặc sai pixel kể cả khi tính lại hash. Xuất gói bị từ chối ngay cả khi tự đổi nhãn thành VERIFIED.
- Hồi quy Windows đạt CTest 2/2, web 14/14, RGB565, widget 17/17, LVGL headless, mock, decoder 19/19, encoder 6/6, validator 14/14 và builder 14/14.

**GO W0.9 sau nghiệm thu** để kiểm tra render độc lập từ JSON và ảnh rời. Chưa kiểm chứng hiển thị động. **NO-GO** xuất BIN cài đặt, triển khai M2351W1 và dẫn đường realtime từ iPhone. Xem [lộ trình](ROADMAP.md) về recovery và điều kiện xét W1.0.
