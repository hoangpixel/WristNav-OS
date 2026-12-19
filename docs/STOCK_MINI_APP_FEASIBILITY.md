# M0 — Stock HyperOS Mini App Feasibility Research

**19/12/2026 · Redmi Watch 5 Active M2351W1 · Xiaomi HyperOS V2.2.111 · Chi phí 0 đồng.** Mục tiêu là một ứng dụng WristNav riêng trên hệ điều hành gốc. Mã vùng máy chưa xác minh. `n65agl` là nhánh Global của gói firmware công khai đã đối chiếu. V0.0.6 tại `556ffb8` là baseline firmware được bảo lưu. Công việc firmware thay thế tạm dừng. Báo cáo F4.2 tại `0970f94` và Draft PR #8 ghi thiếu đường triển khai và cứu hộ đã xác minh. [Hồ sơ thiết bị](HARDWARE.md#f41--xác-minh-nhãn-thiết-bị-và-port-tham-chiếu) · [F4.2](DEPLOYMENT_INVESTIGATION.md) · [Draft PR #8](https://github.com/hoangpixel/WristNav-OS/pull/8).

**GO cho Hello WristNav trong simulator Vela sau khi được duyệt. NO-GO cho cài, chạy và gửi dữ liệu tới app riêng trên M2351W1 V2.2.111.** Đây là nghiên cứu tài liệu. M0 chưa cài SDK mới, chạy simulator Vela hoặc thực hiện phép thử trên thiết bị.

## Kế thừa WristNav

