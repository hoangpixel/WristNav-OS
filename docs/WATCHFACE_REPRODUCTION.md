# W0.1 — Tái lập mặt đồng hồ ảnh phẳng của ProbeWatch

**19/12/2026 · Redmi Watch 5 Active M2351W1 · HyperOS V2.2.111 · 0 đồng**

**GO cho tạo và kiểm tra gói ảnh tĩnh offline. NO-GO cho cài lên đồng hồ hoặc dẫn đường thực tế.** Với cùng hình WristNav, trình đóng gói trong trình duyệt và bộ tạo gói Python của ProbeWatch cho kết quả giống nhau từng byte. Đây là kết quả trên Windows. Chưa có phép đo chạy mặt WristNav trên thiết bị.

![Ảnh giải mã từ gói WristNav DEMO, 320 × 385](../watchface/wristnav-demo.png)

Ảnh dùng dữ liệu cố định. Giờ 08:42, pin 82%, rẽ phải sau 250 m tại Nguyễn Huệ, ETA 08:56 và 3,8 km còn lại đều được vẽ thành điểm ảnh. Chữ **DEMO** nằm trong tài nguyên chính. Sơ đồ phố, sông và tuyến do WristNav vẽ, không dựa vào dữ liệu bản đồ. Không có bộ đếm giờ, nguồn pin, GPS hay kết nối điện thoại.

## Cách chạy trên Windows

1. Mở [watchface/demo.html](../watchface/demo.html) từ bản sao repo bằng Edge, giữ [face.js](../watchface/face.js) cạnh tệp HTML. Trang hoạt động trực tiếp từ ổ đĩa. Không cần máy chủ, cài thêm thư viện hoặc cấp quyền Bluetooth.
2. **Lưu ảnh PNG** xuất ảnh đã quy về bảng màu RGB565. **Xuất gói offline** lưu `wristnav-demo.bin` trên máy tính để kiểm tra. Không đưa gói vào Mi Fitness hay ứng dụng cài mặt.
3. Để tái lập tự động, chạy [verify.py](../watchface/verify.py) tại thư mục gốc dự án bằng Python 3.10+ và Edge. Ví dụ PowerShell dùng Python đã có trên máy phát triển.

```powershell
$python = (Get-ChildItem "$env:LOCALAPPDATA/WristNav-Toolchains/sifli-python" -Recurse -File -Filter python.exe | Select-Object -First 1).FullName
& $python -I -B watchface/verify.py --build
& $python -I -B watchface/verify.py build/w01/wristnav-demo.bin
```

Nếu Python ở vị trí khác, đặt `$python` thành đường dẫn đến trình thông dịch đó. Lệnh đầu khởi chạy Edge headless với hồ sơ tạm, kiểm tra ảnh trước và sau lượng tử hóa, sau đó ghi gói và PNG giải mã vào `build/w01/`. Lệnh sau chỉ đọc gói đã xuất, kiểm tra cấu trúc và dựng lại PNG. Có thể thay đối số đường dẫn bằng tệp tải từ nút xuất. Chế độ đọc tệp không có ảnh nguồn để đối chiếu. Trình kiểm tra chỉ nhận cấu hình đơn ảnh và định danh DEMO này. Các lần chạy ghi lại đầu ra cùng tên trong thư mục build, không tự thay ảnh đã commit.

### Đối chiếu tùy chọn với ProbeWatch

