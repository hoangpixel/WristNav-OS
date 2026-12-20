# W0.14a — Official Mi Fitness Album Watchface

20/12/2026 · Redmi Watch 5 Active M2351W1 · Global HyperOS V2.2.111 · iPhone · 0 đồng

**GO cho thiết kế và xem thử offline.** Xiaomi xác nhận cho phép chọn ảnh nền Album trên dòng máy này. Chưa kiểm tra danh mục Mi Fitness trên iPhone của người dùng, việc áp dụng ảnh hoặc kết quả trên firmware đích. Mọi thử nghiệm trên đồng hồ chờ phê duyệt riêng.

| [Ảnh nền WristNav](assets/wristnav-album.png) | [Mô phỏng có giờ DEMO](assets/wristnav-album-preview.png) |
|---|---|
| ![Ảnh nền núi và mặt trời, vùng trên để trống](assets/wristnav-album.png) | ![Preview giả lập lớp giờ ở giữa](assets/wristnav-album-preview.png) |

Mở [album.html](../watchface/album.html) trực tiếp trong Edge từ bản sao cục bộ. Đổi vị trí giả lập giữa, trái hoặc phải để xem độ thoáng. Liên kết tải chỉ xuất ảnh nền. Tệp preview chứa giờ mẫu cố định, không dùng làm nền. Trang chạy cục bộ, không tải font, không gọi mạng và không giao tiếp với đồng hồ.

## Phạm vi chính thức

- [Xiaomi Việt Nam KA-488812](https://www.mi.com/vn/support/faq/details/KA-488812/) mô tả mục tùy chỉnh trực tuyến trong quản lý mặt đồng hồ của Mi Fitness. Có lựa chọn kiểu giờ số, ảnh nền và vị trí ảnh trước khi áp dụng. [Bản Global KA-484713](https://www.mi.com/global/support/faq/details/KA-484713/) còn liệt kê mục All. Đây là hai bản hướng dẫn của cùng hãng.
- [Mi Fitness trên App Store Việt Nam](https://apps.apple.com/vn/app/mi-fitness-xiaomi-wear-lite/id1493500777) liệt kê Redmi Watch Series. FAQ không khóa phiên bản iOS, phiên bản ứng dụng, vùng tài khoản hoặc V2.2.111. Chưa xác nhận mẫu Album xuất hiện trên đúng iPhone. Không cập nhật, xóa, đồng bộ hoặc áp dụng trong W0.14a.
- Lựa chọn vị trí ảnh chưa chứng minh có thể di chuyển lớp giờ tự do. Chưa có danh sách đầy đủ kiểu số, phông chữ, màu, tọa độ, vùng cắt ảnh, mức nén hay giới hạn định dạng. 320 × 385 là kích thước thiết kế theo màn hình. Chưa xác minh Mi Fitness giữ nguyên pixel PNG.
- [FAQ về tải và gỡ](https://www.mi.com/global/support/faq/details/KA-484706/) và [đổi mặt](https://www.mi.com/global/support/faq/details/KA-484708/) mô tả danh mục và đồng bộ. Trong các nguồn chính thức trên chưa tìm được trình chọn BIN cục bộ, cơ chế chia sẻ tệp BIN cho Mi Fitness iOS hoặc API nhập gói bên ngoài. Giữ trạng thái **chưa xác minh**. Không suy ra quyền nhập BIN từ quyền chọn ảnh.

## Thiết kế và lớp dữ liệu

| Thành phần | Vai trò |
|---|---|
| Ảnh PNG tĩnh | Cảnh núi, mặt trời, phản chiếu, lưới và chữ WristNav. Không có giờ, ngày, pin, tuyến, mũi tên, vị trí hay chỉ dẫn. |
| Giờ hệ thống | Mẫu Album của Xiaomi quản lý kiểu giờ. Ba cách căn và số 10:08 trong preview là giả định của WristNav. |
| Ngày, pin, widget | Chưa xác minh các trường này cho mẫu Album trên iPhone đích. Không vẽ vào nền. |
| Dẫn đường | Ảnh tĩnh không nhận dữ liệu. Chưa có căn cứ cho nguồn tùy chỉnh hoặc cập nhật realtime từ WristNav iOS. |

Tái sử dụng bảng màu INK, GRID, MINT, WHITE và lưới bước 48 px, nét 2 px từ [đồ họa V0.0.3](../watchface/gen2_builder.py). Vẽ lại lưới với độ mờ giảm dần và dùng nét W của [logo dự án](assets/wristnav.svg) không kèm mũi tên. Không dùng ảnh Xiaomi hoặc tài nguyên cộng đồng. Chừa trọn 136 dòng trên màu #081522. Khung bo góc trên HTML chỉ để xem.

## Kiểm tra offline

Render Canvas trong Edge trên Windows. Mở trang với hậu tố `#check` để chạy kiểm tra vùng giờ, alpha, thay đổi lớp và tính lặp lại trong một phiên. Chế độ này xuất dữ liệu PNG vào DOM thay cho giao diện. Đối chiếu độc lập bằng System.Drawing trên bốn PNG. Đã xem trực quan cả bốn ảnh. Các tệp đều 320 × 385, toàn bộ 123.200 pixel mỗi ảnh đục. Không pixel nào ngoài vùng chừa trên thay đổi.

| Giả lập | Vùng khác nền, tính cả hai đầu | Pixel thay đổi |
|---|---|---:|
| Giữa, 74 px | (70,50)–(251,127) | 5175 |
| Trái, 60 px | (28,60)–(178,127) | 3569 |
| Phải, 60 px | (142,60)–(291,127) | 3605 |

Tương phản theo độ chói sRGB giữa màu đặc của chữ và nền khoảng 18,05:1 cho trắng và 14,32:1 cho mint. Chưa đo trên LCD hoặc sau xử lý ảnh của Mi Fitness. Kết quả raster có thể thay đổi theo font và trình duyệt.

| Tệp | Byte | SHA-256 bản đã kiểm tra |
|---|---:|---|
| wristnav-album.png | 29741 | `a83191dc481410e4271c70b2443d97f994947ee5b743c5613870ab8f4f8a7d68` |
| wristnav-album-preview.png | 35707 | `cc503a401a3f127de4f308fefbbb7b2719c8cbb7bb07c0e3da76bafc1d7c4097` |

## Điều kiện mở lại

Ưu tiên đối chiếu ảnh chụp đã che định danh của màn hình tùy chỉnh iOS nếu có sẵn. Cần xác nhận vị trí giờ, phần ảnh giữ lại và cách trở về mặt gốc mà bảo toàn ghép nối, dữ liệu và chức năng. Dừng nếu phải reset, hủy ghép nối, thay đổi firmware hoặc chuyển sang Android.

W0.14b chỉ mở khi có mẫu stock hợp lệ và quyền sử dụng phù hợp cho việc thay tài nguyên. [W0.13](STOCK_WATCHFACE_COMPATIBILITY.md) chưa có mẫu đủ điều kiện. **NO-GO** cho BIN tùy chỉnh, ProbeWatch và W1.0. Rủi ro [phục hồi W0.12](BOOTLOOP_RECOVERY_DEEP_INVESTIGATION.md) chưa được giải quyết.
