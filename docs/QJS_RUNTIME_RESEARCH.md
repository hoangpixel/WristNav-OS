# M2.1 — Stock HyperOS QJS Runtime Research

**19/12/2026 · Redmi Watch 5 Active M2351W1 · Xiaomi HyperOS V2.2.111 · Chi phí 0 đồng.**

**GO cho phân tích offline. NO-GO cho PoC đóng gói QJS, cài QJS/RPK và truyền dữ liệu tới app riêng trên đồng hồ.** M2.1 xác nhận độc lập các dấu vết quản lý ứng dụng và GUI trên gói OTA stock. Chưa xác định được hợp đồng giữa app bên thứ ba và loader stock. Khả năng dùng chung JavaScript engine vẫn bỏ ngỏ. Khả năng dùng chung loader, gói hoặc API chưa có bằng chứng.

## Baseline

Đã kiểm tra cả ba PR còn mở ở dạng draft, với head lần lượt là `0970f94` (F4.2), `7c2d751` (M0) và `f2619f0` (M1). Nhánh M2.1 dựa trên head M1. Firmware tham chiếu V0.0.6 tại `556ffb8` vẫn nằm trong lịch sử. Kết quả chạy của Hello WristNav thuộc emulator Vela 320 × 385 đã ghi ở M1. Người dùng đã gửi câu hỏi đến Xiaomi Vela Developer Team. [PR #8](https://github.com/hoangpixel/WristNav-OS/pull/8) · [PR #9](https://github.com/hoangpixel/WristNav-OS/pull/9) · [PR #10](https://github.com/hoangpixel/WristNav-OS/pull/10) · [Kết quả M1](HELLO_WRISTNAV_VELA.md)

## Nguồn và xác minh mẫu trước khi phân tích

| Trường | Kết quả |
|---|---|
| Nguồn tải | Liên kết của mục Global `n65agl` / `2.2.111` dẫn tới CDN Xiaomi `sg-res-abroad-cdn.home.mi.com`. Tải trực tiếp từ CDN qua HTTPS, HTTP 200. |
| Tệp trên CDN | `3b86d2fa0b2572e42bd09b4bfd2da6eb_upd_lchz.watch.n65agl.bin`. |
| Dung lượng thực tế | **3.452.039 byte**, khớp metadata tải và mẫu ProbeWatch. |
| MD5 đo tại máy | `3b86d2fa0b2572e42bd09b4bfd2da6eb`, khớp danh mục và ProbeWatch. |
| SHA-256 đo tại máy | `c3aa723aed0987faec8d568aa25226c35ff2c8e0370b6c9c367b824307e6358e`. |

Phiên bản được đối chiếu qua metadata bản phát hành, tên tệp, kích thước và checksum. Sau giải nén, ảnh thứ hai có chuỗi ASCII `M2351W1` và `n65agl`, củng cố nhận dạng model và nhánh. Chuỗi ASCII chính xác `2.2.111` không xuất hiện trong hai ảnh. SHA-256 ghi nhận mẫu đã tải, còn MD5 dùng để đối chiếu với mẫu công khai. Mã vùng trên đồng hồ người dùng vẫn chưa xác minh. Kho Git chỉ lưu kết quả và dấu vân tay của tệp. [Danh mục bản Global](https://xmfirmwareupdater.com/wearables/redmi-watch-5-active/n65agl/2.2.111/) · [Nguồn mẫu ProbeWatch](https://cperales.github.io/probewatch/firmware/#provenance)

## Phân tích offline thực tế

Dùng Node.js 24.20.0 và `node:zlib` để đọc gói trong bộ nhớ. Đối chiếu ba phần với cấu trúc do ProbeWatch công bố: header **168 byte**, `image0` **190.232 byte**, và phần nén `image1` **3.261.639 byte**. Giải nén raw DEFLATE thành **545 khối**, tổng **5.578.752 byte**, khối cuối **8.192 byte**. Bộ đọc kiểm tra kích thước đầu ra từng khối, tổng đầu ra và vị trí cuối tệp. Ảnh giải nén chỉ dùng để đếm chuỗi ASCII nguyên văn, phân biệt hoa thường, gồm cả các lần xuất hiện như tiền tố. Phép thử này xác minh chuỗi hiện diện trong mẫu, chưa xác định call graph, giao diện công khai hoặc hành vi khi chạy. [Bố cục OTA upstream](https://cperales.github.io/probewatch/firmware/#the-package-is-two-images)

| Dấu vết | Gói thô | `image0` | `image1` sau giải nén |
|---|---:|---:|---:|
| `M2351W1` / `n65agl` | 0 / 0 | 0 / 0 | 4 / 2 |
| `qjs_app` / `qjs_wf` / `qjs_aod` | 0 / 0 / 0 | 0 / 0 / 0 | 1 / 1 / 1 |
| `jsApplication` / `luaApplication` | 0 / 0 | 0 / 0 | 1 / 1 |
| `gui_app_fwk` / `gui_app_run` / `gui_app_create_page` | 0 / 0 / 0 | 0 / 0 / 0 | 2 / 3 / 3 |
| `user_app_list` / `id\tname\ticon\tentry` (tab thật) | 0 / 0 | 0 / 0 | 1 / 1 |
| `_tn.bin` / `_res.so` | 0 / 0 | 0 / 0 | 1 / 1 |
| `app_fat_manager_remove_js_file` / `app_fat_manager_clear_dyn_file` | 0 / 0 | 0 / 0 | 2 / 1 |
| `lvsf` / `lv_timer` / `lv_indev` | 27 / 0 / 0 | 27 / 0 / 0 | 119 / 1 / 6 |

Các chuỗi được kiểm tra thêm gồm `QuickJS`, `quickjs`, `JS_NewRuntime`, `JS_Eval`, `luaL_newstate`, `lua_pcall`, `setTimeout`, `setInterval`, `onCreate`, `onShow`, `onHide`, `onDestroy`, `manifest.json`, `manifest-watch.json`, `router.entry`, `system.interconnect`, `aiotjs` và `vapp`. Kết quả **0 lần** cho từng chuỗi ở cả hai ảnh. Một symbol có thể bị lược bỏ, biểu diễn khác hoặc nằm ở vùng ngoài OTA. Hai issue ProbeWatch vẫn mở. Issue #20 chưa đặc tả package và API. Issue #21 đặt mục tiêu chạy app tương tác và chưa ghi nhận phép thử đạt. [ProbeWatch #20](https://github.com/cperales/probewatch/issues/20) · [ProbeWatch #21](https://github.com/cperales/probewatch/issues/21)

## QJS Dynamic App và Vela Quick App

Đối chứng mới là runtime QuickApp do dự án **openvela** công bố tại `58af216`. Tài liệu upstream xác nhận QuickJS là engine mặc định và LVGL là thư viện giao diện của implementation này. QuickApp container cung cấp thêm loader RPK, định tuyến, lifecycle và lớp API native. Vì vậy, ngay cả khi firmware stock dùng QuickJS, vẫn cần bằng chứng riêng cho phiên bản engine, loader, manifest và bindings tương thích. Dấu vết QJS/LVSF trong OTA của Watch 5 Active chưa xác lập những phần đó. [Runtime QuickApp của openvela](https://github.com/open-vela/frameworks_runtimes_quickapp/tree/58af216ec93b13f572aacb3e41b8e39a130056bf) · [Manifest Vela](https://iot.mi.com/vela/quickapp/en/guide/framework/manifest.html)

Đọc lại RPK debug của M1 ở chế độ chỉ đọc xác nhận cả `manifest.json`, `manifest-watch.json`, `app.js`, trang `pages/index/index.js` và ba tài nguyên PNG. Manifest khai báo Watch, phiên bản `0.0.1` và `router.entry` là `pages/index`. Bên stock chỉ quan sát được chuỗi danh mục và các hậu tố tài nguyên. Bốn cột của danh mục chưa cung cấp schema manifest, quy tắc đóng gói hoặc kiểu entry. ProbeWatch ghi nhận tính năng RPK ở APK Mi Fitness 9.8.348i. Đó là bằng chứng phía điện thoại, chưa liên kết được với kênh cài/gỡ được hỗ trợ trên M2351W1. Quy trình cài mặt đồng hồ có mục tiêu và định dạng khác. [RPK M1](HELLO_WRISTNAV_VELA.md#rpk-và-bằng-chứng-qjs) · [Đối chiếu ứng dụng và mặt đồng hồ của ProbeWatch](https://cperales.github.io/probewatch/watchface-installers/#dynamic-app-qjs-fw-22111)

## Ma trận bằng chứng

| Khả năng trên M2351W1 V2.2.111 | Mức bằng chứng | Điều kiện còn thiếu |
|---|---|---|
| Runtime QJS và Lua | **Tĩnh, kiểm tra trực tiếp.** Tên thư mục QJS và nhãn tài nguyên JavaScript/Lua xuất hiện trong ảnh. | Phiên bản/ABI của engine, app mẫu đang chạy và tài liệu Lua. |
| UI và cảm ứng | **Tĩnh, kiểm tra trực tiếp.** Có cụm GUI và tên ở lớp input LVGL. Vela M1 đã xác minh giao diện/cảm ứng trên emulator. | Binding stock được phép gọi để vẽ và nhận chạm, cùng ví dụ trên đúng runtime. |
| Timer và vòng đời | **Tĩnh, kiểm tra trực tiếp.** Có tiền tố timer native và tên liên quan tạo/chạy trang. Vela công bố timer gắn với trang và các hook app/trang. | Quy ước timer, cách hủy và hành vi khi app mất tiêu điểm hoặc bị đóng trên stock. [Lifecycle Vela](https://iot.mi.com/vela/quickapp/en/guide/framework/script/lifecycle.html) |
| Manifest, tài nguyên, entry | **Tĩnh, kiểm tra trực tiếp.** Có tên danh mục, tên cột và hậu tố tài nguyên. | Gói mẫu do hãng cho phép hoặc đặc tả loader kèm schema, tài nguyên và kiểu entry. |
| Cài, mở và gỡ | **Tĩnh.** Tên chạy/tạo trang và dọn tệp cho thấy có quản lý vòng đời nội bộ. Chưa có thử app bên thứ ba trên đích. | Kênh cài/gỡ được Xiaomi hỗ trợ, app mẫu được phép, cách xác nhận mở và gỡ trên cùng model/firmware. |
| Nhận dữ liệu dẫn đường từ iPhone | **Tài liệu upstream và mốc M0.** iOS có Core Bluetooth. Quan sát GATT và nhận thông báo từ M0 chưa xác nhận endpoint app. Vela công bố `system.interconnect` cho app Android đi kèm với yêu cầu định danh ứng dụng phù hợp. | SDK iOS hoặc dịch vụ BLE được hãng công bố cho app đích, quyền cần thiết và cách chạy song song với Mi Fitness. Android chỉ là phương án riêng nếu Xiaomi xác nhận đúng target. [Core Bluetooth](https://developer.apple.com/documentation/corebluetooth/transferring-data-between-bluetooth-low-energy-devices) · [Vela Interconnect](https://iot.mi.com/vela/quickapp/en/features/network/interconnect.html) · [Mốc M0](STOCK_MINI_APP_FEASIBILITY.md) |

## Phép thử tiếp theo

**Chờ phản hồi cho email đã gửi.** Chỉ mở lại nhánh PoC khi có tài liệu hoặc ví dụ được Xiaomi cho phép và gắn rõ với M2351W1 Global/V2.2.111. Nếu có SDK hoặc simulator phù hợp, chạy offline một màn hình có bộ đếm chạm và một timer. Tiêu chí đạt là loader nhận manifest và entry theo tài liệu, app hiển thị, chạm đổi bộ đếm, timer dừng khi thoát và mở lại cho trạng thái ban đầu. Bài thử offline dự kiến **0 đồng** nếu công cụ hãng cung cấp miễn phí. Nếu phản hồi chưa xác nhận model hoặc chưa có gói mẫu/SDK, giữ NO-GO và tạm dừng thay vì tạo gói dựa trên phỏng đoán. Bài thử trên đồng hồ và phép thử companion chỉ đề xuất sau khi người dùng duyệt riêng và có kênh hợp lệ.
