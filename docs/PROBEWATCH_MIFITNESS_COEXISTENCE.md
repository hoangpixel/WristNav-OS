# W0.11 — ProbeWatch và khả năng giữ Mi Fitness trên iPhone

20/12/2026 · Redmi Watch 5 Active M2351W1 · Global n65agl HyperOS V2.2.111 · 0 đồng

**NO-GO cho W1.0.** ProbeWatch báo cài được hai mặt trên đúng dòng máy và phiên bản. Chưa tìm thấy ca có đủ bằng chứng cho cả chuỗi iPhone đang ghép nối → phiên PC → trở lại cùng iPhone → đồng bộ, thông báo, cuộc gọi và gỡ mặt qua Mi Fitness. Chưa có đường cứu hộ đã xác minh khi mặt lỗi gây bootloop. Yêu cầu bảo toàn ghép nối là bắt buộc.

Chỉ đọc mã và tài liệu công khai. Không chạy ProbeWatch, công cụ xuất dữ liệu hay client Cloud. Không xem nội dung thư mục Mi Fitness, không dùng thông tin xác thực, không thay đổi máy tính, tài khoản hoặc đồng hồ. Không tạo BIN. Các kết quả thiết bị dưới đây do upstream báo cáo.

## Ba trạng thái cần theo dõi riêng