Dùng riêng tệp [src/watchface_bin.py tại e0f9ef2](https://github.com/cperales/probewatch/blob/e0f9ef229ca84c3db47eab9c61b09f046383c563/src/watchface_bin.py) nếu đã có bản upstream cục bộ. Ví dụ dưới đây giả định bản đó ở thư mục bên cạnh repo. Không có bước tải tự động. Công cụ kiểm tra SHA-256 sau chuẩn hóa CRLF thành LF trước khi chạy module trong tiến trình Python riêng với `-I -S -B`. Giá trị chấp nhận là `063eca55c3e9c1c4284f95d79cc4b874734dd080cd2077d19cc10b8c2bf95a03`. Không dùng nguồn khác khi không khớp.

```powershell
& $python -I -B watchface/verify.py --build --probewatch ..\probewatch\src\watchface_bin.py
```

Trong W0.1, module đã rà soát được truyền trong bộ nhớ qua tùy chọn `--probewatch -` (stdin), khớp Git blob `13a5e279af938003b2f5518b7d9cdf3c840d07d3`. Module chỉ dùng thư viện chuẩn. Tùy chọn này chạy mã upstream đã khóa phiên bản. Các cờ Python tách môi trường import, không phải sandbox bảo mật. Bản dựng thông thường chạy độc lập khi không có module.

## Nguồn, giấy phép và phạm vi tái sử dụng

Ghi nhận **cperales và những người đóng góp ProbeWatch**. [Commit f085c19](https://github.com/cperales/probewatch/commit/f085c19e2933db447b4d61bb0154f46947ac4650) bổ sung bộ tạo và đọc mặt. W0.1 đối chiếu cây nguồn [e0f9ef2](https://github.com/cperales/probewatch/tree/e0f9ef229ca84c3db47eab9c61b09f046383c563) và giữ [baseline W0](https://github.com/hoangpixel/WristNav-OS/pull/15) tại `e729730`.

[README](https://github.com/cperales/probewatch/blob/e0f9ef229ca84c3db47eab9c61b09f046383c563/README.md#L161-L173) và SPDX của hai script chỉ định **AGPL-3.0-or-later**. [Giấy phép](https://github.com/cperales/probewatch/blob/e0f9ef229ca84c3db47eab9c61b09f046383c563/LICENSE) mục 2 cho phép chạy bản nguyên gốc. Phạm vi áp dụng với đầu ra phụ thuộc nội dung đầu ra. Khi phân phối lại mã thuộc giấy phép cần giữ thông báo và giấy phép, đánh dấu thay đổi, tuân thủ điều kiện cấp phép và cung cấp mã nguồn tương ứng theo mục 4–6. Mục 13 có nghĩa vụ cung cấp mã nguồn cho người dùng tương tác từ xa với bản sửa đổi qua mạng. W0.1 chỉ gọi bản nguyên gốc cục bộ để đối chiếu. Không đưa mã, đồ họa, tệp mẫu hoặc thư viện từ ProbeWatch vào Git. Không thay đổi giấy phép các phần khác của WristNav.

| Thành phần | Quyết định W0.1 |
|---|---|
| [Builder và inspector](https://github.com/cperales/probewatch/blob/e0f9ef229ca84c3db47eab9c61b09f046383c563/src/watchface_bin.py#L117-L179) cùng [API build](https://github.com/cperales/probewatch/blob/e0f9ef229ca84c3db47eab9c61b09f046383c563/src/watchface_bin.py#L279-L293) | **Dùng trực tiếp làm đối chứng tùy chọn.** Gọi kiểm tra gói JS và tạo lại gói từ các điểm ảnh nguồn bằng API nhận bytes. |
| [Generator upstream](https://github.com/cperales/probewatch/blob/e0f9ef229ca84c3db47eab9c61b09f046383c563/src/generate_fallout_face.py#L223-L296) và [bài kiểm thử](https://github.com/cperales/probewatch/blob/e0f9ef229ca84c3db47eab9c61b09f046383c563/tests/test_watchface_bin.py) | **Tham khảo quy trình** gộp một ảnh toàn màn hình. Không cần Pillow. Không chạy bộ thử gói lỗi hoặc dùng đồ họa upstream. |
| Giao diện, bản vẽ, đóng gói, kiểm tra và PNG | **WristNav tự phát triển.** Canvas vẽ ở tỷ lệ 4× rồi thu về 320 × 385. Trình đóng gói JS dùng định dạng đã công bố. Python kiểm tra riêng và khôi phục PNG từ gói. |
| Truyền tệp, Bluetooth, cài, gỡ và xử lý phiên | **Loại khỏi công cụ.** Không import client, không gửi lệnh, không dùng API thiết bị. Không lặp lại phân tích OTA. |

## Kết quả kiểm thử thực tế

Windows x64, Edge 159.0.4402.55, Python 3.13.18. [Mô tả định dạng của ProbeWatch](https://github.com/cperales/probewatch/blob/e0f9ef229ca84c3db47eab9c61b09f046383c563/docs/watchface-installers.md#L36-L68) là cơ sở đối chiếu. Hai bộ đóng gói dùng cùng bản vẽ và cùng đặc tả. Đây là phép kiểm tra khả năng tương tác, không xác nhận mọi trường của định dạng Xiaomi.

| Phép kiểm | Kết quả |
|---|---|
| Phần đầu | Đạt. 448 byte, nhận dạng định dạng, cờ, phiên bản, kích thước khai báo, vùng đệm, ID `wristnav_demo_w01` và tên `WristNav DEMO` khớp cấu hình. |
| Bảng tài nguyên | Đạt. Đúng 1 mục 16 byte. Tài nguyên ảnh chính bắt đầu tại 464, dài 246.408 byte. Không chồng lấn, không khoảng trống, kết thúc đúng cuối tệp. |
| Ảnh | Đạt. Header ảnh 8 byte, 320 × 385, RGB565 little-endian, 246.400 byte điểm ảnh. Tổng **448 + 16 + 8 + 320 × 385 × 2 = 246.872 byte**. |
| Kiểm tra độc lập bằng Python | Đạt **123.200/123.200** điểm ảnh so với ảnh nguồn sau lượng tử hóa và so với canvas hiển thị. Kiểm tra bằng mắt ảnh đã giải mã gồm dấu tiếng Việt, mũi tên, pin, giờ và nhãn DEMO. |
| ProbeWatch | Inspector không báo lỗi. Builder lấy RGB565 được tính riêng từ ảnh RGBA ban đầu, cho **246.872/246.872 byte** trùng với kết quả JS. |
| Xuất tệp và tái lập | Hai lần dựng tự động cùng hash. Thử hai nút trong Edge headless, bắt dữ liệu tải xuống trước khi lưu. Gói bằng kết quả tự động. System.Drawing kiểm tra **123.200/123.200** điểm ảnh PNG xuất từ trình duyệt khớp PNG giải mã. Không kiểm thử hộp thoại lưu tệp của Windows. |

SHA-256 gói của lần đo là `5c774c82b14669487f08dff2792d623bbf9d69e7632af18a62a4671b0ad4102e`. SHA-256 [PNG đã lưu](../watchface/wristnav-demo.png) là `4b712d3bfe59eaf24d53e82b1132b3958d0bbc980d9e8afe410740b5fe876eae`. Phông hệ thống, cách raster hóa của trình duyệt và bộ nén PNG có thể làm hash khác trên máy khác. Khi đó đối chiếu theo từng điểm ảnh và bộ tạo gói với cùng đầu vào. Gói nhị phân chỉ nằm trong thư mục build cục bộ được Git bỏ qua.

## Thực nghiệm upstream và giới hạn áp dụng

[ProbeWatch ghi nhận trên 2.2.111 ngày 29/11/2026](https://github.com/cperales/probewatch/blob/e0f9ef229ca84c3db47eab9c61b09f046383c563/docs/watchface-installers.md#L51-L68) đã cài mặt Light burst có sẵn (423.316 byte) và mặt Pip-Boy tự tạo (246.872 byte). Kích thước mẫu tự tạo khớp bản phẳng `fallout_flat.bin` trong cây nguồn. Tài liệu không đưa hash gói của phiên thử. Không nâng kết quả sang biến thể nhiều lớp 691.816 byte hoặc mặt WristNav. Chưa đối chiếu vùng firmware và revision của hai máy.

### Chuẩn bị W0.2

| Khả năng | Bằng chứng và câu hỏi cần giải quyết |
|---|---|
| Giờ và ngày | [ProbeWatch](https://github.com/cperales/probewatch/blob/e0f9ef229ca84c3db47eab9c61b09f046383c563/docs/watchface-installers.md#L122-L130) vẫn liệt kê giải mã vùng widget cho giờ và ngày là việc cần làm. Ưu tiên tìm mẫu hợp lệ có trường giờ cập nhật và đặc tả vị trí trước khi đề xuất W0.2. |
| Pin, thời tiết, nhịp tim | [Tên ô dữ liệu](https://github.com/cperales/probewatch/blob/e0f9ef229ca84c3db47eab9c61b09f046383c563/docs/watchface-installers.md#L57-L60) và [FAQ Xiaomi về nhịp tim](https://www.mi.com/global/support/faq/details/KA-491274/) cho thấy có nguồn hệ thống. Chưa xác nhận cách liên kết các ô đó trong mặt tự tạo. |
| Thẻ widget, JS, Lua | [W0](DYNAMIC_WATCHFACE_FEASIBILITY.md) phân biệt thẻ vuốt ngang, ô trên mặt và runtime. Không suy ra API cập nhật từ iPhone từ tên ô trong APK. |
| Chỉ dẫn WristNav | Cần API được hỗ trợ cho dữ liệu ngoài, xác định khi nào phải ẩn chỉ dẫn cũ kể cả khi mất liên lạc, và bằng chứng hoạt động cùng Mi Fitness. Không dùng trường sức khỏe hoặc thời tiết để giả lập dữ liệu tuyến. |

### Cổng nghiệm thu

- **GO** nghiệm thu ảnh và gói tĩnh offline. W0.2 chỉ nên nghiên cứu widget khi có bằng chứng mới từ đặc tả hoặc mẫu được phép dùng. Không tự chuyển phase.
- **NO-GO** cài mặt tự tạo. Xiaomi mô tả [chọn mặt cài sẵn](https://www.mi.com/global/support/faq/details/KA-484708/) và [gỡ mặt tải thêm](https://www.mi.com/global/support/faq/details/KA-484706/) khi máy hoạt động. Cần xác nhận kênh tiếp nhận gói tự tạo hợp lệ, điều kiện xác thực, cách quay về mặc định, xóa sạch mặt và giữ ghép nối, gọi, thông báo, ứng dụng gốc cùng Mi Fitness.
- **NO-GO** nếu chưa có cứu hộ bằng phần mềm khi mặt lỗi làm máy không vào được giao diện. [Một lần gỡ mặt truyền dở của ProbeWatch](https://github.com/cperales/probewatch/blob/e0f9ef229ca84c3db47eab9c61b09f046383c563/docs/watchface-installers.md#L112-L120) chỉ chứng minh xử lý trên máy còn đáp ứng. [Báo cáo reboot cộng đồng](https://github.com/ooflet/Mi-Create/issues/140) chưa xác định bản firmware. Không hủy ghép nối, mở vỏ, can thiệp phần cứng hay thay đổi firmware. Dừng chờ duyệt.
