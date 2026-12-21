# Lộ trình

## M2.4 — Đã nghiệm thu nghiên cứu RPK offline

Ngày 21/12/2026 chỉ mở lại [M2.4](RPK_FIRMWARE_COMPARISON.md) theo đầu mối từ ComfortableUnhappy69. Hai bản Global và India đều khởi tạo slot 20 trả 0. Chưa xác minh trạng thái khi nhận lệnh hoặc nguyên nhân 20/4 im lặng. Mốc đóng băng W0.19a bên dưới vẫn áp dụng cho các hướng khác. W1.0 và mọi triển khai thực tế giữ NO-GO.

Các phase M2.5a–M3.0 trong bảng lộ trình mới ở mức đề xuất, chưa triển khai. Mỗi phase cần được duyệt riêng. Việc nghiệm thu M2.4 không cho phép thử trên thiết bị.

## RESEARCH PAUSED — W0.19a

W0.19a đã hoàn thành và hợp nhất vào main qua [PR #40](https://github.com/hoangpixel/WristNav-OS/pull/40). Đóng băng W0.19b–d. W1.0 giữ NO-GO. W2.0 Notification Navigation chỉ là phương án dự phòng. Các đề xuất trong báo cáo trước đây được giữ để tra cứu. Không có phase tiếp theo đang triển khai.

### Điều kiện xem xét mở lại

Chỉ đề xuất tiếp tục khi có ít nhất một đầu mối kỹ thuật mới có thể kiểm chứng trên Redmi Watch 5 Active M2351W1, Global HyperOS V2.2.111.

- Xiaomi công bố SDK hoặc API phù hợp.
- ProbeWatch xác nhận ứng dụng hoặc mặt đồng hồ lập trình được chạy trên đúng model.
- Có giao diện được hỗ trợ để nhận dữ liệu tùy chỉnh từ iPhone.
- Có bằng chứng về hiển thị bản đồ thời gian thực trên HyperOS gốc.
- Có quy trình triển khai và phục hồi an toàn bằng phần mềm không cần factory reset.
- Cộng đồng cung cấp phản hồi kỹ thuật hữu ích có thể đối chiếu.

Mỗi phương án triển khai thực tế vẫn cần đánh giá và phê duyệt riêng, bảo toàn HyperOS, Mi Fitness, ghép nối iPhone và dữ liệu người dùng.

## Lịch sử và kết quả nghiên cứu

Từ M0, mục tiêu là giữ Xiaomi HyperOS gốc. Dự án đã khảo sát cả ứng dụng riêng và mặt đồng hồ. W0.4 tạm dừng ở NO-GO cho thiết bị thật. Baseline firmware V0.0.6 (`556ffb8`) được bảo lưu. Phát triển firmware thay thế và thử phần cứng theo nhánh F tạm dừng.

**Áp dụng cho mọi phase từ P0.** Giữ nguyên HyperOS, ứng dụng gốc và kết nối Mi Fitness. Chỉ nghiên cứu offline cho đến khi xác minh cả triển khai và phục hồi an toàn qua phần mềm được hỗ trợ, ưu tiên Bluetooth và OTA. Loại mọi can thiệp phần cứng, kể cả để cứu máy. Các đề xuất cũ trái với [ràng buộc toàn dự án](../AGENTS.md) đã hết hiệu lực. Nếu không có phương án phù hợp, dừng ở NO-GO.

| Phase | Đầu ra | Trạng thái |
|---|---|---|
| F0 | Hồ sơ tài liệu, ma trận bằng chứng, GO/NO-GO và chi phí | Hoàn tất ngày 18/12/2026. Commit F0 trên `main` của kho Private. Chi phí 0 đồng. |
| F1 | Hồ sơ SiFli/BSP, đường triển khai được hỗ trợ và cổng phục hồi stock | Hoàn tất nghiên cứu. Commit F1 trên `main`. NO-GO cho thiết bị thật. Chi phí 0 đồng. |
| F2 | Simulator offline V0.0.2 cho màn hình 320 × 385 với dữ liệu và thao tác giả lập | GO cho người dùng kiểm thử giao diện. Chi phí 0 đồng. |
| F2.1 | Chế độ Sáng, Tối và Tự động cho simulator V0.0.2.1 | Người dùng đã nghiệm thu. PR #1 đã merge. |
| F3.1 | Lõi dẫn đường C++17 V0.0.3 và dữ liệu kiểm thử dùng chung với simulator | Hoàn tất build và kiểm thử host Windows x64. Debug và Release đều đạt 2/2 CTest. Chi phí 0 đồng. |
| F3.2 | Native LVGL Simulator V0.0.3.1 cho Windows dùng Navigation Core C++17 | GO cho kiểm thử giao diện. Build Release, 3/3 CTest và 14/14 test web đạt. Chi phí 0 đồng. |
| F3.2.1 | Tăng diện tích sơ đồ và thêm Map Focus cho native V0.0.3.2 | Người dùng nghiệm thu. PR #3 đã merge. |
| F3.3 | Build SDK tham chiếu 551-HDK và cross-compile Navigation Core trên Cortex-M33 | Hoàn tất build offline. GO cho phương án tham chiếu. NO-GO cho M2351W1. Chi phí 0 đồng. [Báo cáo](EMBEDDED_BUILD.md). |
| F3.4 | V0.0.5 tích hợp Navigation Core, Map Projection và LVGL Watch Renderer với RT-Thread | Build lại ARM, CTest 4/4 và web 14/14 đạt trước khi merge PR #5. Đóng băng giao diện và Core trong F4.0. [Báo cáo](EMBEDDED_BUILD.md#f34--ứng-dụng-rt-thread-tham-chiếu-v005). |
| F4.0 | Nhận dạng phần cứng và đánh giá triển khai trên M2351W1 / 2.2.111 | Xiaomi và ảnh mẫu hướng đến SF32LB523. GO nhận dạng thụ động. NO-GO nạp firmware. Chi phí 0 đồng. [Ma trận](FEASIBILITY.md#f40--ma-trận-triển-khai-trên-m2351w1--22111). |
| F4.1 | V0.0.6 port tham chiếu SF32LB523 và xác minh nhận dạng thiết bị | Hello World và WristNav đã build/link cho `eh-lb523_hcpu` và `eh-lb523_dual_hcpu`. CTest 4/4, web 14/14. Chọn target 523 đơn làm mặc định. Người dùng xác nhận M2351W1, HyperOS V2.2.111 và đầu vào 5 V DC tối đa 1 A. Chi phí 0 đồng. [Kết quả port](EMBEDDED_BUILD.md#f41--port-tham-chiếu-sf32lb523-v006). |
| F4 thử phần cứng | Khởi động tối giản và kiểm tra phục hồi trên thiết bị đích | NO-GO. Cần bằng chứng đúng PCB, đường nạp được hỗ trợ, xác thực và đường cứu hộ stock, sau đó trình duyệt riêng. |
| F4.2 | Đối chiếu chứng nhận, custom boot và metadata recovery | Baseline V0.0.6 ở `556ffb8` đã merge qua PR #7 sau kiểm thử. Chi phí 0 đồng. NO-GO triển khai M2351W1. Chờ duyệt bản nháp liên hệ hãng. [Báo cáo F4.2](DEPLOYMENT_INVESTIGATION.md). |
| M0 | Khả năng triển khai app riêng trên stock HyperOS M2351W1 / V2.2.111 | Hoàn tất nghiên cứu. GO cho Hello WristNav trong simulator Vela sau khi duyệt. NO-GO cho cài app hoặc truyền dữ liệu trên máy đích. Chi phí 0 đồng. [Báo cáo M0](STOCK_MINI_APP_FEASIBILITY.md). |
| M1 | Hello WristNav V0.0.1 trong simulator Vela chính thức | GO cho nghiệm thu RPK debug và giao diện emulator 320 × 385. NO-GO cho M2351W1. Chi phí 0 đồng. [Báo cáo M1](HELLO_WRISTNAV_VELA.md). |
| M2.1 | Đối chiếu runtime QJS trên OTA stock M2351W1 / V2.2.111 | Đã xác minh nguồn và giải nén OTA Global để kiểm tra chuỗi QJS, GUI và danh mục ứng dụng. NO-GO cho PoC đóng gói và thử trên đồng hồ. Chờ phản hồi Xiaomi về SDK hoặc app mẫu đúng model. Chi phí 0 đồng. [Báo cáo M2.1](QJS_RUNTIME_RESEARCH.md). |
| M2.2 | Truy vết phản hồi cài đặt RPK trên Global V2.2.111 | Dựng lại bảng khởi tạo RAM. Slot 20 trả 0 và hàm gọi có nhánh tạo status 1. GO đối chiếu offline, NO-GO thử cài trên M2351W1. Chi phí 0 đồng. [Báo cáo và bản nháp tiếng Anh](RPK_INSTALL_HANDLER_RESEARCH.md). |
| M2.3 | Khởi tạo và đăng ký handler trên Global V2.2.111 | Tái lập bảng bằng mô hình lệnh Thumb. Xác định callback chung tách khỏi slot 20. Giá trị lúc chạy và nguyên nhân 20/4 im lặng còn mở. GO đối chiếu offline khi có dữ liệu mới, NO-GO thử trên đồng hồ. Chi phí 0 đồng. [Báo cáo M2.3](RPK_RUNTIME_REGISTRATION_RESEARCH.md). |
| M2.4 | [So sánh firmware, phản hồi 20/4 và đăng ký runtime](RPK_FIRMWARE_COMPARISON.md) | Đã nghiệm thu đối chứng n65agl 2.2.111 với n65ain 3.3.121 và mô hình chờ phía client. Chưa xác minh hỗ trợ RPK trên thiết bị. |
| M2.5a | Independent Evidence Review | Đề xuất. Chờ kết quả tái lập độc lập hoặc OTA n65agl khác có nguồn và checksum xác minh được. |
| M2.5b | Client Response Validation | Chờ ghi chép 20/4 đã ẩn danh có phiên bản client, thời điểm giải mã và kết quả trước, sau lọc. |
| M2.5c | Supported Runtime Compatibility | Chờ tài liệu hoặc bằng chứng đúng model và build về loader, API và vòng đời RPK được hỗ trợ. |
| M2.6 | iPhone Data Transport | Đề xuất khi xác minh được runtime và có đầu mối về kênh iOS được hỗ trợ, giữ nguyên Mi Fitness và ghép nối. |
| M3.0 | Native WristNav Application | Đề xuất dài hạn. Cần bằng chứng tương thích, truyền dữ liệu, cài đặt và phục hồi an toàn không reset. |
| P0 | Đánh giá bổ sung WristNav vào HyperOS gốc | GO duy trì stock. NO-GO cài RPK hoặc triển khai firmware sửa đổi hay thay thế. Chờ bằng chứng về runtime, đường triển khai được hỗ trợ và phục hồi. Chi phí 0 đồng. [Ma trận P0](MODIFIED_STOCK_HYPEROS_FEASIBILITY.md). |
| W0 | Mặt dẫn đường động trên HyperOS gốc | GO đối chiếu bố cục tĩnh offline. NO-GO cho PoC mặt động và thử trên máy. Thiếu API dữ liệu iPhone tới mặt, xử lý hết hạn cục bộ và phục hồi an toàn nếu mặt lỗi. Chi phí 0 đồng. [Ma trận W0](DYNAMIC_WATCHFACE_FEASIBILITY.md). |
| W0.1 | Tái lập mặt ảnh tĩnh ProbeWatch bằng đồ họa WristNav | GO offline. Bản DEMO 320 × 385 khớp 246.872 byte với bộ tạo ProbeWatch trên cùng hình. Giờ, pin và chỉ dẫn cố định. NO-GO cài đặt. Chi phí 0 đồng. [Công cụ và kết quả](WATCHFACE_REPRODUCTION.md). |
| W0.2 | Widget giờ, ngày và pin | GO cho [xem trước V0.0.2 trên máy tính](../watchface/widgets.html), 17/17 kiểm tra đạt. Pin mô phỏng. Có mẫu đối chiếu giờ và ngày, chưa đủ căn cứ đóng gói động hoặc nhận dữ liệu iPhone. NO-GO cài đặt. Chi phí 0 đồng. [Báo cáo](DYNAMIC_WIDGET_RESEARCH.md). |
| W0.3 | [Đối chiếu gói động](DYNAMIC_WATCHFACE_PACKAGE.md) | GO kiểm tra offline hai cặp 3651, có pin và tháng. NO-GO xuất V0.0.3, nhận dữ liệu iPhone hoặc cài đặt. Cần compiler có quyền dùng và kiểm chứng ảnh nén. 0 đồng. |
| W0.4 | [Compiler Gen2 và ảnh](GEN2_COMPILER_VALIDATION.md) | Đã đối chiếu EasyFace 4.22 và Mi Create cùng SHA-256. Khớp bảng màu nền và preview. NO-GO chạy compiler, tạo V0.0.3 và thử thiết bị. Chờ quyền dùng độc lập, cách ly và phục hồi an toàn. 0 đồng. |
| W0.5 | [Decoder ảnh Gen2 độc lập](GEN2_ASSET_DECODER.md) | Tech HUD VI khớp 337.348/337.348 pixel RGBA. Two Skies có 49 khung hai dải, thiếu PNG nguồn. GO nghiên cứu encoder ảnh offline sau duyệt. NO-GO triển khai. 0 đồng. |
| W0.6 | [Mã hóa ảnh Gen2](GEN2_IMAGE_ENCODER.md) | 13 ảnh WristNav, 170.304 pixel khớp sau chuẩn hóa. GO W0.7 kiểm tra gói chỉ đọc sau nghiệm thu. NO-GO đồng hồ và dẫn đường realtime. 0 đồng. |
| W0.7 | [Validator gói Gen2 chỉ đọc](GEN2_PACKAGE_VALIDATOR.md) | 3 gói WARNING, 1.375/1.403 khung PASS. GO W0.8 giới hạn ở mô hình và từng phần sau duyệt. NO-GO xuất gói cài đặt, đồng hồ và dẫn đường realtime. 0 đồng. |
| W0.8 | [Bố trí tài nguyên Gen2](GEN2_PACKAGE_BUILDER.md) | JSON V0.0.3 và 29 khung rời, 290.400 pixel khớp. GO W0.9 sau nghiệm thu. NO-GO xuất BIN và triển khai. 0 đồng. |
| W0.9 | [Independent Offline Watchface Renderer](GEN2_OFFLINE_RENDERER.md) | Đã khớp 115 ảnh, 14.168.000 pixel. GO W0.10 sau duyệt. Đọc mô hình W0.8, render tài nguyên và widget theo cấu trúc đã xác minh. Mô phỏng giờ, ngày, pin và các trạng thái biên. So sánh pixel với bố cục mong đợi. Kết quả simulator không xác nhận tương thích firmware thật. |
| W0.10 | [Watchface Recovery Investigation](WATCHFACE_RECOVERY_INVESTIGATION.md) | Đã xác minh tĩnh nhánh ID không khớp và bộ đếm reset có điều kiện. Chưa xác minh phục hồi giữ ghép nối. NO-GO triển khai. Sau W0.9 và trước mọi thử nghiệm phần cứng. Phân tích offline firmware stock Global V2.2.111 đã xác minh. Nghiên cứu kích hoạt, lưu mặt đang chọn, fallback về mặt mặc định, lỗi render và boot loop. Xác định thời điểm khởi tạo Bluetooth so với tải watchface. Đối chiếu bằng chứng thực tế từ xag, Tech HUD VI, Xiaomi và ProbeWatch. Đánh giá khả năng gỡ mặt lỗi mà giữ ghép nối và Mi Fitness. Không cố tình gây lỗi trên đồng hồ. |
| W0.11 | [ProbeWatch Installation & Mi Fitness Coexistence](PROBEWATCH_MIFITNESS_COEXISTENCE.md) | Đã đối chiếu offline. ProbeWatch báo cài mặt thường trên Linux. Chưa có bằng chứng giữ ghép nối iPhone, tự kết nối lại, đồng bộ và gỡ qua Mi Fitness. [Xuất cục bộ](https://github.com/artyomxx/xiaomi-band-ios-export) mới có báo cáo Smart Band 10. [Cloud](https://gadgetbridge.org/basics/pairing/huami-xiaomi-server/) và [yêu cầu PC](https://cperales.github.io/probewatch/setup/) chưa xác lập đường triển khai an toàn. Hoãn truy xuất khóa thật. Không kết nối, reset, unpair, Forget This Device, jailbreak, đổi tài khoản hoặc chuyển sang Android. |
| W0.12 | [Bootloop Recovery Deep Investigation](BOOTLOOP_RECOVERY_DEEP_INVESTIGATION.md) | Đã truy vết offline. Nhánh reset yêu cầu xóa sector liên kết cục bộ và có đường ghi mặc định dữ liệu ngày. Chưa xác minh fallback an toàn hoặc bảo toàn ghép nối iPhone. NO-GO. |
| W0.13 | [Stock Watchface Compatibility & Safe Activation](STOCK_WATCHFACE_COMPATIBILITY.md) | Phase dự phòng khi chưa xác minh recovery an toàn. Đã đối chiếu metadata và kiểm tra trước kích hoạt. Chưa có BIN stock đủ xuất xứ hoặc bằng chứng cài cách ly. NO-GO truyền thử. |
| W0.14a | [Official Mi Fitness Album Watchface](MIFITNESS_ALBUM_WATCHFACE.md) | Hoàn thành nghiên cứu ảnh nền và mô phỏng offline. Chưa thử iPhone hoặc đồng hồ. BIN tùy chỉnh và ProbeWatch tiếp tục NO-GO. |
| W0.14b | Stock-based Watchface Asset Replacement | Tạm hoãn. Chỉ xem xét khi có mẫu stock hợp lệ và quyền sử dụng phù hợp để thay tài nguyên. |
| W0.14c | [Official Album Watchface Dynamic Update Investigation](ALBUM_WATCHFACE_DYNAMIC_UPDATE.md) | Đã đo năm lịch offline. Chưa xác minh API đổi ảnh và tự ẩn chỉ dẫn cũ. NO-GO cập nhật Album thật. |
| W0.15a | [Scriptable Watchface Runtime](SCRIPTABLE_WATCHFACE_RUNTIME.md) | Đã đối chiếu EasyFace, MiWatchEmulator và 39 widget NON LUA profile 3651. Chưa xác minh runtime mặt QJS/Lua hoặc nhập BIN qua Mi Fitness iOS. NO-GO triển khai. |
| W0.16a | [Native HyperOS Navigation Discovery](NATIVE_NAVIGATION_DISCOVERY.md) | Đã nghiệm thu. Hai bảng cùng 61 ID, thiếu amap và navigation. AutoNavi có trong xử lý thông báo. Chưa xác minh ứng dụng dẫn đường gốc. |
| W0.16b | Native Navigation Data Transport | NO-GO. Chỉ mở lại khi có điểm vào dẫn đường hoặc giao diện nhận tuyến có bằng chứng cho Active Global. |
| W0.16c | Native Navigation Offline PoC | Chưa mở. Cần đích nhận, định dạng và vòng đời cập nhật đã xác minh từ W0.16b. Chỉ dùng dữ liệu giả lập. |
| W0.16d | Mi Fitness Coexistence & Safety Validation | Chưa mở. Cần kiểm chứng an toàn chỉ dẫn hết hạn, bảo toàn ghép nối iPhone, tài khoản Xiaomi, dữ liệu sức khỏe, đồng bộ, cuộc gọi và thông báo. Không tự mở thử nghiệm thiết bị. |
| W0.15b | iPhone Navigation Data Transport | Tạm hoãn. Chưa xác minh runtime mặt đồng hồ tương thích. |
| W0.15c | Scriptable Realtime Map Renderer | Tạm hoãn cùng W0.15b. Cần chứng cứ mới đủ để mô hình hóa giao diện tương thích. |
| W0.17a | [Official Phone Migration & iPhone Reconnection Investigation](ANDROID_ASSISTED_PHONE_MIGRATION.md) | Xiaomi mô tả chuyển cùng tài khoản. Có đường xóa bond BLE và chưa xác minh phục hồi không reset hoặc quay lại iPhone nguyên trạng. NO-GO thử thật. |
| W0.17b | [Mi Fitness Mod & EasyFace Compatibility](MIFITNESS_MOD_COMPATIBILITY.md) | Đã đối chiếu offline. Có kho ứng dụng cho một số model, thiếu Active trong cả hai bộ chọn. Chưa xác minh APK, thực thi ứng dụng hay giữ nội dung sau chuyển máy. NO-GO mở W0.17c và thử thật. |
| W0.17c | Android Assisted Deployment Feasibility | Chưa mở. Mô hình và quy trình offline qua Redmi Note 9 Pro, dùng lại Gen2 Toolkit và phương thức có đối chứng upstream. Chưa cho phép cài hoặc chuyển máy thật. |
| W0.17d | iPhone Reconnection & Installed Content Persistence | Chưa mở. Xác minh trở lại Mi Fitness chính thức trên iPhone không reset, không mất dữ liệu, giữ mặt và ứng dụng đã cài, khôi phục dịch vụ. Đánh giá riêng kênh nhận dẫn đường từ WristNav iOS. |
| W0.18a | iOS Bluetooth & Interconnect Investigation | Chưa mở. Toàn bộ W0.18 cần W0.17 chứng minh cài, thực thi ứng dụng, còn chạy sau khi quay lại iPhone và có đầu mối giao tiếp. Mặt Gen2 thường chưa đủ. Đối chiếu Core Bluetooth, Interconnect, API runtime và khả năng dùng cùng Mi Fitness. |
| W0.18b | Realtime Navigation Transport Protocol | Chưa mở. Ưu tiên vector thay vì truyền ảnh liên tục. Vị trí, hướng di chuyển, polyline, khoảng cách, tốc độ, ETA, mã phiên, revision tuyến, sequence number và thời hạn hiệu lực. |
| W0.18c | Navigation Core & Map Projection Integration | Chưa mở. Tái sử dụng Navigation Core C++17, Map Projection, simulator và WristNav iOS. Điều chỉnh theo runtime đã xác minh và kiểm thử offline 320 × 385. |
| W0.18d | Realtime Stability & Mi Fitness Coexistence | Chưa mở. Kiểm tra độ trễ, mất kết nối, mất GPS, gói sai thứ tự, tính lại tuyến, hết hạn chỉ dẫn, RAM và pin. Giữ HyperOS, Mi Fitness chính thức trên iPhone, tài khoản Xiaomi, sức khỏe, cuộc gọi và thông báo. |
| W1.0 | Thử nghiệm Gen2 trên thiết bị | NO-GO. Chỉ xem xét sau W0.10–W0.13 và W0.17 khi đã chứng minh tương thích, cài đặt, phục hồi an toàn bằng phần mềm không reset và quay lại iPhone. Cần giữ tài khoản, ghép nối, sức khỏe, đồng bộ, thông báo và gọi. Bộ đếm reset không bảo đảm recovery. Thay bond là thay đổi ràng buộc cần duyệt riêng. Mọi thử nghiệm thực tế phải được người dùng phê duyệt riêng. |
| W0.19a | [Gen2 Dynamic Data Source Investigation](GEN2_DYNAMIC_DATA_SOURCE.md) | Hoàn thành, đã merge PR #40. Đã đối chiếu 40 mục và 82 liên kết. Có callback chọn ảnh sẵn có, chưa có nguồn tùy chỉnh hoặc giao diện thay ảnh phù hợp. NO-GO tiếp tục W0.19. |
| W0.19b | In-memory Display Asset Update Investigation | Đóng băng. Cần bằng chứng mới từ W0.19a về giao diện cập nhật được hỗ trợ trên Active, không cài lại mặt. |
| W0.19c | Gen2 Realtime Navigation Offline PoC | Đóng băng. Chỉ xét khi W0.19b xác nhận đích nhận, vòng đời bộ đệm và khả năng cập nhật phù hợp. |
| W0.19d | iOS Data Transport, Expiration & Mi Fitness Coexistence | Đóng băng. Cần kết quả PoC W0.19c đủ giá trị. Xác minh kênh iOS, hết hạn phía đồng hồ và bảo toàn Mi Fitness. |
| W2.0 | Notification Navigation | Dự phòng, chưa mở. Đánh giá offline thông báo iOS qua chức năng sẵn có, khả năng cập nhật, thu hồi và rủi ro chỉ dẫn cũ khi mất kết nối. Giữ nguyên Mi Fitness. |
| W2.1 | Realtime Navigation on Stock HyperOS | Chưa mở. Cần tự ẩn chỉ dẫn hết hạn phía hiển thị ngay cả khi iPhone ngừng gửi. |
| CI0–CI2 | [Kiểm thử trên máy tính](CI_SETUP.md) | Kiểm tra C++17, JavaScript, simulator và Markdown khi push hoặc mở PR vào main. |
| CI3 | Hợp nhất M2.2–W0.4 theo thứ tự #12–#19 | Giữ quy tắc P0. Yêu cầu PASS watchface từ #16 và kiểm tra widget W0.2 riêng. CI4 chờ duyệt. |
| F5 | Giao diện, rung, cảm ứng, quản lý nguồn | Phụ thuộc F4. |
| F6 | Protocol dẫn đường với iPhone, xử lý dữ liệu cũ và mất kết nối | Phụ thuộc F4. |
| F7 | Kiểm thử thực tế, ổn định, nghiệm thu | Chưa bắt đầu. |

## Đề xuất F2 — mô hình dẫn đường offline

Phạm vi đã duyệt được triển khai trong [simulator/index.html](../simulator/index.html). Simulator chạy trực tiếp từ tệp cục bộ trên Windows và có bộ điều khiển bên ngoài mặt đồng hồ. Hướng dẫn mở và dùng nằm trong [README](../README.md).

| Nghiệm thu F2 | Bằng chứng kiểm thử |
|---|---|
| Mặt đồng hồ và dẫn đường có khung 320 × 385 | Đo kích thước khung ở tỷ lệ desktop trong Edge. Ở cửa sổ hẹp, khung thu nhỏ theo tỷ lệ để vừa trang. |
| Năm kiểu chỉ dẫn, khoảng cách, ETA và tiến độ | Kiểm thử logic và thao tác trong Edge. Sơ đồ tuyến chia theo độ dài đường đi và di chuyển điểm hiện tại. |
| Tính lại tuyến, mất GPS, mất kết nối, đến nơi, chỉ dẫn hết hạn | Kiểm thử màn hình trạng thái và tuyến thay thế. Các trường chỉ dẫn được ẩn và xóa trong trạng thái tạm dừng hoặc hết hạn. |
| Gói đến trễ hoặc sai thứ tự | Kiểm thử gói trễ 16 giây và hết hạn từ 15 giây trong Edge. [Bộ kiểm thử trình duyệt](../tests/simulator.html) cũng kiểm tra thứ tự gói. |
| Tên đường tiếng Việt dài | Kiểm tra trong Edge với kịch bản **Đi thẳng**. Tên đường giới hạn hai dòng và các trường bên dưới vẫn nằm trong khung. |
| Chạm, nút vật lý và rung | Kiểm thử thao tác chuyển mặt đồng hồ và phản hồi rung trực quan. |

Ngân sách F2 thực tế **0 đồng**. Các phép thử xác nhận hành vi mô phỏng. Hỗ trợ BSP, Bluetooth, boot, ngoại vi, pin và sạc của M2351W1 vẫn phụ thuộc kết quả kiểm chứng trên phần cứng. [Quyết định F1](FEASIBILITY.md#f1--quyết-định-deployment-và-recovery) · [Cổng phục hồi](RECOVERY_PLAN.md).

## F3.1 — Embedded Navigation Core

Simulator F2.1 đã đạt lại 14/14 bài kiểm thử trên Edge trước khi merge. Lõi C++17 và dữ liệu đối chiếu mới nằm trong thư mục `navigation` và `tests/navigation`. Kiểm tra JavaScript từ logic thật của simulator đạt **36 phép đối chiếu qua 3 kịch bản chung**. Các fixture riêng cho C++ kiểm tra revision tuyến, hành vi khi nối lại, tên UTF-8, biên bộ nhớ và dữ liệu không hợp lệ.

Trên Windows x64 với MSYS2 UCRT64, GCC/G++ 16.2.0 Rev7, CMake 4.5.1 và Ninja 1.13.2, cả Debug và Release đều build C++17 và đạt 2/2 CTest. C++ đạt cùng 36 phép kiểm tra dùng chung, thêm 23 phép kiểm tra fixture riêng và các bài kiểm tra biên. Lõi đo được **192 byte**, snapshot **164 byte**, trong giới hạn 256 và 192 byte tương ứng. Ngân sách F3.1 thực tế **0 đồng**. Kiểm chứng trên M2351W1 và tích hợp SDK/LVGL vẫn ở ngoài phạm vi F3.1. [API và cách kiểm thử](../README.md#lõi-dẫn-đường-c17) · [Dữ liệu kiểm thử chung](../tests/navigation/cases.tsv).

## F3.2 — Native LVGL Simulator

Nghiệm thu desktop gồm khung đồng hồ 320 × 385, ba chế độ màu, chuỗi tiếng Việt dài, đổi theme khi đang chạy tuyến, các trạng thái mất dữ liệu, thao tác chạm/nút và phản hồi rung trực quan. Kiểm thử tự động kiểm tra font Noto Sans, sự kiện SDL và snapshot từ lõi C++17. Số liệu RAM và kích thước executable là kết quả Windows x64. Kiểm chứng trên board và tích hợp SiFli SDK hoặc RT-Thread còn để ngỏ. [Build, cách chạy và kết quả Windows](../README.md#chạy-native-simulator-trên-windows).
