# W0.14c — Official Album Watchface Dynamic Update Investigation

20/12/2026 · Redmi Watch 5 Active M2351W1 · Global n65agl HyperOS V2.2.111 · iPhone · 320 × 385 · 0 đồng

**NO-GO cho dẫn đường bằng Album trên thiết bị thật.** Chưa tìm thấy giao diện được hỗ trợ để WristNav iOS thay ảnh liên tục. Ngay cả khi có đường truyền, đồng hồ phải tự ẩn chỉ dẫn quá hạn khi iPhone ngừng gửi. Không có bằng chứng Album thực hiện việc đó. Giữ nguyên phạm vi [ảnh nền tĩnh W0.14a](MIFITNESS_ALBUM_WATCHFACE.md).

## Ma trận bằng chứng và quyết định

VERIFIED chỉ áp dụng cho tài liệu chính thức hoặc đoạn mã đã kiểm tra. OBSERVED là kết quả do cộng đồng báo cáo. UNKNOWN là chưa có chứng cứ phù hợp trong nguồn đã rà soát. Các số liệu mô phỏng không nâng mức hỗ trợ thiết bị.

| Phương án | Bằng chứng và giới hạn | Quyết định |
|---|---|---|
| 1. API Mi Fitness | [MiHealthKit](https://dev.mi.com/xiaomihyperos/documentation/detail?pId=2330) và [hướng dẫn tích hợp](https://dev.mi.com/xiaomihyperos/documentation/detail?pId=2332) có dịch vụ dữ liệu sức khỏe được cấp quyền, hướng dẫn phía Android. [Mi Fitness iOS](https://apps.apple.com/vn/app/mi-fitness-xiaomi-wear-lite/id1493500777) hỗ trợ dòng Redmi Watch. UNKNOWN API Album cho bên thứ ba trên iOS. | NO-GO truyền ảnh |
| 2. Shortcuts, App Intents, liên kết | [App Intents](https://developer.apple.com/documentation/appintents/getting-started-with-the-app-intents-framework), [URL scheme](https://developer.apple.com/documentation/xcode/defining-a-custom-url-scheme-for-your-app) và [Universal Links](https://developer.apple.com/documentation/xcode/allowing-apps-and-websites-to-link-to-your-content) cần app đích hỗ trợ. Chưa tìm thấy action thay ảnh, tham số, đường dẫn hay phản hồi hoàn tất do Xiaomi công bố. | NO-GO tự động hóa |
| 3. Chia sẻ ảnh | VERIFIED chọn ảnh thủ công trong [FAQ Việt Nam](https://www.mi.com/vn/support/faq/details/KA-488812/) và [Global](https://www.mi.com/global/support/faq/details/KA-484713/). [Share Extension](https://developer.apple.com/library/archive/documentation/General/Conceptual/ExtensibilityPG/Share.html) là khả năng của iOS. UNKNOWN đích nhận ảnh Album từ Share Sheet, theo dõi tệp đã chọn hoặc tự đồng bộ khi ảnh đổi. | GO ảnh mẫu offline, NO-GO realtime |
| 4. Thay riêng tài nguyên | Có đường xử lý preview và thay cấu hình trên image1. Chưa nối được với thay pixel mặt đang chạy từ iOS, làm mới và TTL. | NO-GO |
| 5. Cài lại toàn bộ | OBSERVED [ProbeWatch](https://github.com/cperales/probewatch/blob/e0f9ef229ca84c3db47eab9c61b09f046383c563/docs/watchface-installers.md) cài mặt thường. [xag](https://github.com/xag/watch-faces/blob/main/redmi-watch-5-active/README.md) mô tả client Android cho mặt cộng đồng. Không có bảo đảm giữ ID, an toàn ghi lặp hoặc cùng phiên iPhone. | NO-GO, không thử |
| 6. Widget nhận từ iPhone | [W0.2](DYNAMIC_WIDGET_RESEARCH.md) có trường hệ thống. Chưa có nguồn tùy chỉnh chính thức gắn với vị trí, tuyến hay hạn sử dụng. | NO-GO, không mượn trường sức khỏe hoặc thời tiết |
| 7. Thông báo WristNav | VERIFIED [FAQ Xiaomi về iOS](https://www.mi.com/global/support/faq/details/KA-484694/) và [quyền thông báo](https://www.mi.com/global/support/faq/details/KA-484864/) mô tả chuyển thông báo trên mẫu máy. UNKNOWN độ trễ, thay thế, xóa hoặc hết hạn thông báo WristNav trên V2.2.111. | GO nghiên cứu tài liệu dự phòng, NO-GO chỉ dẫn thật |

[Apple về chạy nền](https://developer.apple.com/documentation/backgroundtasks/choosing-background-strategies-for-your-app) mô tả các cơ chế theo tác vụ. Quyền chạy nền hoặc nhận thông báo không bảo đảm chu kỳ Album 1, 5 hay 10 giây. Không có căn cứ để giả định sửa ảnh trong Photos làm thay ảnh đã đồng bộ. Không tự động thao tác UI. Không kiểm tra tài khoản hoặc cấu hình iPhone.

## Luồng dữ liệu

```text
Xiaomi mô tả     người dùng chọn mẫu số và ảnh trong Mi Fitness → áp dụng → mặt Album
WristNav mong muốn
  ảnh từ iPhone → [API nhận?] → [đổi tài nguyên?] → [vẽ lại?] → [tự hết hạn?]
                                                       khi mất liên kết ↑
Offline đã chạy
  tuyến giả → NavigationCore → project_route → Canvas → PNG trong RAM
                                               ├─ lịch gửi giả → mô hình trễ và đảo thứ tự
                                               └─ ảnh nguồn cảnh báo / ảnh cuối còn lưu
```

## Firmware và tác động lưu trữ

Đã kiểm lại SHA-256 của OTA và image1 theo [W0.12](BOOTLOOP_RECOVERY_DEEP_INVESTIGATION.md). Địa chỉ mã là offset hex trong image1. Chỉ phân tích tĩnh, không thử lệnh, không lấy khóa.

- **Gói hay ảnh riêng.** [ProbeWatch](https://github.com/cperales/probewatch/blob/e0f9ef229ca84c3db47eab9c61b09f046383c563/docs/watchface-installers.md) phân biệt truyền gói mặt thường với yêu cầu sửa AIShan có metadata ảnh nền và lựa chọn mặt. Mô tả APK 9.8.348i và kết quả cài mặt thường trên 2.2.111 không xác định luồng Album của Mi Fitness iOS. Chưa biết cập nhật lần sau gửi gói, ảnh hay phần thay đổi.
- **Preview và RAM.** Trong nhánh liên quan log photo preview, d8f4c–d8f78 so chỉ mục kế tiếp, cập nhật số byte tích lũy, đưa địa chỉ và chiều dài vào cấu trúc tạm. d8f98–d90c2 có đường gọi callback. Đây là bằng chứng trạng thái tiếp nhận và tham chiếu tạm. Chưa xác định nơi callback lưu ảnh cuối, bộ đệm nguyên khung hay khả năng hiển thị trực tiếp từ RAM.
- **Ghi và đọc lại.** Đường xử lý tải từ 12ef50 có nhánh qua 2a9b1c, kiểm tra đối tượng loại 2 rồi cập nhật trường phụ và tới 192ed0. 192f5e gọi 194d24 → 274a48, có đường ghi dịch vụ FlashDB qua 17bcf8. 192f64 gọi 132774 đọc lại dữ liệu, có nhánh gọi 14ca00 nạp descriptor. Chưa chứng minh đây là ghi pixel Album hoặc mỗi cập nhật tương ứng một lần erase. Cũng chưa chứng minh đường chỉ dùng RAM.
- **Làm mới và ID.** Nạp descriptor hay vào giao diện chỉnh sửa không chứng minh màn hình đã vẽ khung mới. [W0.13](STOCK_WATCHFACE_COMPATIBILITY.md) còn có nhánh tới setter ID qua 101e3c. Chưa có chứng cứ cập nhật tại chỗ luôn giữ nguyên ID, bỏ qua kích hoạt lại hoặc hủy bỏ an toàn khi ngắt truyền. Không suy diễn mỗi ảnh đều đổi ID.
- **Hậu quả P0.** Nếu có chuỗi reset thỏa các cổng W0.12, tồn tại yêu cầu xóa sector chứa bản ghi liên kết cục bộ và đường đặt lại dữ liệu ngày. Chưa chứng minh cập nhật Album gây reset, cũng chưa có cam kết rollback giữ liên kết tài khoản, bond iPhone, sức khỏe, đồng bộ, thông báo và cuộc gọi. Không dựa vào cơ chế này để cứu máy.

## Chạy lại trên máy tính

Dùng Python 3 và g++ C++17 đã có trên PATH của phiên làm việc. Từ gốc repository, trong PowerShell với Edge đã cài tại đường dẫn ví dụ.

```powershell
$env:BROWSER_BIN = "C:\Program Files (x86)\Microsoft\Edge\Application\msedge.exe"
python -I -B watchface/album_map/run.py --check
Start-Process -FilePath (Resolve-Path build/w014c/album-map.html).Path
```

Có thể bỏ `--check` để chỉ tạo HTML tự chứa. [Script](../watchface/album_map/run.py) biên dịch [bộ tạo dữ liệu](../watchface/album_map/trace.cpp) với [Navigation Core](../navigation/navigation_core.cpp) và [Map Projection](../native/map_projection.cpp) hiện có. Chỉ xuất chương trình host và HTML trong build bị Git bỏ qua. [Canvas](../watchface/album_map/template.html) dùng bảng màu, lưới 48 px và phong cách WristNav. Hướng di chuyển lên trên, phần đã đi màu xám, vị trí là mũi tên trắng. ETA hiển thị thời gian còn lại. Tùy chọn chồng giờ mẫu W0.14a minh họa nguy cơ che khoảng cách. Đây là mô phỏng bố cục, chưa biết lớp giờ thật.

Chọn mất GPS, mất kết nối hoặc quá hạn rồi đổi giữa ảnh nguồn và ảnh cuối còn lưu. Mô hình giữ nguyên ảnh trước lỗi nếu không nhận được ảnh thay thế. Không có truyền ảnh, đọc GPS hay thay đổi iOS. Luồng lỗi là kiểm tra riêng, không tính vào bảng hiệu năng.

## Benchmark

**Đo tại máy tính Windows với Edge.** 120 ảnh cho t = 0…119 s ở tốc độ giả 36 km/h, tuyến đầu 1200 m, đổi sang tuyến 600 m ở giây 60. Dữ liệu tiến độ làm tròn xuống theo phần nghìn. Đầu vào tạo mỗi giây, sau đó chọn tập con theo lịch. Có ảnh tại t = 0 trong mọi lịch. Đổi chỉ dẫn tính khi đổi đoạn rẽ hoặc phiên bản tuyến. Đổi tuyến chỉ tính phiên bản. PNG đo theo byte đã giải mã Base64, không có lớp giờ. Mỗi ảnh dẫn đường 12.736–19.738 B. Ảnh mất GPS, mất kết nối và quá hạn lần lượt 10.625, 10.940 và 9.614 B. Font và trình duyệt khác có thể thay đổi kích thước.

**Giả lập.** Mỗi ảnh đến độc lập sau 1,25 s + số byte PNG / 20.000 B/s. Riêng ảnh tạo ở giây 20 trễ thêm 7 s. Không giả định đây là tốc độ Bluetooth. Chưa tính chờ hàng đợi, đóng gói, nén lại, thử lại, đồng bộ hay thời gian kích hoạt. Sắp theo giờ đến, đếm ảnh cũ hơn mốc sinh mới nhất đã nhận. Màn hình thụ động hiển thị ảnh đến cuối. Tại mỗi giây nguyên trong 120 s, đếm một lần nếu tuổi ảnh ≥15 s. Loại thời gian chưa có ảnh. Trung bình độ trễ dùng mọi lần gửi kể cả ảnh đến sau lúc hết tuyến.

| Lịch | Ảnh / 120 s | Tổng B PNG đo | Trễ TB giả lập (s) | Đến sai thứ tự | Mốc quá hạn | Lượt cập nhật/giờ nếu lặp |
|---|---:|---:|---:|---:|---:|---:|
| 1 s | 120 | 1.770.359 | 2,05 | 1 | 0 | 3600 |
| 5 s | 24 | 375.695 | 2,32 | 1 | 0 | 720 |
| 10 s | 12 | 203.113 | 2,68 | 0 | 5 | 360 |
| Đổi chỉ dẫn | 9 | 160.663 | 2,92 | 0 | 30 | 270 |
| Đổi tuyến | 2 | 28.880 | 1,97 | 0 | 92 | 60 |

- Hai lịch nhanh vẫn có ảnh đảo thứ tự. Ở lịch đổi tuyến, 92 mốc gồm giây 15–61 và 75–119. Khi mất kết nối kéo dài, tuổi ảnh có thể tăng vô hạn. Ngay trong hạn, ảnh có thể thuộc một ngã rẽ đã qua.
- Một khung RGB565 chưa nén cần 246.400 B, RGBA8888 cần 492.800 B theo số học. Không coi các số này là RAM thực của firmware. Lượt cập nhật/giờ bằng số ảnh nhân 30 nếu lặp cùng kịch bản. Chỉ khi giả định một ghi logic cho mỗi ảnh thành công thì số ghi logic mới bằng cột cuối. Nếu mỗi ảnh cần k lần ghi, nhân cột đó với k. Số erase vật lý, phân bố hao mòn, pin và nhiệt chưa đo. Lịch dày có thể tăng thời gian radio hoạt động, giải mã, làm mới và ghi. Không đủ dữ liệu suy ra tuổi thọ hoặc phần trăm pin.
- Để so quy mô, nếu cài lại gói kích thước 423.316 B như Light burst do ProbeWatch báo cáo mỗi giây thì 120 lượt tương ứng 50.797.920 B trước overhead. Chỉ là giả định, chưa biết kích thước gói Album và không thực hiện thao tác này.

## Kiểm thử và điều kiện quyết định

C++ kiểm tra dữ liệu được chấp nhận, tuyến cũ, sai thứ tự, hết hạn ở biên 14.999/15.000 ms, GPS, mất kết nối và khôi phục chưa có dữ liệu mới. [Kiểm tra trình duyệt](../watchface/album_map/template.html) xác nhận kích thước, điểm đánh dấu, số ảnh theo năm lịch, đảo thứ tự và tuổi ảnh. Ba ảnh cảnh báo độc lập với khung dẫn đường trước đó. Khi giả lập mất cập nhật, ảnh lưu vẫn trùng từng byte với ảnh chỉ đường cũ. Đây là phản ví dụ an toàn trên mô hình, chưa quan sát hành vi đồng hồ. CI dùng dữ liệu giả, không tải bản đồ hoặc mẫu của Xiaomi.

**GO** kiểm thử offline. **NO-GO** cập nhật Album thật, BIN, ProbeWatch và W1.0. Trước khi xem xét W2.0 cần giao diện được hỗ trợ với Mi Fitness iPhone, xác nhận thay thế đúng phiên bản tuyến và loại bỏ ảnh đến muộn. W2.1 cần bộ đếm độc lập ở phía hiển thị tự ẩn dữ liệu quá hạn ngay cả khi nguồn dừng, cùng bằng chứng phục hồi bảo toàn P0 và phê duyệt riêng. Ưu tiên đối chiếu tài liệu về vòng đời thông báo iOS. Chưa cấp phép thử nghiệm trên thiết bị.