Đã đọc `WristNav/docs/REDMI_WATCH_RESEARCH.md` ở workspace iOS. Phase 5.1 ghi GATT Discovery lặp lại trên đúng model/2.2.111 với 5 service và 13 characteristic. iPhone tìm thấy dịch vụ Xiaomi FDAB và đồng hồ vẫn nhận thông báo sau discovery. Các lần thử chỉ xác minh metadata và đường thông báo hiện có. Chưa có phép thử đọc/ghi payload hay endpoint của app riêng. Giữ các kết quả này làm mốc, không lặp discovery trong M0. [Hồ sơ WristNav](https://github.com/hoangpixel/WristNav/blob/a03d2b43f73b1e9b495ef4e07cfa8898ef8c3b6c/docs/REDMI_WATCH_RESEARCH.md).

## QJS Dynamic App và Vela Quick App

| Hạng mục | QJS/Lua trên stock 2.2.111 | Xiaomi Vela Quick App |
|---|---|---|
| Runtime và nguồn | ProbeWatch ghi chuỗi thư mục `qjs_app`, `qjs_wf`, `qjs_aod`, GUI framework và hàm chạy/tạo trang trong phân tích tĩnh. Tên `jsApplication`/`luaApplication` và slot trong tài nguyên cho thấy bề mặt liên quan app hoặc mặt đồng hồ. Chưa xác minh Lua thực thi được bằng app do bên thứ ba cung cấp. | Framework Xiaomi Vela cho ứng dụng JavaScript trên thiết bị được hỗ trợ. Xiaomi cung cấp AIoT-IDE và simulator chính thức. |
| Cấu trúc, manifest và entry | Issue #20 ghi bảng `user_app_list` với trường `id`, `name`, `icon`, `entry`, cùng hậu tố tài nguyên. Đây là đầu mối về danh mục launcher. Chưa rõ schema gói, hợp đồng entry, kiểu chương trình được phép hay cách launcher đăng ký app. | `src/manifest.json` khai báo package, phiên bản, feature và route. `router.entry` chỉ trang đầu. `app.ux` cung cấp logic chung và các trang `.ux` chứa template, CSS và JavaScript. AIoT-IDE đóng gói thành RPK. |
| Đồ họa và cảm ứng | LVGL/LVSF và GUI framework là dấu hiệu từ firmware. Chưa có API JavaScript/Lua public cho vẽ, nhận tap/swipe hoặc điều hướng. Các mục đồ họa và đầu vào trong issue #21 là mục tiêu kiểm thử đang mở. | UI khai báo bằng component, ví dụ text, image và container. Có sự kiện click và touch theo tài liệu component. Phạm vi tùy component và thiết bị. |
| Lifecycle | Chưa xác minh callback khởi tạo, ẩn/hiện, đóng hoặc chạy nền của app QJS bên thứ ba. | Lifecycle app và trang có hook tạo/khởi tạo, hiện, ẩn, hủy và xử lý quay lại ở cấp trang. |
| Cài đặt và gỡ | Chưa xác minh loader hoặc cơ chế cài/gỡ được Xiaomi hỗ trợ. Symbol quản lý/xóa file chỉ cho biết dấu vết triển khai. #20 và #21 vẫn mở, chưa có báo cáo app riêng được nghiệm thu. | Tài liệu có đóng gói, bản release ký và phát hành qua phối hợp Xiaomi. FAQ nói đến luồng debug Mi Fitness cho đối tác. Tài liệu debug thiết bị thật hiện nêu Watch S4, đòi quyền đối tác và phiên bản debug tương ứng. |

Nguồn cho cột QJS. [ProbeWatch #20](https://github.com/cperales/probewatch/issues/20) · [ProbeWatch #21](https://github.com/cperales/probewatch/issues/21) · [Dấu vết installer theo firmware và APK](https://cperales.github.io/probewatch/watchface-installers/#dynamic-app-qjs-fw-22111).

Nguồn cho cột Vela. [Cấu trúc AIoT-IDE](https://iot.mi.com/vela/quickapp/en/tools/) · [Manifest](https://iot.mi.com/vela/quickapp/en/guide/framework/manifest.html) · [Sự kiện](https://iot.mi.com/vela/quickapp/en/components/general/events.html) · [Lifecycle](https://iot.mi.com/vela/quickapp/en/guide/framework/script/lifecycle.html) · [Debug thiết bị](https://iot.mi.com/vela/quickapp/en/tools/devicedebug/start.html) · [Phát hành](https://iot.mi.com/vela/quickapp/en/guide/publish/).

**Hỗ trợ M2351W1 Global chưa xác minh.** Bảng wearable Vela liệt kê **REDMI Watch 5** 432 × 514. Model đích là **REDMI Watch 5 Active** 320 × 385 và chưa xuất hiện trong danh sách đã tra. FAQ riêng của Xiaomi cho 5 Active xác nhận ghép Mi Fitness, thông báo và các chức năng sản phẩm. Chưa thấy hãng công bố mục phân phối/debug app riêng hoặc SDK cho M2351W1 Global/V2.2.111. Phân tích APK Mi Fitness 9.8.348i cho thấy luồng RPK trong mã ứng dụng điện thoại, nhưng ProbeWatch chưa gắn được handler và điều kiện chấp nhận tương ứng trên chiếc 2.2.111. Cài mặt đồng hồ từng được báo cáo trên 2.2.111, với loại tài nguyên riêng. Các bằng chứng đó chưa nối schema QJS với RPK hoặc xác nhận hai runtime tương thích. [Danh sách màn hình Vela](https://iot.mi.com/vela/quickapp/en/guide/multi-screens/) · [FAQ riêng 5 Active](https://www.mi.com/my/support/faq/details/KA-483511/) · [ProbeWatch phân tầng installer](https://cperales.github.io/probewatch/watchface-installers/).

## Giao tiếp với iPhone và Android

- **iPhone.** Vela công bố `system.interconnect` để app đồng hồ gửi/nhận dữ liệu qua app điện thoại trên nền hỗ trợ. Hướng dẫn công khai mô tả Android companion và yêu cầu package/chữ ký khớp. Chưa tìm thấy SDK iOS của Xiaomi áp dụng cho M2351W1, giao thức External Accessory được OEM công bố hoặc endpoint GATT được ủy quyền cho app riêng. CoreBluetooth hỗ trợ GATT trên BLE và BR/EDR phù hợp. Metadata FDAB không mở được socket Classic SPP qua CoreBluetooth hoặc cấp quyền vào phiên Mi Fitness. Giữ thông báo iOS đang hoạt động làm mốc. [Vela Interconnect](https://iot.mi.com/vela/quickapp/en/features/network/interconnect.html) · [Core Bluetooth](https://developer.apple.com/documentation/corebluetooth) · [External Accessory](https://developer.apple.com/documentation/externalaccessory/).
- **Android dự phòng.** Redmi Note 9 Pro/Android 12 phù hợp để đánh giá companion chính thức của Vela nếu Xiaomi xác nhận model, firmware, quyền debug và quy trình giữ ghép nối. Android có API RFCOMM. Gadgetbridge ghi hỗ trợ một phần chức năng đồng hồ và ProbeWatch có phiên nghiên cứu với SPP trên 2.2.111. Hai nguồn chưa chứng minh kênh đến mini app hoặc khả năng đồng tồn tại với Mi Fitness trên máy chính. M0 giữ Android ngoài bài thử phần cứng. [Android BluetoothSocket](https://developer.android.com/reference/android/bluetooth/BluetoothSocket) · [Gadgetbridge](https://gadgetbridge.org/gadgets/wearables/xiaomi/#redmi-watch-5-active) · [ProbeWatch](https://cperales.github.io/probewatch/device/).

## Ma trận bằng chứng trên M2351W1 V2.2.111

| Khả năng | Bằng chứng hiện có | Quyết định và điều kiện mở lại |
|---|---|---|
| Cài app | QJS và launcher có dấu vết tĩnh. Luồng RPK nằm trong APK chung. | **NO-GO.** Cần Xiaomi xác nhận SDK/định dạng và đường cài được hỗ trợ cho đúng model, vùng, firmware. |
| Chạy app | Mục tiêu của #21 còn mở. Chưa có launcher entry và demo app bên thứ ba đã chạy độc lập. | **NO-GO thiết bị.** Cần mẫu đã xác minh có icon riêng, mở được sau khi thoát và ghi nhận đúng runtime. |
| Tương tác | API LVGL nội bộ và cảm ứng stock là dấu hiệu nền tảng. Vela có API công khai cho simulator. | **GO lập kế hoạch mô phỏng. NO-GO thiết bị.** Chấp nhận khi app nhận tap, cập nhật UI và quay lại ổn định qua API được hỗ trợ. |
| Nhận dữ liệu | iPhone đạt metadata/thông báo. Android có tài liệu Interconnect trên Vela và tham chiếu SPP ngoài SDK Xiaomi. | **NO-GO gửi dữ liệu thật.** Cần endpoint, danh tính companion được ủy quyền, giới hạn payload/tần suất và cách giữ đồng thời Mi Fitness. |
| Gỡ app | Có symbol quản lý file ở stock và chức năng gỡ trên hệ Vela được hỗ trợ. Chưa có bằng chứng áp dụng cho M2351W1. | **NO-GO.** Cần quy trình gỡ chính thức và xác nhận icon/app biến mất, Mi Fitness vẫn đồng bộ và thông báo còn hoạt động. |

## Hello WristNav sau khi duyệt

1. **Bài thử đầu tiên, Windows và 0 đồng.** Dùng template Watch và simulator của AIoT-IDE chính thức, ghi phiên bản IDE/SDK/image. Một màn hình `Hello WristNav`, một nút đổi chỉ dẫn mẫu, kiểm tra hiển thị khung 320 × 385, tap, quay lại và mở lại. Dùng dữ liệu tổng hợp cục bộ. Đạt khi IDE build/preview thành công, UI không tràn, tương tác và lifecycle lặp lại được. Mẫu này kiểm tra khả năng phát triển trên Vela. [Quick Start AIoT-IDE](https://iot.mi.com/vela/quickapp/en/guide/start/use-ide.html) · [Quản lý simulator](https://iot.mi.com/vela/quickapp/en/tools/emulator/create-emulator.html).
2. **Cổng trước khi thử đồng hồ.** Xin Xiaomi xác nhận có chương trình app bên thứ ba cho **M2351W1 Global/V2.2.111**, runtime và phiên bản API, mẫu cài/gỡ được hỗ trợ, và SDK companion dành cho iOS hoặc Android có thể giữ ghép nối hiện tại. Chỉ trình duyệt bài thử phần cứng sau khi có tài liệu và gói xác minh đúng target.
3. Nếu không có xác nhận hỗ trợ từ Xiaomi, tạm dừng nhánh cài app trên M2351W1. Giữ kết quả simulator ở mức proof-of-concept và tiếp tục sử dụng thông báo WristNav hiện có.

M0 không thay đổi mã WristNav iOS, firmware hoặc baseline WristNav OS V0.0.6.