| Trạng thái | Ý nghĩa | Bằng chứng còn thiếu |
|---|---|---|
| Liên kết Xiaomi/Mi Fitness | Quan hệ của đồng hồ với ứng dụng và tài khoản. ProbeWatch mô tả vật liệu xác thực được tạo khi liên kết. [Xiaomi](https://www.mi.com/global/support/faq/details/KA-484663/) cảnh báo hủy liên kết khôi phục cài đặt gốc và xóa dữ liệu trên đồng hồ. | Giữ được xác thực ứng dụng chưa chứng minh trạng thái Bluetooth của iPhone còn nguyên. |
| Ghép nối Bluetooth | Bản ghi tin cậy giữa đồng hồ và từng máy. PC Linux dùng BlueZ và xác nhận ghép nối. Đây là thay đổi quan hệ tin cậy, kể cả khi chỉ định dùng PC tạm thời. | Chưa biết giới hạn lưu đồng thời bản ghi của PC và iPhone, khả năng thay thế bản ghi cũ hay tác động tới cấu hình cuộc gọi. |
| Kết nối và phiên ứng dụng | Kết nối radio đang hoạt động, kênh RFCOMM và phiên SPP v2 xác thực có vòng đời riêng. [Setup](https://cperales.github.io/probewatch/setup/) yêu cầu Bluetooth điện thoại tắt vì chỉ dùng một client tại một thời điểm. | Đóng phiên PC không đảm bảo tự nối lại iPhone. Chưa biết thời gian gián đoạn, đồng bộ bù hay khả năng nhận lại thông báo bị bỏ lỡ. |

Tài liệu chỉ hỗ trợ giả thuyết **luân phiên**. Không có căn cứ đề xuất đồng thời hai phiên. Nếu cần duy trì gọi và thông báo liên tục ngay trong lúc PC làm client, điều kiện của upstream đã không đáp ứng. W0.11 không thay đổi trạng thái Bluetooth để thử.

## Đọc mã và đối chiếu thực nghiệm

Mốc [ProbeWatch e0f9ef2](https://github.com/cperales/probewatch/tree/e0f9ef229ca84c3db47eab9c61b09f046383c563). [Hồ sơ thiết bị](https://github.com/cperales/probewatch/blob/e0f9ef229ca84c3db47eab9c61b09f046383c563/docs/device.md#L12-L30) nêu M2351W1, n65agl và bản 2.2.111. Tài liệu tham chiếu APK không phải bằng chứng thử với Mi Fitness iOS.

| Mốc | Bằng chứng và mức tin cậy | Kết luận |
|---|---|---|
| PC ghép với đồng hồ đang liên kết | [Mã ghép nối](https://github.com/cperales/probewatch/blob/e0f9ef229ca84c3db47eab9c61b09f046383c563/src/pair_watch.py#L30-L103) có nhánh trực tiếp bỏ qua khâu xóa bản ghi BlueZ cũ của nhánh quét. Cả hai vẫn yêu cầu ghép và thiết lập tin cậy trên PC. [Tài liệu phiên](https://github.com/cperales/probewatch/blob/e0f9ef229ca84c3db47eab9c61b09f046383c563/docs/session.md#L19-L24) báo nhánh trực tiếp giữ hiệu lực xác thực Mi Fitness. | Có cơ sở nghiên cứu liên kết còn hiệu lực. Lệnh xóa bản ghi của nhánh quét thuộc PC. Không có phép đo chứng minh đồng hồ giữ bản ghi iPhone sau khi thêm PC. |
| Xác thực ứng dụng | [Client](https://github.com/cperales/probewatch/blob/e0f9ef229ca84c3db47eab9c61b09f046383c563/src/xiaomi_client.py#L499-L573) mở RFCOMM, kiểm tra SPP v2, thiết lập phiên và trao đổi xác thực ứng dụng trước khi bật trạng thái mã hóa. | Cần quyền hợp lệ của chủ thiết bị, liên kết Mi Fitness hiện hữu và thông tin xác thực đúng liên kết. Ghép Bluetooth không đủ. Không có xác nhận Xiaomi hỗ trợ client này. Hoãn truy cập khóa. |
| Cài mặt thông thường | [Đo ngày 29/11/2026](https://github.com/cperales/probewatch/blob/e0f9ef229ca84c3db47eab9c61b09f046383c563/docs/watchface-installers.md#L36-L68) ghi nhận Light burst và Pip-Boy trên 2.2.111, gồm mặt tự tạo 246.872 byte. [Thử danh sách và chọn mặt](https://github.com/cperales/probewatch/blob/e0f9ef229ca84c3db47eab9c61b09f046383c563/docs/commands-tested.md#L19-L24) ghi nhận danh sách và phản hồi chọn mặt. | Bằng chứng phần cứng upstream. Không chứng minh cài được [WristNav V0.0.3](GEN2_PACKAGE_BUILDER.md) đang chỉ có JSON và khung rời. |
| Xác nhận thành công | [watchface_push](https://github.com/cperales/probewatch/blob/e0f9ef229ca84c3db47eab9c61b09f046383c563/src/mass_transfer.py#L224-L261) có thể tiếp tục khi thiếu phản hồi chuẩn bị. Khi truyền xong nhưng thiếu phản hồi cài cuối, hàm ghi log rồi vẫn trả ack của lớp truyền. | Phải phân biệt dữ liệu được nhận, hoàn tất cài, xuất hiện trong danh sách, kích hoạt, render ổn định và còn hoạt động sau khởi động. Không dùng riêng ack làm tiêu chí. |
| PC ngắt và nối lại | [disconnect](https://github.com/cperales/probewatch/blob/e0f9ef229ca84c3db47eab9c61b09f046383c563/src/xiaomi_client.py#L615-L633) đóng liên kết và xóa trạng thái phiên trong client. [reconnect](https://github.com/cperales/probewatch/blob/e0f9ef229ca84c3db47eab9c61b09f046383c563/src/mass_transfer.py#L119-L135) thử lại với cùng client PC. | Không có bước kiểm tra iPhone. Chưa xác minh tự kết nối lại hay kết nối lại thủ công không cần ghép mới. |
| Dữ liệu và chức năng iPhone | [FAQ Xiaomi](https://www.mi.com/uk/support/faq/details/KA-483511/) mô tả điều kiện kết nối, quyền nhận thông báo và cuộc gọi. [Thử nghiệm lệnh](https://github.com/cperales/probewatch/blob/e0f9ef229ca84c3db47eab9c61b09f046383c563/docs/commands-tested.md) ghi nhận đọc và thay đổi một số cài đặt. | Không có so sánh trước/sau về lịch sử sức khỏe, dữ liệu chờ đồng bộ, cài đặt, thông báo hay âm thanh cuộc gọi qua cùng iPhone. Không suy ra công cụ tự đổi các cài đặt này khi cài mặt. |
| Gỡ mặt | [ProbeWatch](https://github.com/cperales/probewatch/blob/e0f9ef229ca84c3db47eab9c61b09f046383c563/docs/watchface-installers.md#L115-L120) gỡ mục truyền dở trên máy còn đáp ứng. [Xiaomi](https://www.mi.com/uk/support/faq/details/KA-483511/) hỗ trợ gỡ mặt trong danh sách Local hoặc trên UI, trừ mặt mặc định. | Chưa xác minh Mi Fitness iOS liệt kê và gỡ được một mặt cài hoàn chỉnh từ PC, hay đồng bộ có ghi đè mặt đó không. Không suy ra gỡ được khi máy lặp reboot. |

Đối chiếu thêm thảo luận [#16](https://github.com/cperales/probewatch/issues/16), [#19](https://github.com/cperales/probewatch/issues/19), [#20](https://github.com/cperales/probewatch/issues/20) và [#21](https://github.com/cperales/probewatch/issues/21). Trong phạm vi đã rà chưa tìm thấy kiểm chứng toàn chuỗi iPhone. Không kết luận rằng ghép nối chắc chắn mất hoặc chắc chắn được giữ.

## iOS và điều kiện xác thực

**Quan sát của chủ thiết bị:** ứng dụng Files trên iPhone hiển thị thư mục Mi Fitness. Chỉ xác nhận thư mục hiện diện. Chưa kiểm tra tệp, phiên bản ứng dụng, khả năng xuất hoặc nội dung bên trong. Không yêu cầu người dùng cung cấp bản sao, ảnh thư mục hoặc bí mật.

| Phương án | Đánh giá | Quyết định |
|---|---|---|
| Xuất cục bộ do ứng dụng/iOS cho phép | [Apple File Sharing](https://support.apple.com/en-us/120403) giới hạn theo những gì ứng dụng chia sẻ. [xiaomi-band-ios-export 597568b](https://github.com/artyomxx/xiaomi-band-ios-export/tree/597568b79396d03a64ee5f57bcfa9ab2c98cbc4c) báo thử Smart Band 10 trên macOS. [CLI dữ liệu](https://github.com/artyomxx/xiaomi-band-ios-export/blob/597568b79396d03a64ee5f57bcfa9ab2c98cbc4c/band_export/cli_db.py) xử lý bản sao cục bộ. Dự án phân biệt xuất dữ liệu sức khỏe và khả năng đọc thông tin xác thực. | Ưu tiên đối chiếu tài liệu quyền xuất và phạm vi dữ liệu. Chưa chứng minh M2351W1, cùng bản Mi Fitness iOS hoặc Windows. Hoãn mọi xuất và truy cập thật. |
| Xiaomi Cloud | [Gadgetbridge](https://gadgetbridge.org/basics/pairing/huami-xiaomi-server/) mô tả công cụ cộng đồng cho một số thiết bị Mi Fitness. Không có bằng chứng đây là API do Xiaomi cấp cho WristNav hoặc đúng vùng tài khoản và model. | Chưa xác minh quyền truy cập, phạm vi dữ liệu tài khoản hay tác động phiên. NO-GO đăng nhập hoặc dùng công cụ. |
| Chuyển sang Android, reset, hủy liên kết, quên thiết bị, jailbreak | Vi phạm mục tiêu bảo toàn iPhone. [Xiaomi xác nhận hậu quả của unbind](https://www.mi.com/global/support/faq/details/KA-484663/). | Loại khỏi phương án. Không thay đổi tài khoản. |

Chỉ xem xét lại sau đồng ý riêng của chủ thiết bị và có phương án hợp lệ, giới hạn dữ liệu, tránh đưa thông tin xác thực hoặc sức khỏe vào công cụ chưa kiểm chứng, thư mục đồng bộ, log, CI hay Git. Hiện không cần bất kỳ dữ liệu cá nhân nào để kết luận NO-GO.

## Môi trường máy tính

| Hệ | Căn cứ | Mức hỗ trợ thực tế |
|---|---|---|
| Linux native | [Setup](https://github.com/cperales/probewatch/blob/e0f9ef229ca84c3db47eab9c61b09f046383c563/docs/setup.md#L3-L15) nêu Python hệ thống 3.10+, uv, BlueZ và công cụ SDP. [Transport](https://github.com/cperales/probewatch/blob/e0f9ef229ca84c3db47eab9c61b09f046383c563/src/spp_wire.py#L24-L51) dùng libc và cấu trúc socket RFCOMM kiểu Linux. | Hệ tham chiếu có bằng chứng tốt nhất. Cần adapter và stack hỗ trợ Bluetooth Classic SPP, BLE đơn thuần không đủ. Transport có thể mở socket qua libc dù Python thiếu hằng Bluetooth, không suy rộng cho toàn bộ script. PipeWire/WirePlumber thuộc thử âm thanh. |
| Windows native | [Microsoft](https://learn.microsoft.com/en-us/windows/uwp/devices-sensors/send-or-receive-files-with-rfcomm) cung cấp API RFCOMM riêng. Mã ProbeWatch dùng BlueZ và ABI Linux. | Dùng được cho Toolkit offline. Chưa xác minh chạy client nguyên bản. Cần đánh giá lớp transport và quản lý pairing riêng nếu muốn hỗ trợ native. |
| WSL 2 | [Microsoft USB/IP](https://learn.microsoft.com/en-us/windows/wsl/connect-usb) mô tả chuyển thiết bị USB cho Linux. | Không bảo đảm controller Bluetooth đang thuộc Windows xuất hiện trong BlueZ. Chưa xác minh driver kernel, RFCOMM, quyền và khả năng dùng adapter độc lập. Không chuyển controller của máy chủ. |

Không cài đặt, chạy thử transport, thay driver hoặc cấu hình. Linux là lựa chọn để so sánh mã nguồn, chưa duyệt thao tác ghép nối.

## Ma trận rủi ro và điều kiện mở lại

| Rủi ro | Mức tác động và bằng chứng | Điều kiện cần trước khi xét W1.0 |
|---|---|---|
| Thêm PC làm mất bản ghi iPhone | Cao, chưa rõ xác suất. Phiên độc quyền có thể làm gián đoạn thông báo và gọi. | Báo cáo độc lập đúng model, firmware và iOS ghi nhận giữ bản ghi ghép nối, không có yêu cầu ghép lại hoặc đổi tài khoản. Xác minh tự nối lại riêng với nối thủ công. |
| Mất hoặc thay đổi dữ liệu | Cao. Không có phép đo trước và sau. | Bằng chứng đã ẩn danh về lịch sử sức khỏe, đồng bộ bù không mất hoặc trùng, thông báo mới, gọi và định tuyến âm thanh hai chiều sau phiên. |
| Truyền dở hoặc mặt không xuất hiện trong Mi Fitness | Cao. Từng có trạng thái tiếp tục truyền tồn dư. | Bằng chứng riêng cho gói hợp lệ, mặt hiển thị ổn định, có trong Local và gỡ qua iPhone mà giữ mặt mặc định và không làm mất ghép nối. |
| ID còn hợp lệ nhưng render lỗi | Nghiêm trọng. [W0.10](WATCHFACE_RECOVERY_INVESTIGATION.md) chỉ xác minh nhánh thay thế khi tra ID thất bại. [xag](https://github.com/ooflet/Mi-Create/issues/140#issuecomment-6240001974) và [Tech HUD VI](https://github.com/khahdihdz/redmi-watch-5-active-tech-hud-vi/blob/45dd5e4a7bd95eee07433abdd465ddc877d4a5d3/docs/device-test.md) báo reboot. | Cần ca có sẵn cho thấy UI ổn định trở lại, khả năng gỡ và boot tiếp theo bình thường. Không cố tạo lỗi. |
| Reset lặp, khả năng xóa cấu hình, ghép nối hoặc dữ liệu | Nghiêm trọng. W0.10 thấy nhánh dọn danh sách RAM, xử lý vùng lưu trữ và yêu cầu reboot. Chưa xác định vùng nào bị xóa hay bảo toàn. Không đồng nhất với factory reset. | Phải chứng minh phục hồi bằng phần mềm vẫn giữ dữ liệu và ghép nối. Khởi tạo BLE sớm không bảo đảm đủ thời gian xác thực và gỡ. |
| Phải reset hoặc unpair mới phục hồi | Không chấp nhận. Nguy cơ xóa dữ liệu đã được Xiaomi xác nhận với hủy liên kết. | NO-GO bắt buộc nếu đây là điều kiện. |

**GO** lưu kết quả và đối chiếu bằng chứng công khai mới đã ẩn định danh. Ưu tiên một báo cáo trước/sau trên cùng iPhone và cùng phiên bản, không yêu cầu ai thử lại. **Tạm dừng** nếu chưa có dữ liệu mới. **NO-GO** lấy khóa, ghép PC, cài, gỡ thử, xuất BIN hoặc chuyển W1.0. Kể cả khi giải quyết coexistence, vẫn cần xác minh độc lập tương thích gói WristNav, đường cài, recovery và phê duyệt riêng của người dùng.
