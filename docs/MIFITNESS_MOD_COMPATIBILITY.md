# W0.17b — Mi Fitness Mod & EasyFace Compatibility Investigation

20/12/2026 · Redmi Note 9 Pro, Android 12 → Redmi Watch 5 Active M2351W1, Global n65agl HyperOS V2.2.111, profile 3651, 320 × 385 → Mi Fitness chính thức trên iPhone

**NO-GO cho W0.17c, W0.18 và thử thiết bị.** m0tral có kho ứng dụng bên thứ ba cho một số đồng hồ. Watch 5 Active vắng mặt trong bộ chọn ứng dụng công khai đã kiểm tra. Chưa có bằng chứng một ứng dụng WristNav có thể đăng ký, chạy, tồn tại qua lần chuyển về iPhone và nhận tuyến. Việc dùng Android tạm thời cũng không giải quyết các rủi ro ghép nối của [W0.17a](ANDROID_ASSISTED_PHONE_MIGRATION.md).

## Phát hiện mới từ kho ứng dụng

[README EasyFace b3255e1](https://github.com/m0tral/EasyFace/blob/b3255e12246181a6287329221f3bed51411d9ba8/README.md) dẫn tới kênh của m0tral. [Thông báo v1.39 trên nền MiFitness 3.33.6i](https://t.me/s/mi_watch_news?before=220) nhắc RW5 A/L trong hỗ trợ chung. Danh sách ứng dụng bên thứ ba ở cùng thông báo chỉ nêu S1, S2, S1 Pro, S3, Mi Band 8 Pro và RW4. Phiên bản có thêm kho mặt và ghi log gỡ lỗi. [Kênh m0tral](https://t.me/s/mi_watch_news/269) cũng nhắc v1.41. Đây là mốc công bố, chưa xác minh bản mới nhất, chữ ký hay nội dung APK. RW5, RW5 eSIM, Lite và Active phải được kiểm chứng riêng.

[Thông báo về thư viện](https://t.me/s/mi_watch_news/284) dẫn tới [MiFitness Mod 3rd party apps](https://miwatch.de/appView). Biểu mẫu nhận tệp RPK hoặc BIN và có trường model. Khả năng nộp một tệp cho kho không xác nhận loại tệp mà đồng hồ có thể thực thi.

**VERIFIED về danh mục công khai tại thời điểm đọc.** Đã đọc HTML và [JSON dùng cho All Models](https://miwatch.de/appViewData) bằng yêu cầu đọc công khai, không chạy JavaScript của trang, không đăng nhập hoặc tải tệp ứng dụng. Hai trường chọn model (lọc và nộp ứng dụng) cùng có 14 lựa chọn có giá trị. Cả hai ghi Redmi Watch 5 với mã 465 và không liệt kê Redmi Watch 5 Active.

| genId trong JSON | Tên theo bộ chọn | Bản ghi |
|---|---|---:|
| 465 | Redmi Watch 5 | 71 |
| 462 | Mi Watch S4 | 44 |
| 367 | Mi Band 9 Pro | 17 |
| 466 | Mi Band 10 | 13 |
| 565 | Redmi Watch 6 | 12 |
| 562 | Mi Watch S5 | 6 |
| 567 | Mi Band 10 Pro | 3 |
| Tổng | 7 nhóm có dữ liệu | 166 |

Đây là số bản ghi, có thể trùng ứng dụng giữa các nhóm. Không thấy `M2351W1`, `n65agl` hoặc `Redmi Watch 5 Active` trong JSON, không có nhóm 3651. `genId` của kho và `DeviceType` của dự án mặt là hai trường khác nhau. Căn cứ chính là tên model trong cả hai bộ chọn và đối chứng trực tiếp với firmware. Chưa loại trừ bí danh, danh mục riêng hoặc thay đổi phía máy chủ.

Để kiểm tra lại trên bản sao JSON cục bộ, đếm phần tử `apps`, nhóm theo `genId`. SHA-256 của chuỗi UTF-8 ghép các cặp `id|genId` theo thứ tự trả về, ngăn cách bằng LF, không LF cuối là `2e6ede75c501d1b79c54ec79745e83b14db3c00586bc1d45d983464a8ec19ac8`. Đây chỉ là dấu đối chiếu thứ tự và mã bản ghi, không xác nhận tính toàn vẹn APK hay nội dung kho. Không thêm truy cập mạng vào CI.

## Nguồn gốc, quyền sử dụng và rủi ro

| Câu hỏi | Kết luận |
|---|---|
| Có phải bản Xiaomi chính thức? | **VERIFIED** tài liệu của m0tral giới thiệu bản sửa đổi Android qua kênh cộng đồng. [Xiaomi KA-484706](https://www.mi.com/global/support/faq/details/KA-484706/) mô tả quản lý mặt bằng Mi Fitness chính thức. Chưa có xác nhận Xiaomi phát hành hay bảo trợ bản mod. |
| Có chạy được trên Redmi Note 9 Pro? | **UNKNOWN**. Android là nền tảng được nêu. Thiếu bằng chứng về phiên bản Android tối thiểu, ABI, quyền, cài đặt song song và thử nghiệm chính bản mod trên Note 9 Pro Android 12. Không suy từ khả năng chạy ứng dụng gốc. |
| Có thể tin và phân phối APK? | **UNKNOWN**. Chưa xác minh mã nguồn tương ứng, bản dựng tái lập, checksum APK, chuỗi ký, giấy phép sửa đổi hoặc phân phối. GitHub chưa nhận diện license cho ba repo m0tral khảo sát. [ProbeWatch](https://github.com/cperales/probewatch/tree/e0f9ef229ca84c3db47eab9c61b09f046383c563) dùng AGPL-3.0. Giấy phép này và MIT của WristNav không cấp quyền với APK. Chỉ dẫn nguồn, không tái phân phối. |
| An toàn tài khoản | **UNKNOWN**. [Ghi chú mod trước đây](https://t.me/s/mi_watch_news?before=124) đề cập đăng nhập Xiaomi. Chưa kiểm toán nơi xử lý phiên, đường đi dữ liệu sức khỏe, quyền thông báo, log hay cập nhật. [Android](https://developer.android.com/google/play/app-updates) có điều kiện chữ ký khi cập nhật ứng dụng. Không giả định có thể thay thế hoặc quay lại bản gốc nguyên trạng. Không kết luận APK độc hại. |
| Tài nguyên và quyền riêng tư | README mô tả kho online và quy trình xét duyệt nhà sáng tạo có yêu cầu định danh đồng hồ. Không cung cấp định danh, không tham gia kho, không dùng tài nguyên thiếu quyền. Không áp yêu cầu của người đăng mặt cho mọi người xem. |

## Đối chiếu khả năng triển khai

| Đường | Bằng chứng | Giới hạn |
|---|---|---|
| EasyFace → kho mặt → Mi Fitness mod | [Wiki](https://github.com/m0tral/EasyFace/wiki) mô tả tài nguyên, vùng chạm, ImageList và chữ số. [Mẫu m0tral 5af6e14](https://github.com/m0tral/MiWatchLuaWatchfaces/tree/5af6e14ea92830a394c88dc04f76ceef697a6ded/_NonLuaModels/RedmiWatch5_Active) xếp Active vào NON LUA. DOTs và Dash có tổng 39 widget profile 3651 theo [W0.15a](SCRIPTABLE_WATCHFACE_RUNTIME.md). | Tài liệu hướng tới chọn mặt từ kho online. Chưa chứng minh nhập trực tiếp BIN WristNav cục bộ, chạy script hoặc tạo nguồn dữ liệu mới. [MiWatchEmulator f637d22](https://github.com/m0tral/MiWatchEmulator/blob/f637d22a07727e59ffe96aa919b1a9193d23db95/README.md) chưa xác nhận Active 3651. |
| ProbeWatch → mặt thường | [Báo cáo phần cứng 2.2.111](https://github.com/cperales/probewatch/blob/e0f9ef229ca84c3db47eab9c61b09f046383c563/docs/watchface-installers.md) có mẫu tự tạo 246.872 byte, với chuẩn bị, truyền và kích hoạt. | Không phải thử nghiệm bằng APK mod. Chưa xác minh gói động WristNav hoặc giữ nội dung khi quay về iPhone. |
| Gen2 Toolkit → đối chứng offline | [W0.4](GEN2_COMPILER_VALIDATION.md) giữ giới hạn compiler. [Decoder](GEN2_ASSET_DECODER.md) và [encoder](GEN2_IMAGE_ENCODER.md) đối chiếu bảng màu BGRA, chỉ số, Huffman và DEFLATE cho dạng 43 08 20 00. [Validator](GEN2_PACKAGE_VALIDATOR.md) còn WARNING. [Builder](GEN2_PACKAGE_BUILDER.md) và [renderer](GEN2_OFFLINE_RENDERER.md) kiểm tra 29 khung và 115 lần so sánh toàn màn hình. | Codec ảnh không cung cấp vòng lặp thực thi. Mô hình chưa xuất BIN cài đặt. Dữ liệu giờ, pin mô phỏng và bản đồ tĩnh không chứng minh nhận polyline. |
| RPK → cài → mở | [ProbeWatch trên 2.2.111](https://cperales.github.io/probewatch/dynamic-app/) báo đã truyền dữ liệu, yêu cầu cài 20/1 trả status 1, danh sách 20/0 không có ứng dụng và 20/4 im lặng. [Issue 21](https://github.com/cperales/probewatch/issues/21) đặt mục tiêu ứng dụng tương tác. [Phản hồi 19/12](https://github.com/cperales/probewatch/issues/21#issuecomment-7870120404) là đối chứng simulator của WristNav. | [M2.1](QJS_RUNTIME_RESEARCH.md), [M2.2](RPK_INSTALL_HANDLER_RESEARCH.md) và [M2.3](RPK_RUNTIME_REGISTRATION_RESEARCH.md) ghi nhận dấu vết QJS và trạng thái ban đầu của handler. Chưa quan sát đăng ký runtime thành công. [Gadgetbridge](https://gadgetbridge.org/basics/topics/xiaomi-protobuf/) nêu RPK cho họ protobuf với phạm vi tùy model. Không suy từ Band hoặc Watch 5. |

**Điểm nghẽn sau khi rời Android.** [Xiaomi Vela Interconnect](https://iot.mi.com/vela/quickapp/en/features/network/interconnect.html) mô tả kênh giữa ứng dụng đồng hồ và ứng dụng điện thoại đi kèm. [Apple Core Bluetooth](https://developer.apple.com/documentation/corebluetooth/transferring-data-between-bluetooth-low-energy-devices) cần dịch vụ và đặc tính phù hợp ở hai phía. Chưa xác minh ứng dụng đích, SDK đồng hành iOS cho model này hoặc dịch vụ nhận tuyến có quyền sử dụng khi Mi Fitness đang hoạt động. [W0.16a](NATIVE_NAVIGATION_DISCOVERY.md) chỉ xác nhận đường thông báo AutoNavi trong phạm vi khảo sát. Android tạm thời không thể là cầu nối thường trực.

## Ma trận nghiệm thu

VERIFIED chỉ áp dụng cho phạm vi ghi rõ. HYPOTHESIS là suy luận, UNKNOWN là thiếu đối chứng, UNSUPPORTED là chưa đủ căn cứ chấp nhận khả năng đề xuất. Không có thử nghiệm thiết bị mới.

| Khả năng trên Active Global V2.2.111 | Mức | Căn cứ |
|---|---|---|
| Cài mặt Gen2 thường qua mod | HYPOTHESIS | Có mẫu đúng profile và kho mặt. VERIFIED riêng cho mặt thường qua ProbeWatch, chưa có đối chứng APK này. |
| Mặt Lua hoặc QuickJS lập trình | UNSUPPORTED | Mẫu NON LUA. Thiếu loader và vòng đời QJS cho mặt trên đích. |
| Cài RPK | UNSUPPORTED | Từ chối trong thử nghiệm upstream, thiếu model trong danh mục ứng dụng. |
| Thực thi ứng dụng tương tác | UNSUPPORTED | [Hello WristNav](HELLO_WRISTNAV_VELA.md) chỉ VERIFIED trên simulator Vela. |
| Render bản đồ realtime | UNSUPPORTED | Chưa có ứng dụng đang chạy với API vẽ, timer và giới hạn RAM được xác nhận. |
| Nhận dữ liệu từ iPhone | UNKNOWN | Có API tổng quát, chưa có endpoint được hỗ trợ cho cặp này. |
| Nội dung tồn tại khi quay lại iPhone | UNKNOWN | Cần bằng chứng còn trong danh sách, mở, cập nhật và gỡ được bằng đường an toàn. |
| Giữ HyperOS và Mi Fitness | UNKNOWN | Chưa xác minh bond, liên kết tài khoản, đồng bộ, sức khỏe, cuộc gọi và thông báo sau vòng chuyển. |
| An toàn tài khoản và dữ liệu | UNKNOWN | Chưa xác minh APK, quyền, log hoặc luồng đăng nhập. |
| Phục hồi không reset | UNSUPPORTED | [W0.11](PROBEWATCH_MIFITNESS_COEXISTENCE.md), [W0.12](BOOTLOOP_RECOVERY_DEEP_INVESTIGATION.md), [W0.13](STOCK_WATCHFACE_COMPATIBILITY.md) và W0.17a còn rủi ro mất liên kết, lỗi kích hoạt và ghép lại. |

## Điều kiện mở lại

Ưu tiên bằng chứng công khai, đã ẩn danh về bản mod có xuất xứ kiểm chứng được và ca cài, mở, tương tác rồi mở lại ứng dụng trên M2351W1 Global V2.2.111. Cần phân biệt đồng hồ gốc với model khác hoặc firmware đã sửa. Chưa có cơ sở để mở W0.17c/d. W0.18 chỉ được xem xét khi có thêm bằng chứng ứng dụng còn hoạt động sau khi trở lại Mi Fitness chính thức trên iPhone và có đầu mối giao tiếp phù hợp. Mặt Gen2 thông thường không đủ. W2.0 vẫn dự phòng.

Chi phí **0 đồng**. Chỉ đọc tài liệu và metadata công khai, phân tích offline. Không tải APK, chạy compiler, đăng nhập, lấy khóa, truyền gói, đổi bond hoặc sửa iOS, HyperOS và firmware. Mọi thay đổi bond và thử nghiệm thật cần phê duyệt riêng. Dừng tại W0.17b.
