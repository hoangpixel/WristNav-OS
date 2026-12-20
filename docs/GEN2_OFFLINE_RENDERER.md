# W0.9 — Render WristNav Watchface V0.0.3 offline

20/12/2026 · Windows x64 · Python 3.13.18 · Tk 8.6.15 · MIT · 0 đồng

**115 ảnh khớp 14.168.000 pixel RGBA trong các ca đối chiếu.** Màn hình 320 × 385 chạy trên máy tính. Đích nghiên cứu là Redmi Watch 5 Active M2351W1, Global HyperOS V2.2.111, profile 3651. Chưa kiểm chứng trên HyperOS.

## Mở trên Windows

Chạy PowerShell từ gốc repo. Có thể dùng trực tiếp JSON W0.8 đã lưu cùng 29 tệp .frame hoặc tạo lại bằng hai dòng đầu. Thư viện chuẩn Python là đủ. Tk chỉ cần khi mở cửa sổ.

```powershell
$output = python -I -B watchface/gen2_builder.py --save
$model = $output[-1]
python -I -B watchface/gen2_renderer.py $model
```

Giờ máy dùng đồng hồ cục bộ, kiểm tra lại mỗi 500 ms và vẽ lại khi đổi phút hoặc pin. Chọn **Áp dụng** để giữ thời điểm theo ô nhập, **+1 phút** để tăng thời gian trong ô, **Giờ máy** để trở lại giờ hệ thống. Thanh trượt mô phỏng pin 0–100%. **Lưu PNG** lưu riêng vùng đồng hồ vào thư mục mới bên dưới `build/w09/`. Thư mục build được Git bỏ qua.

```powershell
python -I -B watchface/gen2_renderer.py $model --at "2028-02-29 09:41" --battery 72 --png
python -I -B -W error watchface/test_gen2_renderer.py
```

Lệnh đầu xuất PNG ngày nhuận không mở cửa sổ. Bỏ `--png` để mở cửa sổ ở giờ mô phỏng. Ngày không hợp lệ và pin ngoài miền bị từ chối. Số pin mặc định là 85, không đọc pin máy hoặc đồng hồ.

## Đường dữ liệu

[Renderer](../watchface/gen2_renderer.py) chỉ chấp nhận SHA-256 JSON chính xác của [W0.8](GEN2_PACKAGE_BUILDER.md), kể cả định dạng xuống dòng. Đây là giới hạn phiên bản thiết kế. Thay đổi ID, liên kết hoặc metadata đều làm sai hash. Không dùng thông tin đường dẫn trong JSON chưa xác minh. Từng tệp phải khớp số byte và SHA-256. Kiểm tra đủ 17 ID, 7 vị trí, liên kết ảnh và tất cả 29 khung.

[Validator](GEN2_PACKAGE_VALIDATOR.md) dùng [auditor](GEN2_IMAGE_ENCODER.md) cùng [decoder](GEN2_ASSET_DECODER.md) để kiểm tra từng khung ở chế độ nghiêm ngặt. Không cho phép ngoại lệ EOB của 27 khung cộng đồng. Renderer giải mã khung Gen2 trong RAM. Preview được kiểm tra rồi loại ra trước khi tạo danh sách lớp. Không đọc PNG nguồn, không gọi builder khi render.

Thứ tự widget trong JSON quyết định thứ tự vẽ. Nền đục gồm tuyến tĩnh, dấu phân cách và ký hiệu %. Sáu trường chọn nhãn trong danh sách ảnh qua mã nguồn, số chữ số, tọa độ và khoảng cách. Kiểm tra biên trước khi trộn alpha thẳng trên nền đục, làm tròn từng kênh tới số nguyên gần nhất.

**Giả định simulator** gồm thứ Hai là T2 đến Chủ nhật là CN, giờ 24 tiếng, ngày và tháng hai chữ số, pin ba chữ số có số 0 đầu (072%). Lịch dùng datetime của máy. Không suy diễn quy ước firmware hoặc API nhận dữ liệu từ iPhone.

## Kiểm chứng độc lập

| Lớp kiểm tra | Cách phân biệt sai khác | Kết quả |
|---|---|---|
| Đồ họa và codec | So từng khung giải mã với dữ liệu RGBA gốc trong RAM trước khi mã hóa | 29/29 khung khớp |
| Bố cục | Đường đối chứng độc lập đặt glyph gốc theo tọa độ ghi riêng, không dùng JSON, thuật toán trộn của renderer hay preview | 115/115 ảnh khớp |
| Widget thời gian | 7 cặp đầu vào trước và sau chuyển phút, nửa đêm, hết tháng, tháng 2 thường và nhuận, giao thừa. Nhãn mong đợi ghi trực tiếp | 14/14 ảnh khớp |
| Pin và bản đồ | Duyệt 0–100 trên ngày 29/02/2028. Kiểm tra thêm phần nền tĩnh từ dòng 180 | 101/101 ảnh khớp |
| Thứ tự và alpha | Đảo thứ tự lớp, thay preview đã giải mã bằng dữ liệu rỗng, thử alpha 0, 128, 255 tại góc phải dưới | Đạt |
| Đầu vào | Đổi manifest, thiếu tệp, cắt ngắn, thêm byte, hỏng cùng kích thước, tọa độ ngoài màn hình, pin sai kiểu hoặc ngoài miền | Bị từ chối |

Hai đường so sánh dùng chung thiết kế glyph và nền gốc. Vì vậy sai sót trong chính thiết kế có thể cùng xuất hiện ở cả hai. Các phép thử alpha bán trong suốt dùng pixel tổng hợp riêng. Kết quả khớp ảnh không xác nhận cách HyperOS chọn chỉ mục hoặc trộn màu.

[10 bài kiểm thử](../watchface/test_gen2_renderer.py) dùng fixture tự tạo trong thư mục tạm. Kiểm thử riêng trên Windows bằng cửa sổ Tk ẩn đã chuyển 23:59 ngày 28/02/2028 sang 00:00 ngày 29/02, đổi pin 100% và trở lại giờ máy. Đã kiểm tra PNG 320 × 385. CI chỉ chạy phần không cần cửa sổ. Hồi quy Windows đạt CTest 2/2, web 14/14, RGB565, widget 17/17, LVGL headless, mock, decoder 19/19, encoder 6/6, validator và builder mỗi bộ 14/14.

## Quyết định

Giữ UNKNOWN cho nhận dạng và cờ header, từ phụ trong bảng, phần cuối vị trí, mặc định binding, quy ước ngày đầu tuần, chính sách preview và quy tắc toàn vẹn. Không tạo gói BIN.

**GO cho W0.10 sau duyệt**, giới hạn ở nghiên cứu recovery offline. [ROADMAP](ROADMAP.md) yêu cầu thêm W0.11 về coexistence với Mi Fitness trên iPhone. **NO-GO cho triển khai và dẫn đường realtime** khi thiếu bằng chứng tương thích, cài đặt, bảo toàn ghép nối, phục hồi bằng phần mềm và API dữ liệu hợp lệ.
