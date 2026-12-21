# Danh mục bằng chứng

## M2.4 — Đối chứng RPK ngày 21/12/2026

[Báo cáo, ma trận SHA-256 và kiểm thử](../docs/RPK_FIRMWARE_COMPARISON.md). Ghi công ComfortableUnhappy69 trên [r/embedded](https://www.reddit.com/r/embedded/comments/1yp8gej/im_building_an_opensource_lvgl_navigation_ui_for/) đã đề xuất so sánh firmware và xem xét phản hồi bất đồng bộ.

- **Tĩnh.** [Danh mục OTA](https://xmfirmwareupdater.com/wearables/redmi-watch-5-active/) có Global n65agl 2.2.111 và Global India n65ain 3.3.121. Hai bảng có cùng 11/24 chỉ số trả 0 ngay, gồm slot 20. Callback chung ở ô riêng. Giá trị runtime UNKNOWN. Chưa có mẫu n65agl thứ hai để so sánh theo thời gian.
- **Thiết bị upstream.** [ProbeWatch](https://github.com/cperales/probewatch/blob/e0f9ef229ca84c3db47eab9c61b09f046383c563/docs/dynamic-app.md) báo 20/4 im lặng. Chưa có ghi chép đủ phân biệt không nhận lệnh đã giải mã với không tìm thấy phản hồi khớp.
- **Mô hình.** 7 ca tổng hợp minh họa giới hạn bộ lọc và thời điểm quét inbox. Không xác nhận nguyên nhân thật. Đã nghiệm thu nghiên cứu offline M2.4. Các phase sau mới ở mức đề xuất. W1.0 và triển khai thiết bị NO-GO.

## RESEARCH PAUSED — W0.19a

[PR #40](https://github.com/hoangpixel/WristNav-OS/pull/40) đã hợp nhất [nghiên cứu W0.19a](../docs/GEN2_DYNAMIC_DATA_SOURCE.md) tại [b0998f1](https://github.com/hoangpixel/WristNav-OS/commit/b0998f13d05888854cc7ab532dc1025a0508fa88). [CI trên main](https://github.com/hoangpixel/WristNav-OS/actions/runs/50575274784) xác nhận các kiểm thử offline. Chưa xác minh triển khai trên đồng hồ thật.

Các kết luận và đề xuất dưới đây được lưu theo thời điểm nghiên cứu. [Lộ trình và điều kiện mở lại](../docs/ROADMAP.md) quyết định phạm vi hiện hành. W0.19b–d đóng băng, W1.0 NO-GO và W2.0 chỉ là dự phòng.

## W0.19a — Nguồn dữ liệu động Gen2

- 20/12/2026 · M2351W1 Global V2.2.111 · [Truy vết và kiểm tra tái lập](../docs/GEN2_DYNAMIC_DATA_SOURCE.md). [Mi Create d7aa9e6](https://github.com/ooflet/Mi-Create/blob/d7aa9e682d43a2454363dbaaba809125901f7b06/src/data/sources.json#L4594-L4835) có 40 mục. Năm mẫu có 19 mã đối chứng. Ba BIN có 82 bản ghi nhóm 7 với 16 mã. 57/57 danh sách có ngưỡng tăng và số lượng khớp khung nhóm 3, tổng 1.385 lượt ngưỡng.
- **VERIFIED tĩnh** trên image1. 131d58 gắn ID, 133048 đặt callback f3860, 200a00 duyệt tác vụ, 1e9210 xử lý ảnh và 176308 chọn nguồn đã có. **UNKNOWN** về thay bitmap trong RAM từ điện thoại. Không thấy API trường tùy chỉnh hay TTL phía đồng hồ. NO-GO W0.19b–d. Đề xuất W2.0 offline sau nghiệm thu. 0 đồng.

## W0.17b — Mi Fitness Mod và EasyFace

- 20/12/2026 · [Báo cáo và ma trận](../docs/MIFITNESS_MOD_COMPATIBILITY.md) · **VERIFIED về tài liệu và metadata**. [m0tral v1.39](https://t.me/s/mi_watch_news?before=220) nêu RW5 A/L trong hỗ trợ chung. [Thư viện ứng dụng](https://miwatch.de/appView) có 14 lựa chọn model trong mỗi bộ chọn. [All Models](https://miwatch.de/appViewData) trả 166 bản ghi thuộc 7 nhóm, 71 thuộc Redmi Watch 5 (465). Không thấy Watch 5 Active. Không đồng nhất genId của kho với DeviceType 3651.
- [EasyFace](https://github.com/m0tral/EasyFace/blob/b3255e12246181a6287329221f3bed51411d9ba8/README.md) mô tả kho mặt. [ProbeWatch](https://cperales.github.io/probewatch/dynamic-app/) ghi nhận từ chối cài RPK trên 2.2.111. [Issue 21](https://github.com/cperales/probewatch/issues/21) chưa chứng minh chạy ứng dụng trên đích. APK, bảo toàn nội dung và giao tiếp iOS còn UNKNOWN. NO-GO W0.17c và W0.18. Không tải APK hoặc thử thiết bị. 0 đồng.

## W0.17a — Chuyển điện thoại chính thức và trở lại iPhone

- 20/12/2026 · M2351W1 Global n65agl V2.2.111 · [Báo cáo, ma trận hai chiều và kiểm tra tĩnh](../docs/ANDROID_ASSISTED_PHONE_MIGRATION.md). **VERIFIED theo model** qua [Xiaomi VN](https://www.mi.com/vn/support/faq/details/KA-488153/) và [Malaysia](https://www.mi.com/my/support/faq/details/KA-484673/). Chuyển cùng tài khoản có cam kết giữ dữ liệu cá nhân. [Unpair trong Mi Fitness](https://www.mi.com/global/support/faq/details/KA-484663/) đặt lại đồng hồ và xóa dữ liệu.
- **VERIFIED tĩnh** trên image1. Hai phía có cùng mã sự kiện nội bộ 0xc007. TBH 94aac mục 6 đến 94ea0 → 2fe54, ghi lại cấu trúc liên kết và gọi 178b4c dọn ba vị trí BLE, yêu cầu lưu qua 1845fc. **HYPOTHESIS** mất hiệu lực bond cũ khi chuyển. Chưa xác nhận phân phối sự kiện lúc chạy, kết quả ghi, khóa ứng dụng hoặc bond cuộc gọi.
- [FAQ Xiaomi, xử lý sự cố 32–34](https://www.mi.com/my/support/faq/details/KA-483511/) phân biệt BT/BLE trên iOS, nêu reset cho một lỗi chuyển máy và quên thiết bị cho một lỗi nối lại. **UNKNOWN** về sức khỏe chưa đồng bộ, cấu hình, mặt và ứng dụng sau hai lượt. **UNSUPPORTED** cho bảo đảm phục hồi nguyên trạng. Android được ưu tiên trước W2.0. NO-GO thử thật, kể cả chuyển máy. Chưa mở W0.17b/c/d. 0 đồng.

## W0.16a — Native HyperOS Navigation Discovery

- 20/12/2026 · M2351W1 Global n65agl V2.2.111 · [Luồng khởi tạo, ma trận A–D và phép kiểm tra Python](../docs/NATIVE_NAVIGATION_DISCOVERY.md). **VERIFIED tĩnh** trên image1 đã khóa SHA-256. Hai bảng 28 byte/mục tại 49a568 và 49ac14 đều có 61 ID. Cùng cặp tên và entry, khác word +4 ở 30 mục. Không có `amap` hoặc `navigation`. Có ba đích đối chứng từ cùng TBH. Chưa quan sát runtime.
- **VERIFIED tĩnh** · Hai tên gói AutoNavi cùng cho loại thông báo 47 tại 15f210. [Gadgetbridge](https://gadgetbridge.org/basics/features/navigation/) mô tả thông báo có icon cho Xiaomi protobuf. [Xiaomi](https://www.mi.com/my/support/faq/details/KA-484796/) xác nhận định vị tập luyện qua điện thoại. [ProbeWatch](https://github.com/cperales/probewatch/blob/e0f9ef229ca84c3db47eab9c61b09f046383c563/docs/commands-tested.md) chưa chứng minh nhận tuyến gốc.
- **UNSUPPORTED** cho bản đồ hoặc chỉ dẫn từng chặng gốc. Khóa vùng **UNKNOWN**. D là **HYPOTHESIS** mạnh nhất khi xét toàn firmware. W0.16 ưu tiên trước W0.15b/c, thay đề xuất cũ. W0.16b NO-GO, W0.16c/d chưa mở. W2.0 dự phòng, chờ duyệt. Không thử thiết bị. 0 đồng.

## W0.15a — Runtime mặt đồng hồ QJS và Lua

- Bổ sung 20/12/2026 · [EasyFace](https://github.com/m0tral/EasyFace/blob/b3255e12246181a6287329221f3bed51411d9ba8/README.md) liệt kê Active/Lite. [MiWatchEmulator](https://github.com/m0tral/MiWatchEmulator/blob/f637d22a07727e59ffe96aa919b1a9193d23db95/README.md) chưa nêu Active 3651. DOTs và Dash có 356 lượt tham chiếu PNG, đủ tên trong images/. Dash và NothingRus cùng có dãy 61 ngưỡng nguồn 821. Thiếu BIN đối chứng cho hai mẫu m0tral. [Xiaomi iOS](https://www.mi.com/uk/support/faq/details/KA-484658/) xác nhận nền tảng, chưa xác nhận nhập mặt tùy chỉnh. [Chi tiết và giới hạn](../docs/SCRIPTABLE_WATCHFACE_RUNTIME.md).
- 20/12/2026 · M2351W1 Global n65agl V2.2.111 · [Truy vết và đối chứng](../docs/SCRIPTABLE_WATCHFACE_RUNTIME.md). Tĩnh trên image1, bảng 76e8c chọn ba đường dẫn khi xử lý danh sách. Bảng nhảy 2a8d32 dẫn tới các nhãn jsApplication, luaApplication, amap và navigation dùng chung lời gọi. Chưa chứng minh chạy script.
- [m0tral, hai dự án Redmi Watch 5 Active](https://github.com/m0tral/MiWatchLuaWatchfaces/tree/5af6e14ea92830a394c88dc04f76ceef697a6ded/_NonLuaModels/RedmiWatch5_Active) dùng profile 3651, tổng 39 widget. Mẫu Diffusion Lua thuộc Redmi Watch 4. NO-GO triển khai. Đề xuất W0.15b offline sau nghiệm thu. W0.15c chưa mở. 0 đồng.

## W0.14c — Cập nhật bản đồ trên mặt Album

- 20/12/2026 · M2351W1 Global V2.2.111 · [Ma trận và benchmark](../docs/ALBUM_WATCHFACE_DYNAMIC_UPDATE.md). [Xiaomi Album](https://www.mi.com/global/support/faq/details/KA-484713/) mô tả chọn thủ công. [Thông báo iOS](https://www.mi.com/global/support/faq/details/KA-484694/) là đầu mối riêng. Chưa có bằng chứng API đổi ảnh nền liên tục hoặc TTL trên mặt Album.
- image1 có nhánh nhận preview và đường ghi cấu hình qua FlashDB. Chưa xác minh luồng Album iOS. Mô hình C++17 + Canvas dùng 120 ảnh giả, năm lịch, ba trạng thái cảnh báo. Mất đường truyền có thể để lại chỉ dẫn cũ. GO offline, NO-GO thiết bị. 0 đồng.

## W0.14a — Ảnh nền Album trong Mi Fitness

- 20/12/2026 · Redmi Watch 5 Active · [Xiaomi Việt Nam](https://www.mi.com/vn/support/faq/details/KA-488812/) và [Global](https://www.mi.com/global/support/faq/details/KA-484713/) mô tả ảnh nền và kiểu giờ số. [App Store Việt Nam](https://apps.apple.com/vn/app/mi-fitness-xiaomi-wear-lite/id1493500777) liệt kê dòng Redmi Watch. Chưa xác minh bố cục trên iPhone với M2351W1 V2.2.111 hoặc đường nhập BIN iOS.
- [Ảnh nền, preview và SHA-256](../docs/MIFITNESS_ALBUM_WATCHFACE.md). Ba lớp giờ mô phỏng chỉ thay đổi pixel trong 136 dòng đầu. GO offline, 0 đồng. Chưa thử thiết bị. NO-GO cho BIN, ProbeWatch và W1.0.

## W0.13 — Đối chứng stock và an toàn trước kích hoạt

- 20/12/2026 · M2351W1 n65agl V2.2.111 · [Hash, ma trận và luồng tĩnh](../docs/STOCK_WATCHFACE_COMPATIBILITY.md). [ProbeWatch](https://github.com/cperales/probewatch/blob/e0f9ef229ca84c3db47eab9c61b09f046383c563/docs/watchface-installers.md) báo cài Light burst 423316 byte. Chưa có BIN Xiaomi đủ điều kiện. Ba gói cộng đồng vẫn WARNING, tám nhóm metadata UNKNOWN.
- 14ca00 dùng offset từ +32, 2a9c34 duyệt 10 nhóm. 12ef50 có đường đến setter qua 101e3c. Chưa chứng minh lúc kích hoạt so với thông báo hoàn tất hoặc chế độ chỉ lưu. [Xiaomi](https://www.mi.com/global/support/faq/details/KA-484706/) mô tả gỡ thông thường. Mô hình chính sách giả lập đạt 15/15. NO-GO W1.0. 0 đồng.

## W0.12 — Phục hồi sau chuỗi reset

- 20/12/2026 · M2351W1 Global n65agl V2.2.111 · [Bản đồ thao tác, checksum và ma trận P0](../docs/BOOTLOOP_RECOVERY_DEEP_INVESTIGATION.md). 0 đồng. Chỉ phân tích tĩnh và mô phỏng.
- 334a0 xét hiệu hai đầu của bốn mốc đã lưu, tối đa 63 giây. Mô hình đạt 8/8. 69fd0 có đường gọi 2a9724 yêu cầu erase có điều kiện. Chưa biết danh sách khi boot.
- 19cc00 ghi và 25c8dc đọc bản ghi liên kết cùng sector mà 10f18 yêu cầu xóa. 186c80 ghi dữ liệu ngày mặc định, 1b96ac đọc lại. Chưa xác minh kết quả vật lý, trạng thái tài khoản Xiaomi, bond iPhone hoặc phục hồi. [Xiaomi](https://www.mi.com/global/support/faq/details/KA-484663/) xác nhận reset sẽ hủy liên kết. NO-GO W1.0.

## W0.11 — ProbeWatch và Mi Fitness trên iPhone

20/12/2026 · [Ma trận bằng chứng, môi trường và điều kiện mở lại](../docs/PROBEWATCH_MIFITNESS_COEXISTENCE.md) · M2351W1 Global n65agl V2.2.111 · 0 đồng

- [ProbeWatch e0f9ef2](https://github.com/cperales/probewatch/tree/e0f9ef229ca84c3db47eab9c61b09f046383c563) báo cài hai mặt trên 2.2.111. [Hàm truyền](https://github.com/cperales/probewatch/blob/e0f9ef229ca84c3db47eab9c61b09f046383c563/src/mass_transfer.py#L224-L261) có thể trả ack khi thiếu thông báo hoàn tất. [Đóng phiên PC](https://github.com/cperales/probewatch/blob/e0f9ef229ca84c3db47eab9c61b09f046383c563/src/xiaomi_client.py#L615-L633) không đo trạng thái ghép nối hay tự kết nối lại của iPhone. Chưa xác minh đồng bộ, thông báo, cuộc gọi và gỡ mặt ngoài qua Mi Fitness.
- Chủ thiết bị thấy thư mục Mi Fitness trong Files. Chưa xem nội dung. [Dự án iOS 597568b](https://github.com/artyomxx/xiaomi-band-ios-export/tree/597568b79396d03a64ee5f57bcfa9ab2c98cbc4c) báo thử Smart Band 10 trên macOS. [Gadgetbridge](https://gadgetbridge.org/basics/pairing/huami-xiaomi-server/) là tài liệu cộng đồng về Cloud. Chưa xác minh phương án hợp lệ cho model đích. Hoãn truy xuất khóa.
- [Xiaomi](https://www.mi.com/global/support/faq/details/KA-484663/) xác nhận hủy liên kết xóa dữ liệu trên đồng hồ. [W0.10](../docs/WATCHFACE_RECOVERY_INVESTIGATION.md) chưa xác định tác động của nhánh reset lặp tới cấu hình và dữ liệu. Không suy ra factory reset hoặc phục hồi an toàn. Linux là hệ tham chiếu. Windows và WSL chưa được chứng minh cho kết nối thật. NO-GO W1.0.

## W0.10 — Phục hồi watchface trên HyperOS

20/12/2026 · [Báo cáo, hash, luồng điều khiển và điều kiện](../docs/WATCHFACE_RECOVERY_INVESTIGATION.md) · M2351W1 · OTA Global n65agl V2.2.111 · 0 đồng

- OTA và image1 khớp M2.1. Phân tích tĩnh xác nhận nhánh tra ID không khớp lấy nút đầu, setter chạy trước callback khởi tạo trong đường đã truy và có nhánh phát hiện nhiều reset gần nhau. Chưa xác minh thời điểm ghi bền, chọn mặt mặc định sau lỗi render hoặc giữ ghép nối sau reboot.
- [Xiaomi](https://www.mi.com/uk/support/faq/details/KA-483511/) mô tả gỡ thông thường. [ProbeWatch](https://cperales.github.io/probewatch/watchface-installers/) báo xử lý được trạng thái truyền dở. [xag](https://github.com/ooflet/Mi-Create/issues/140#issuecomment-6240001974) và [Tech HUD VI](https://github.com/khahdihdz/redmi-watch-5-active-tech-hud-vi/blob/45dd5e4a7bd95eee07433abdd465ddc877d4a5d3/docs/device-test.md) báo reboot nhưng chưa đủ bằng chứng thoát bootloop trên đúng firmware. NO-GO triển khai.

### Đầu mối W0.11 — chưa đánh giá trên thiết bị

| Nguồn | Giá trị và giới hạn |
|---|---|
| [artyomxx/xiaomi-band-ios-export](https://github.com/artyomxx/xiaomi-band-ios-export) | Tác giả báo đọc được thông tin xác thực từ dữ liệu Mi Fitness iOS của Smart Band 10 trên macOS. Chưa xác minh Watch 5 Active, Windows hoặc khả năng xuất cục bộ hợp lệ trong điều kiện dự án. |
| [Gadgetbridge, Huami/Xiaomi server pairing](https://gadgetbridge.org/basics/pairing/huami-xiaomi-server/) | Đầu mối so sánh phương án Xiaomi Cloud. Tài liệu cộng đồng, chưa xác nhận hỗ trợ chính thức, phạm vi dữ liệu hoặc khả năng bảo toàn liên kết. |
| [ProbeWatch Setup](https://cperales.github.io/probewatch/setup/) | Yêu cầu liên kết Mi Fitness và ghép nối với máy tính cần đánh giá riêng với trạng thái kết nối phiên. Chưa chứng minh đồng tồn tại với iPhone trên M2351W1. |

Ưu tiên nghiên cứu tài liệu xuất cục bộ hợp lệ trên iPhone và phương án Cloud sau duyệt, không chuyển ghép nối sang Android. Không đọc khóa thật, dữ liệu sức khỏe hay định danh. Không jailbreak, reset, unpair, Forget This Device hoặc thay đổi liên kết tài khoản. Nếu phải bỏ ghép nối iPhone thì NO-GO.

## W0.9 — Renderer watchface offline

20/12/2026 · [Phương pháp và giới hạn](../docs/GEN2_OFFLINE_RENDERER.md) · [Renderer](../watchface/gen2_renderer.py) · [Kiểm thử](../watchface/test_gen2_renderer.py)

- Mô hình W0.8 đúng SHA-256, 29 khung Gen2 qua kiểm tra nghiêm ngặt. Không dùng preview làm lớp hiển thị. 115 ảnh gồm 101 mức pin và 14 mốc thời gian khớp 14.168.000 pixel với bố cục đối chứng. Hai đường dùng chung đồ họa gốc.
- Đã thử Tk trên Windows và xuất PNG 320 × 385. T2 đến CN, số 0 đầu và pin là quy ước mô phỏng. Giữ 8 nhóm UNKNOWN. Không có bằng chứng mới về runtime M2351W1 Global V2.2.111.
- GO nghiên cứu W0.10 offline sau duyệt. W0.11 bắt buộc bảo toàn Mi Fitness trên iPhone. NO-GO cài đặt và dẫn đường realtime. 0 đồng.

## W0.8 — Bố trí tài nguyên WristNav Watchface V0.0.3

20/12/2026 · [Ma trận metadata và cách tạo JSON](../docs/GEN2_PACKAGE_BUILDER.md) · [Builder](../watchface/gen2_builder.py) · [Kiểm thử](../watchface/test_gen2_builder.py)

- Đối chiếu Tech HUD VI, Two Skies Pop và NothingRus V2 đúng SHA-256. Khớp 30 cặp bảng nhóm và 246 mục khi tính lại từ kích thước đã biết. +172 trùng +32 trên ba mẫu, chưa xác minh ý nghĩa. Giữ WARNING và 27 ngoại lệ EOB.
- Mô hình offline có 17 mục, 7 vị trí, 6 binding và 29 khung WristNav. 290.400 pixel khớp, không cần ngoại lệ EOB. Biên dự kiến 7.068 byte. Tám nhóm metadata UNKNOWN. Không xuất gói.
- GO W0.9 sau duyệt. W0.10 nghiên cứu phục hồi trước khi xét W1.0. NO-GO triển khai M2351W1 Global V2.2.111 và dẫn đường realtime từ iPhone. 0 đồng.

## W0.7 — Validator gói Gen2 chỉ đọc

20/12/2026 · [Đối chứng, offset và giới hạn](../docs/GEN2_PACKAGE_VALIDATOR.md) · [Validator](../watchface/gen2_validator.py) · [Kiểm thử](../watchface/test_gen2_validator.py)

- Tech HUD VI, Two Skies Pop và NothingRus V2 khớp hash. 246 mục, 89 vị trí có liên kết, 82 liên kết dữ liệu. Cả ba gói WARNING. Hai cặp XML xác nhận 26 vị trí.
- Trong 1.403 khung, 1.375 PASS, 27 mã EOB cần thêm 1–2 bit 0 khi tái dựng và một preview chưa xác minh thứ tự kênh. Chưa có bằng chứng lỗi compiler hoặc hành vi runtime.
- Chỉ đề xuất W0.8 cho mô hình và từng phần sau duyệt. NO-GO xuất gói cài đặt, triển khai M2351W1 Global V2.2.111 và dẫn đường realtime từ iPhone. 0 đồng.

## W0.6 — Mã hóa ảnh Gen2

20/12/2026 · [Đo trên Windows và cách tái lập](../docs/GEN2_IMAGE_ENCODER.md) · [Encoder](../watchface/gen2_encoder.py) · [Đối chứng bit](../watchface/gen2_audit.py)

- Thử nghiệm offline trên 13 ảnh WristNav với 1 hoặc 2 dải, khớp 170.304 pixel RGBA sau chuẩn hóa. 4.080 pixel gradient đổi do giảm màu trước mã hóa.
- Đọc lại hai mẫu khóa SHA-256 của W0.5. Trong 1.206 khung bảng màu, 1.187 đủ bit theo kiểm tra nghiêm ngặt, 19 cần thêm 1–2 bit 0 khi tái dựng EOB. Chưa xác minh hành vi trên M2351W1 Global V2.2.111.
- GO nghiên cứu validator chỉ đọc sau duyệt. NO-GO cài đặt và nhận dữ liệu realtime từ iPhone. 0 đồng.

## W0.5 — Đối chứng pixel Gen2

20/12/2026 · [Báo cáo, SHA-256 và giới hạn](../docs/GEN2_ASSET_DECODER.md) · [Decoder](../watchface/gen2_assets.py) · [Kiểm thử](../watchface/test_gen2_assets.py)

| Nguồn | Mức bằng chứng |
|---|---|
| [Tech HUD VI v1.1.5](https://github.com/khahdihdz/redmi-watch-5-active-tech-hud-vi/releases/tag/v1.1.5) | DeviceType 3651. Python và System.Drawing đối chiếu 53 PNG, sai 0 pixel so với đầu vào compiler. Nền khác 22.891 pixel so với bản thiết kế ban đầu. Không xác nhận chạy trên firmware đích. |
| [Two Skies Pop](https://github.com/xag/watch-faces/tree/169d3913a4e23b060913a3fcfc89d5f81c1db561/redmi-watch-5-active/two-skies) · [Mi Create #140](https://github.com/ooflet/Mi-Create/issues/140#issuecomment-6240001974) | 48 khung bảng màu và một preview ba byte mỗi pixel dùng hai dải, dải đầu 128 dòng. Chưa có PNG đối chứng hoặc xác nhận firmware. |
| [small2cats](https://github.com/small2cats/xiaomi-watchface-toolkit/blob/305ef1dee1a98cd84f2471b4b378aff318636d15/docs/FORMAT_SPEC.md) | Tài liệu 3652 hỗ trợ nhận diện cấu trúc cây Huffman chung. Không áp đặt giới hạn chiều cao hay giả thuyết Adler-32 cho 3651. |

## CI3 — Kiểm thử sau hợp nhất

Ngày 19/12/2026, [CI trên main sau #16](https://github.com/hoangpixel/WristNav-OS/actions/runs/50503309377) xác nhận W0.1 RGB565 320 × 385, 246.872 byte. Sau [#17](https://github.com/hoangpixel/WristNav-OS/pull/17), 17/17 bài widget đạt riêng trên Edge tại 09d1144. Đây là kết quả trên máy tính. Quyết định W0.4 đối với thiết bị thật vẫn là NO-GO.

## W0.4 — Compiler Gen2 và ảnh Tech HUD VI

19/12/2026 · M2351W1 Global V2.2.111 · [Báo cáo và nháp chưa gửi](../docs/GEN2_COMPILER_VALIDATION.md)

| Nguồn | Mức bằng chứng và giới hạn |
|---|---|
| [EasyFace v4.22](https://github.com/m0tral/EasyFace/releases/tag/v4.22) và [Mi Create 586a917](https://github.com/ooflet/Mi-Create/commit/586a917dec69626447254adc965daabb97fb30dc) | SHA-256 trùng bản Tech HUD VI, tài nguyên PE ghi 4.22.0.0. Chưa xác minh quyền chạy độc lập, chưa thực thi. |
| [Tech HUD VI v1.1.5](https://github.com/khahdihdz/redmi-watch-5-active-tech-hud-vi/releases/tag/v1.1.5) | Kiểm tra 54 PNG. Tập màu trong BIN khớp nền 64/64 và preview 82/82. Chưa xác minh pixel giải nén hoặc runtime. |
| [Xiaomi](https://www.mi.com/global/support/faq/details/KA-484706/) và [Mi Create #140](https://github.com/ooflet/Mi-Create/issues/140) | Quản lý mặt khi máy còn đáp ứng. Có báo cáo reboot, chưa có đường phục hồi bootloop bảo toàn ghép nối. NO-GO thiết bị. |

## W0.3 — Hai cặp dự án và gói 3651

19/12/2026 · M2351W1 Global V2.2.111 · [Báo cáo và giới hạn](../docs/DYNAMIC_WATCHFACE_PACKAGE.md) · [Bộ kiểm tra](../watchface/check_pairs.py)

| Nguồn | Bằng chứng |
|---|---|
| [Tech HUD VI v1.1.5](https://github.com/khahdihdz/redmi-watch-5-active-tech-hud-vi/releases/tag/v1.1.5) | 80.460 byte, 12 liên kết, 52 PNG đối chiếu kích thước. Pre-release chưa xác minh trên thiết bị, có báo cáo reboot bản trước. |
| [NothingRus V2](https://github.com/drhack999/redmi-watch-5-active-ai/tree/c77b4582fd1cee59d9542996f49c92d930e40f49/watchface) | 101.004 byte, 11 liên kết. Cả hai có pin 0841 và tháng 1012, thiếu giây và năm. Đối chiếu tĩnh, chưa tái biên dịch. |
| [watchface-designer](https://github.com/calinhoria/watchface-designer/tree/e3aceca62491ac97b133d0496c60ddedfa8d40c9) | Có profile màn hình. Chưa thấy 3651 trong danh sách đích của trình đóng gói JS. NO-GO tạo gói WristNav và thử trên đồng hồ. |

## W0.2 — Đối chiếu widget trên Watch 5 Active

Ngày 19/12/2026, [báo cáo W0.2](../docs/DYNAMIC_WIDGET_RESEARCH.md) dựa trên [W0.1](https://github.com/hoangpixel/WristNav-OS/pull/16). Đích M2351W1 / V2.2.111. Không có thử nghiệm thiết bị.

| Mức bằng chứng | Phạm vi |
|---|---|
| Hãng và editor | [Xiaomi](https://www.mi.com/global/support/faq/details/KA-484653/) xác nhận biểu tượng pin. [Mi Create d7aa9e6](https://github.com/ooflet/Mi-Create/blob/d7aa9e682d43a2454363dbaaba809125901f7b06/src/data/sources.json#L4594-L4835) có 40 mục cho Watch 5 Active, gồm giờ, ngày và phần trăm pin. Chưa xác minh cách biên dịch thành trường firmware. |
| Mẫu cộng đồng | [Two Skies Pop](https://github.com/xag/watch-faces/blob/169d3913a4e23b060913a3fcfc89d5f81c1db561/redmi-watch-5-active/two-skies/README.md) đúng tên sản phẩm, chưa biết firmware. 178 khoảng dữ liệu và 59 liên kết ứng viên. Khớp mã giờ, phút, giây, thứ và ngày. Không thấy cặp mã pin, tháng và năm trong nhóm đã rà. ProbeWatch không nhận diện cấu trúc mẫu này. |
| Kiểm thử cục bộ | [Bản xem trước](../watchface/widgets-preview.png) đạt 17/17 kiểm tra trên Edge. Giờ máy hoặc mô phỏng, pin giả lập, dẫn đường tĩnh. NO-GO xuất gói động, cài đặt và dữ liệu tùy chỉnh từ iPhone. |

## W0.1 — Tái lập mặt ảnh phẳng ProbeWatch

Đối chiếu 19/12/2026 trên Windows, [baseline W0](https://github.com/hoangpixel/WristNav-OS/pull/15). [Báo cáo W0.1](../docs/WATCHFACE_REPRODUCTION.md) và [PNG giải mã 320 × 385](../watchface/wristnav-demo.png).

| Mức bằng chứng | Phạm vi |
|---|---|
| Mã upstream | [cperales/ProbeWatch e0f9ef2](https://github.com/cperales/probewatch/blob/e0f9ef229ca84c3db47eab9c61b09f046383c563/src/watchface_bin.py), AGPL-3.0-or-later. Dùng module gốc riêng để kiểm tra và đóng gói đối chứng. Không phân phối lại mã hay hình mẫu. |
| Kiểm tra offline | Gói DEMO đơn ảnh RGB565 khớp từng byte với bộ tạo upstream trên cùng ảnh nguồn. 123.200 điểm ảnh khớp sau lượng tử hóa. SHA-256 gói `5c774c82b14669487f08dff2792d623bbf9d69e7632af18a62a4671b0ad4102e`. |
| Máy thật upstream | [Ngày 29/11/2026](https://github.com/cperales/probewatch/blob/e0f9ef229ca84c3db47eab9c61b09f046383c563/docs/watchface-installers.md#L51-L68), ProbeWatch báo cài hai mặt trên 2.2.111. Chưa xác nhận mặt WristNav trên máy thật, widget tự cập nhật hoặc phục hồi khi mặt lỗi. NO-GO cài đặt. |

## W0 — Mặt đồng hồ dẫn đường trên stock HyperOS

Đối chiếu 19/12/2026, M2351W1 / V2.2.111, mẫu OTA Global n65agl. [Báo cáo W0](../docs/DYNAMIC_WATCHFACE_FEASIBILITY.md) dựa trên [P0 tại 6fccc43](https://github.com/hoangpixel/WristNav-OS/pull/14).

| Mức bằng chứng | Kết quả và giới hạn |
|---|---|
| Xiaomi, cấp sản phẩm | [Một số mặt hiển thị nhịp tim trực tiếp](https://www.mi.com/global/support/faq/details/KA-491274/). [Thẻ widget khi vuốt](https://www.mi.com/ph/support/faq/details/KA-484725/) là bề mặt riêng. [Chọn mặt gốc](https://www.mi.com/global/support/faq/details/KA-484708/) và [xóa mặt tải thêm](https://www.mi.com/global/support/faq/details/KA-484706/) cần máy còn đáp ứng. |
| Máy thật upstream | [ProbeWatch e0f9ef2](https://github.com/cperales/probewatch/blob/e0f9ef229ca84c3db47eab9c61b09f046383c563/docs/watchface-installers.md#L51-L68) báo cài mặt có sẵn và mặt tự tạo trên 2.2.111. Số màn widget và số thành phần [trong bảng lệnh](https://github.com/cperales/probewatch/blob/e0f9ef229ca84c3db47eab9c61b09f046383c563/docs/commands-tested.md#L7-L23) thuộc bản mặc định 2.2.110. |
| Tĩnh, offline | Sau đối chiếu hash và 545 khối, image1 có một lần khớp đường dẫn `/dynamic_app/qjs_wf/` và một lần khớp `luaApplication`. Chưa chứng minh mặt JS hay Lua chạy được, nhận dữ liệu iPhone và tự ẩn chỉ dẫn cũ. |
| Quyết định | NO-GO cho PoC động và cài đặt. Mở lại nghiên cứu khi có đặc tả cập nhật dữ liệu và mẫu hoặc môi trường phù hợp. Chưa xác nhận phục hồi phần mềm khi mặt lỗi. |

## P0 — Khả năng bổ sung WristNav vào HyperOS gốc

Đối chiếu 19/12/2026, M2351W1 / Global n65agl V2.2.111. [Báo cáo và ma trận P0](../docs/MODIFIED_STOCK_HYPEROS_FEASIBILITY.md) dựa trên M2.3 tại `ea180cc`.

| Phạm vi | Bằng chứng và giới hạn |
|---|---|
| Mẫu OTA, kiểm tra offline | SHA-256 toàn gói và hai ảnh khớp M2.3. Hai ảnh và header chiếm đủ 3.452.039 byte. Chưa có manifest sao lưu toàn thiết bị. |
| API ứng dụng | Không thấy chín tên API ASCII từ [openvela 58af216](https://github.com/open-vela/frameworks_runtimes_quickapp/blob/58af216ec93b13f572aacb3e41b8e39a130056bf/include/quickapp.h) trong hai ảnh. Ba chuỗi đối chứng khớp M2.1. Chưa kết luận có hay thiếu runtime tương thích. |
| Xác thực và phục hồi | [Xiaomi](https://www.mi.com/global/support/faq/details/KA-484667/) mô tả cập nhật stock. [ProbeWatch](https://github.com/cperales/probewatch/blob/e0f9ef229ca84c3db47eab9c61b09f046383c563/docs/firmware-symbols.md#L107-L113) suy luận vị trí xác thực khi cập nhật. [SiFli](https://docs.sifli.com/projects/sdk/latest/en/sf32lb52x/middleware/security.html) mô tả secure boot ở cấp nền tảng. Chưa xác nhận cấu hình retail, boot image đã sửa hoặc cứu máy giữ nguyên dữ liệu. |
| Quyết định | Giữ stock và chờ thông tin hỗ trợ đúng model từ Xiaomi. Chỉ xem xét triển khai và phục hồi qua phần mềm. Loại mọi can thiệp phần cứng theo [quy tắc toàn dự án](../AGENTS.md). NO-GO cho thử cài ứng dụng hoặc thay đổi firmware. M2.4 tiếp tục đóng băng. |

## M2.3 — Đăng ký handler RPK trên M2351W1

Đối chiếu ngày 19/12/2026 trên OTA Global n65agl V2.2.111. [M2.2](../docs/RPK_INSTALL_HANDLER_RESEARCH.md) và [M2.3](../docs/RPK_RUNTIME_REGISTRATION_RESEARCH.md) cho cùng SHA-256 của vùng khởi tạo và bảng 24 mục bằng hai cách tiếp cận. Mô hình Thumb tái lập slot 20 ban đầu trả 0. Đường ghi callback tại `0x6039cbb8` nằm ngoài bảng. Chưa xác minh giá trị slot khi nhận lệnh.

[ProbeWatch e0f9ef2](https://github.com/cperales/probewatch/blob/e0f9ef229ca84c3db47eab9c61b09f046383c563/docs/dynamic-app.md#L45-L74) ghi nhận 20/0 và 20/1 trả 1 trên máy thật, 20/4 im lặng. Chưa có [xác nhận độc lập cho M2.2](https://github.com/cperales/probewatch/issues/20#issuecomment-7868106674) hay thông tin đủ để phân biệt thiếu phản hồi với thiếu kết quả khớp ở client. NO-GO cho thử cài RPK trên đồng hồ.

## M0 — Ứng dụng riêng trên Xiaomi HyperOS gốc

Đối chiếu 19/12/2026. ProbeWatch #20/#21 là bằng chứng phân tích tĩnh và công việc mở, chưa có phiên app QJS/Lua bên thứ ba chạy trên M2351W1 V2.2.111. Tài liệu Xiaomi Vela mô tả RPK, công cụ, simulator và API companion Android, chưa xác minh hỗ trợ chính thức cho đúng model/firmware này. Hồ sơ WristNav iOS xác nhận metadata GATT và thông báo, chưa xác nhận kênh tới mini app. [Ma trận và nguồn M0](../docs/STOCK_MINI_APP_FEASIBILITY.md).

## F4.2 — Chứng nhận, phạm vi OTA và đối chiếu custom boot

Đối chiếu 18/12/2026. Giteki `018-240102` củng cố nhận dạng M2351W1 ở cấp chứng nhận. Các tệp đính kèm của bản ghi chưa truy cập được. Phép cộng từ metadata 2.2.111 công bố khớp **3.452.039 B**. Bằng chứng trên các board SF32LB52 khác bổ sung mẫu đối chứng cho quy trình được nhà sản xuất hỗ trợ. Chưa có bằng chứng mới đạt cổng triển khai hoặc phục hồi trên M2351W1. [Bảng nguồn và phương pháp F4.2](../docs/DEPLOYMENT_INVESTIGATION.md).

## F0 — Nguồn đối chiếu ban đầu

Đối chiếu 18/12/2026. “Phần cứng upstream” là kết quả do nhóm nguồn báo cáo trên mẫu của họ. “Phân tích tĩnh” là đọc gói hoặc mã mà nguồn hoặc F0 thực hiện, như ghi trong từng dòng. “Upstream chính thức” là tài liệu nhà sản xuất. “Giả thuyết” chờ kiểm chứng. “Mock” chỉ dùng cho mô phỏng. F0 không thu thêm dữ liệu phần cứng và chưa tạo mock.

| Nguồn và dấu mốc | Model / phiên bản | Mức bằng chứng và giới hạn |
|---|---|---|
| [Xiaomi, hướng dẫn sản phẩm](https://www.mi.com/es/support/user-guide-pdf/redmi-watch-5-active/) · [Thông số](https://www.mi.com/in/product/redmi-watch-5-active/specs/) · [FAQ, mục 3 và 7](https://www.mi.com/my/support/faq/details/KA-483511/) | M2351W1 / FAQ không khóa phiên bản firmware | Upstream chính thức cho model, thông số và cập nhật stock qua Mi Fitness, chưa có mô tả phục hồi firmware từ trạng thái không boot trong các tài liệu này. |
| [ProbeWatch — đường nạp, c798cd0](https://github.com/cperales/probewatch/blob/c798cd0f508d6829f941cc5f087ec5460e60b3b3/docs/firmware-flashing.md) · [Gói 2.2.111](https://cperales.github.io/probewatch/firmware/) · [Hồ sơ thiết bị](https://cperales.github.io/probewatch/device/) | M2351W1 / 2.2.111, phép thử SPP báo cáo ngày 27/11/2026 | Phần cứng upstream cho SPP, phân tích tĩnh upstream cho kiểm tra chữ ký. Không có custom boot hay phục hồi được xác nhận. |
| [Byterialab — bài gốc, 11/02/2026](https://blog.byterialab.com/reversing-the-xiaomi-redmi-watch-through-crafted-watchfaces/) · [Kho nghiên cứu, c00c8aa](https://github.com/Byterialab/xiaomi-smart-watch-research/tree/c00c8aadd0d1e416911497c17038b3e424aafb2f) | Watch 5 Active / bài viết không nêu số firmware 2.2.x | Phần cứng upstream cho đọc chip flash, phân tích tĩnh upstream cho nội dung và các giả thuyết về debug. Chưa có chứng cứ ghi, boot custom hay restore stock. |
| [Tri Wahyu — đặc tả, 7eee280 ngày 30/10/2026](https://github.com/triwahyu45/RE_Redmi-Watch-5-Active/blob/7eee280719fe747a6c7dcea90dab90f4007d2a34/docs/CUSTOM_OS_SPEC.md) · [Commit thêm gói](https://github.com/triwahyu45/RE_Redmi-Watch-5-Active/commit/bd3009d6bf6bbcfdd9c221ceb15809bc8c0bf2e6) · [Releases](https://github.com/triwahyu45/RE_Redmi-Watch-5-Active/releases) | M2351W1 / n65agl / nền 2.2.110 | Đặc tả upstream, metadata và phân tích tĩnh F0. App gửi watchface. Đường đóng gói mặc định dùng các section giải nén có sẵn. Chưa tìm thấy trình diễn boot trên đồng hồ thật hoặc phục hồi stock, kể cả với 2.2.110. |
| [OpenSiFli — SDK tại v2.3.0](https://github.com/OpenSiFli/SiFli-SDK/tree/v2.3.0) · [Hỗ trợ board v2.3](https://docs.sifli.com/projects/sdk/v2.3/sf32lb55x/supported_boards/index.html) · [Danh sách hiện hành](https://docs.sifli.com/projects/sdk/latest/en/sf32lb52x/supported_boards/index.html) | SF32LB55 / SDK hỗ trợ từ v2.3.0 / kit 551-HDK | Upstream chính thức ở mức họ chip và kit. Chưa thấy M2351W1 trong danh sách BSP công khai đã kiểm tra. |
| [XM Firmware Updater — 2.2.111](https://xmfirmwareupdater.com/wearables/redmi-watch-5-active/n65agl/2.2.111/) | n65agl Global / 2.2.111 / ngày danh mục 28/10/2026 | Danh mục bên thứ ba. Vùng máy người dùng và khả năng phục hồi không được xác minh từ mục này. |
| [Hồ sơ WristNav trước F0](https://github.com/hoangpixel/WristNav/pull/7) | M2351W1 / 2.2.111 theo hồ sơ workspace | Quan sát phần cứng đã ghi trước F0 về metadata GATT và thông báo. F0 không chạy lại phép thử. |

Metadata giấy phép ở kho đã đọc ghi MIT cho Byterialab và WatchU OS, Apache-2.0 cho SiFli SDK. F0 chỉ trích dẫn và diễn giải phát hiện. Không nhập mã, firmware, binary, dữ liệu thiết bị hoặc bí mật từ các kho upstream.

## F1 — Nguồn đối chiếu bổ sung

Đối chiếu 18/12/2026. Tìm theo M2351W1, Watch 5 Active, n65agl, 2.2.111, WatchU OS, SF32LB551, 551-HDK và các thuật ngữ về backup, dump, boot và recovery. Ưu tiên nguồn nhà sản xuất, đối chiếu danh mục board tại tag SDK và đọc báo cáo gốc của các nhóm nghiên cứu. F1 không chạy công cụ nạp hoặc thử trên thiết bị.

| Nguồn và phiên bản | Phạm vi và mức bằng chứng | Phát hiện hoặc giới hạn |
|---|---|---|
| [SiFli DS0001 SF32LB55x V1.6, bảng Product Series](https://downloads.sifli.com/silicon/DS0001-SF32LB55x-Datasheet%20V1p6.pdf#page=8) · [DS5501 V1.7.2, thông tin package](https://downloads.sifli.com/user%20manual/DS5501-SF32LB55x-%E8%8A%AF%E7%89%87%E6%8A%80%E6%9C%AF%E8%A7%84%E6%A0%BC%E4%B9%A6%20V1p7p2.pdf#page=78) | SiFli, tài liệu silicon chính thức | Phân biệt họ 55x với LB551 QFN68L và bộ nhớ theo biến thể. Chưa định danh được biến thể trên máy người dùng. |
| [OpenSiFli SDK v2.5.2](https://github.com/OpenSiFli/SiFli-SDK/releases/tag/v2.5.2) · [Danh sách chính thức v2.5.2](https://docs.sifli.com/projects/sdk/v2.5.2/sf32lb52x/supported_boards/index.html) · [Danh mục BSP tại tag](https://api.github.com/repos/OpenSiFli/SiFli-SDK/contents/customer/boards?ref=v2.5.2) | SDK tại `c1c8333150fdf12307fb554be04503fd702d63ff`, tài liệu chính thức và phân tích metadata F1 | Có `eh-lb551` cho 551-HDK và thư mục 551-EVB cũ. Chưa tìm thấy target mang tên M2351W1, n65agl, Redmi hoặc Xiaomi trong danh mục đó. |
| [Hướng dẫn SF32LB55x v2.3](https://docs.sifli.com/projects/sdk/v2.3/sf32lb55x/app_note/quick_start_55x.html) · [Windows/SF32LB55x hiện hành](https://docs.sifli.com/projects/sdk/latest/sf32lb55x/quickstart/install/script/windows.html) · [SiFli J-Link DSK](https://docs.sifli.com/projects/sdk/latest/en/sf32lb58x/app_development/debuging/tools_using.html) | Tài liệu chính thức cho EVB và quy trình phát triển SDK | Hướng dẫn Windows, Keil và SEGGER/J-Link cho mục tiêu SiFli. Tài liệu DSK phân biệt loader theo họ chip. Chưa xác nhận loader cho board đồng hồ. |
| [SFTool tại 348e670](https://github.com/OpenSiFli/sftool/tree/348e6706949811d3ff5c94065d052e478e6ee7ce) · [GUI, bảng chip và giao diện](https://docs.sifli.com/projects/sftool/zh_CN/get-started/) · [Impeller cho 55x](https://docs.sifli.com/projects/sdk/latest/sf32lb55x/tools/Impeller/Impeller_UM.html) | Công cụ SiFli, tài liệu chính thức | GUI liệt kê SF32LB55 UART và bộ nhớ NOR/SD. Impeller dành cho sản xuất, có UART/SWD. Chưa có bằng chứng sử dụng được trên bản retail M2351W1. |
| [Tuyên bố EU Xiaomi](https://i02.appmifile.com/502_operatorx_operatorx_xm/29/08/2026/2fcc090840966c72db4fc1b0b1e0df.pdf) · [Thông số sản phẩm](https://www.mi.com/in/product/redmi-watch-5-active/specs/) | M2351W1 / LTAM608 / phần mềm vô tuyến V2.1.41 trong hồ sơ chứng nhận, nguồn chính thức | Thêm mốc phiên bản phần cứng, pin BW42 và thông số sản phẩm. Hồ sơ không xác nhận revision thực tế của máy người dùng chạy 2.2.111. |
| [Xiaomi, nâng cấp stock](https://www.mi.com/global/support/faq/details/KA-484667/) · [Xiaomi, Watch 5 Active không lên nguồn](https://www.mi.com/global/support/faq/details/KA-484834/) | FAQ dành cho đúng sản phẩm, không khóa phiên bản firmware | Mi Fitness cho nâng cấp bình thường. Với máy vẫn không lên nguồn, Xiaomi chỉ dẫn đến hậu mãi. Tài liệu công khai đã đọc chưa mô tả nạp lại stock từ trạng thái không boot. |
| [Byterialab, phần cứng và flash, 11/02/2026](https://blog.byterialab.com/reversing-the-xiaomi-redmi-watch-through-crafted-watchfaces/#0x02-hardware) · [WatchU OS, hồ sơ phần cứng ở 7eee280](https://github.com/triwahyu45/RE_Redmi-Watch-5-Active/blob/7eee280719fe747a6c7dcea90dab90f4007d2a34/docs/HARDWARE.md) | Watch 5 Active, Byterialab chưa nêu firmware. WatchU OS tham chiếu nền 2.2.110. | Byterialab đọc trọn hai chip NOR ngoài và thấy đồng hồ lên nguồn sau khi lắp lại chip gốc. Mô tả mã chip 8 MiB giữa hai nguồn khác nhau. Chưa xác nhận bản sao toàn thiết bị có thể phục hồi, custom boot hoặc stock restore. |
| [Ví dụ PC/LVGL](https://docs.sifli.com/projects/sdk/latest/en/sf32lb52x/example/multimedia/lvgl/lvgl_v9_examples/README.html) · [Kiểm thử SDK với HAL mock/QEMU](https://docs.sifli.com/projects/sdk/latest/en/sf32lb52x/app_note/autotest_guide.html) | Tài liệu SDK hiện hành, mô phỏng | PC simulator cho giao diện. Tài liệu hiện hành nêu mục tiêu `qemu_sf32lb55x` dùng HAL mock. Chưa chọn phiên bản cho bước sau và chưa chạy SDK/QEMU trong F1. |

## F4.0 — Bằng chứng mới và nguồn mâu thuẫn

Đối chiếu **18/12/2026**. Dữ liệu mới từ tài liệu, ảnh công khai và build tham chiếu đã tái lập. Không có phép đo trực tiếp trên đồng hồ của người dùng. Các mục F0/F1 ghi SF32LB551 là lịch sử của giả thuyết, ưu tiên bảng so sánh Xiaomi và marking trong ảnh khi chọn họ chip.

| Nguồn | Mức bằng chứng và kết luận F4.0 |
|---|---|
| [Xiaomi FAQ Watch 6 Active, bảng so sánh Watch 5 Active](https://www.mi.com/my/support/faq/details/KA-728115/) · [RRA Hàn Quốc ngày 29/05/2024](https://www.rra.go.kr/ko/license/A_b_popup_keyno.do?key_no=R-R-xmi-M2351W1) · [Xiaomi EU DoC](https://i02.appmifile.com/502_operatorx_operatorx_xm/29/08/2026/2fcc090840966c72db4fc1b0b1b1e0df.pdf) | Chính thức. Xiaomi nêu SF32LB523 và NOR 16M + 8M cho Watch 5 Active. Hồ sơ chứng nhận xác định M2351W1 và LTAM608 trong tài liệu EU. Chưa liên kết được revision PCB hoặc firmware 2.2.111 của máy người dùng với một BOM cụ thể. |
| [Byterialab, ảnh macro gốc](https://blog.byterialab.com/wp-content/uploads/2026/02/dassembed.jpeg) · [Phần mô tả Byterialab 11/02/2026](https://blog.byterialab.com/reversing-the-xiaomi-redmi-watch-through-crafted-watchfaces/#0x02-hardware) · [Danh mục Puya](https://www.puyasemi.com/en/gongye.html?xgid=361&xgtid=213) | Đọc ảnh công khai ở F4.0. Khi xoay và phóng vùng IC, tên chip đọc là SF32LB523L, khác với SF32LB551 trong bài. Hai mã NOR đọc theo ảnh phù hợp PY25Q128HA / PY25Q64HA theo danh mục Puya. Ảnh và bài thuộc một mẫu, chưa rõ firmware/revision. Không sao chép ảnh vào Git. |
| [SiFli 52x lithium](https://wiki.sifli.com/en/hardware/SF32LB520-3-5-7-HW-Application.html) · [DS5202 V0.2.5](https://downloads.sifli.com/user%20manual/DS5202-SF32LB52X-Datasheet%20V0p2p5.pdf#page=14) · [BSP 523 tại SDK v2.5.2](https://github.com/OpenSiFli/SiFli-SDK/tree/v2.5.2/customer/boards/eh-lb523) | Tài liệu silicon/BSP chính thức. QFN68L, 4 MiB OPI PSRAM trong mã 523UB6 và họ 52x có cấu hình SRAM HCPU/LCPU 512 + 64 KiB. Tài liệu silicon không xác nhận ngân sách, mapping hoặc cấu hình chip chính xác trên đồng hồ người dùng. |
| [ProbeWatch, mốc c798cd0](https://github.com/cperales/probewatch/tree/c798cd0f508d6829f941cc5f087ec5460e60b3b3) · [Phân tích firmware đích](https://cperales.github.io/probewatch/firmware/) · [Symbol đồ họa](https://cperales.github.io/probewatch/firmware-symbols-drivers/) | Metadata HEAD kiểm tra lại chưa thay đổi. Nguồn firmware để ngỏ SKU. Nhãn 551 trong phần cứng dẫn lại Byterialab, nên chưa là bằng chứng độc lập cho 551. Quan sát được kênh SPP và symbol đồ họa; thiếu nhận dạng driver panel/cảm ứng và bằng chứng recovery. |
| [WatchU OS, mốc 7eee280](https://github.com/triwahyu45/RE_Redmi-Watch-5-Active/tree/7eee280719fe747a6c7dcea90dab90f4007d2a34) · [Releases](https://github.com/triwahyu45/RE_Redmi-Watch-5-Active/releases) | Metadata HEAD giữ nguyên mốc F0, trang Releases trống khi rà lại. Mô tả 551 dựa một phần vào Byterialab, mã NOR 8 MiB và phạm vi SRAM khác các nguồn đối chiếu. Chưa có bằng chứng mới về boot WatchU OS hay phục hồi stock. |
| [BSP 551 v2.5.2](https://github.com/OpenSiFli/SiFli-SDK/tree/v2.5.2/customer/boards/eh-lb551) · [Báo cáo WristNav F3.4](../docs/EMBEDDED_BUILD.md#f34--ứng-dụng-rt-thread-tham-chiếu-v005) | Kiểm tra build và phân tích tĩnh. F4.0 tái build `eh-lb551_hcpu`, xác nhận `HDK_U4O5`, binary 538.736 B, CTest 4/4, web 14/14 trước khi merge PR #5. Không có bằng chứng mới về chạy trên 551-HDK vật lý hoặc M2351W1. |
