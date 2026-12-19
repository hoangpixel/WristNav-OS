# W0 — Mặt đồng hồ dẫn đường động trên HyperOS gốc

**19/12/2026 · Redmi Watch 5 Active M2351W1 · HyperOS V2.2.111 · Mẫu OTA Global n65agl · 0 đồng**

**NO-GO cho mặt WristNav dẫn đường động, kể cả PoC đóng gói theo thiết bị.** Xiaomi xác nhận một số mặt có thể hiển thị dữ liệu trực tiếp từ hệ thống. Chưa xác minh được nguồn dữ liệu do WristNav cung cấp, đường truyền từ iPhone đến mặt đồng hồ, hoặc cách tự ẩn chỉ dẫn đã cũ. Chưa có quy trình phục hồi an toàn nếu mặt tự tạo làm máy khởi động lại liên tục.

**GO giới hạn** cho đối chiếu tài liệu và đánh giá bố cục ảnh tĩnh 320 × 385 trên máy tính. Một ảnh có mũi tên và tên đường cố định chỉ minh họa giao diện. Không tạo mặt thử nghiệm, gửi tệp hay thay đổi đồng hồ trong W0.

## Phạm vi và mức bằng chứng

W0 dựa trên [P0 tại 6fccc43](https://github.com/hoangpixel/WristNav-OS/pull/14). Giữ [quy tắc toàn dự án](../AGENTS.md), HyperOS, Mi Fitness, ghép nối, ứng dụng gốc và V0.0.6. Máy người dùng đã xác nhận model và phiên bản. Global là nhánh của **mẫu OTA**. Chưa xác nhận vùng trên máy người dùng hoặc đồng nhất từng byte với [máy ProbeWatch](https://github.com/cperales/probewatch/blob/e0f9ef229ca84c3db47eab9c61b09f046383c563/docs/device.md).

- **Hãng** xác nhận tính năng cho tên sản phẩm hoặc nền tảng được nêu. FAQ sản phẩm không khóa riêng bản Global 2.2.111.
- **Máy thật upstream** là phép đo do ProbeWatch báo cáo, có ghi bản firmware. **Tĩnh** là dấu vết trong ảnh OTA hoặc ứng dụng điện thoại. **Cộng đồng** là báo cáo chưa đủ thông tin nhận dạng. W0 không thử trên phần cứng.
- Đã đối chiếu [ProbeWatch e0f9ef2](https://github.com/cperales/probewatch/commit/e0f9ef229ca84c3db47eab9c61b09f046383c563), [#16](https://github.com/cperales/probewatch/issues/16), [#19](https://github.com/cperales/probewatch/issues/19), [#20](https://github.com/cperales/probewatch/issues/20#issuecomment-7867817127) và [#21](https://github.com/cperales/probewatch/issues/21). Chưa có phản hồi kiểm chứng mới sau [bài M2.2](https://github.com/cperales/probewatch/issues/20#issuecomment-7868106674). M2.4 vẫn đóng băng.

## Mặt nào thực sự cập nhật dữ liệu?

| Loại | Bằng chứng mạnh nhất | Quyết định cho WristNav |
|---|---|---|
| Ảnh tĩnh hoặc nền album | [Xiaomi](https://www.mi.com/global/support/faq/details/KA-484713/) cho chọn ảnh nền, kiểu và vị trí đồng hồ số. Phần giờ có thể chạy trong khi nội dung ảnh đứng yên. [ProbeWatch](https://github.com/cperales/probewatch/blob/e0f9ef229ca84c3db47eab9c61b09f046383c563/docs/watchface-installers.md#L51-L68) báo cài thành công mặt có sẵn và mặt tự tạo trên 2.2.111 ngày 29/11/2026. | **GO** minh họa tĩnh offline. **NO-GO** dùng ảnh làm chỉ dẫn đang có hiệu lực. |
| Dữ liệu hệ thống ngay trên mặt | [Xiaomi](https://www.mi.com/global/support/faq/details/KA-491274/) xác nhận một số mặt hiển thị nhịp tim trực tiếp khi bật theo dõi liên tục. ProbeWatch mô tả các ô dữ liệu như giờ, pin và thời tiết. [Danh sách trên 2.2.111](https://github.com/cperales/probewatch/blob/e0f9ef229ca84c3db47eab9c61b09f046383c563/docs/commands-tested.md#L19-L24) có tên “Dynamic data”. | **GO** công nhận có trường cập nhật sẵn ở cấp sản phẩm. Tên mặt không chứng minh khả năng lập trình. **NO-GO** cho trường dẫn đường tùy ý. |
| Thẻ widget khi vuốt ngang | [Xiaomi](https://www.mi.com/ph/support/faq/details/KA-484725/) cho người dùng sắp xếp và chọn mục có sẵn. [Bảng đo ProbeWatch](https://github.com/cperales/probewatch/blob/e0f9ef229ca84c3db47eab9c61b09f046383c563/docs/commands-tested.md#L7-L23) ghi số màn và thành phần widget ở các dòng không gắn phiên bản riêng, mặc định là **2.2.110**. | Thẻ vuốt ngang là màn riêng. Chưa thấy API cho app iPhone đăng ký thẻ hoặc ô dữ liệu mới trên mặt chính. **NO-GO**. |
| Mặt có JavaScript/QuickJS | [ProbeWatch](https://github.com/cperales/probewatch/blob/e0f9ef229ca84c3db47eab9c61b09f046383c563/docs/dynamic-app.md#L13-L26) phân biệt thư mục mặt JS, AOD và ứng dụng. OTA có chuỗi đường dẫn tương ứng với mặt JS. Tên loại ô JS có trong phân tích APK Android. | **NO-GO**. Thiếu mẫu chạy ghi rõ model và phiên bản, định dạng được hỗ trợ, điểm vào, API vẽ và sự kiện vòng đời của mặt. |
| Mặt có Lua | Tìm thấy tên loại ứng dụng Lua trong OTA. [Phân tích APK 9.8.348i](https://github.com/cperales/probewatch/blob/e0f9ef229ca84c3db47eab9c61b09f046383c563/docs/watchface-installers.md#L57-L60) có tên loại ô Lua. | **NO-GO**. Chưa xác minh được trình nạp, engine, gói mẫu hoặc API Lua dành cho mặt trên máy đích. |

Hoạt ảnh dựng sẵn có thể thay đổi theo thời gian mà không nhận dữ liệu tuyến. Một ô hiển thị giá trị do hệ thống tính cũng có thể hoạt động hoàn toàn bằng mã có sẵn. WristNav cần một nguồn dữ liệu bên ngoài được hỗ trợ và cơ chế kiểm tra độ mới, dù dùng widget hay script.

### Kiểm tra tĩnh W0

Đọc lại [mẫu M2.1](QJS_RUNTIME_RESEARCH.md) cục bộ, 3.452.039 byte, SHA-256 `c3aa723aed0987faec8d568aa25226c35ff2c8e0370b6c9c367b824307e6358e`. Kiểm tra checksum hai ảnh theo [M2.3](RPK_RUNTIME_REGISTRATION_RESEARCH.md), giải nén 545 khối trong bộ nhớ thành image1 dài 5.578.752 byte. Đếm chuỗi con ASCII chính xác, phân biệt hoa thường, từng ảnh riêng. Mỗi số ứng với một chuỗi theo thứ tự từ trái sang phải.

| Nhóm chuỗi | image0 | image1 |
|---|---:|---:|
| `M2351W1`, `n65agl` | 0 / 0 | 4 / 2 |
| `/dynamic_app/qjs_wf/`, `qjs_aod`, `qjs_app` | 0 / 0 / 0 | 1 / 1 / 1 |
| `jsApplication`, `luaApplication`, `lua_wf` | 0 / 0 / 0 | 1 / 1 / 0 |
| `watchface_alter_page_handle`, `watchface_read_decoded_data` | 0 / 0 | 1 / 1 |
| `WatchFaceSlotItem`, `face_slot_name_js_application`, `face_slot_name_lua_application` | 0 / 0 / 0 | 0 / 0 / 0 |
| `QuickJS`, `luaL_newstate`, `lua_pcall`, `system.interconnect` | 0 / 0 / 0 / 0 | 0 / 0 / 0 / 0 |

Đường dẫn JS là bằng chứng về tên lưu trữ trong ảnh. Chưa biết thư mục có tồn tại hoặc chứa mã đang chạy trên máy. Tên trường trong APK hoặc schema có thể không xuất hiện nguyên văn ở phía đồng hồ. Không suy ra engine bị thiếu, được kích hoạt hay có quyền nhận dữ liệu chỉ từ số lần khớp.

### Giới hạn của bằng chứng ProbeWatch

- [Ngày 29/11](https://github.com/cperales/probewatch/blob/e0f9ef229ca84c3db47eab9c61b09f046383c563/docs/watchface-installers.md#L62-L68), ProbeWatch báo cài được mặt Light burst và một mặt tự tạo. [Phiên Mi Fitness 3.60.0i trên Android](https://github.com/cperales/probewatch/issues/18#issuecomment-7867518298) cũng ghi nhận đồng bộ mặt. Các lần truyền tệp này chưa kiểm tra cập nhật trường lúc mặt đang chạy. [Việc giải mã phần widget của mặt tự tạo](https://github.com/cperales/probewatch/blob/e0f9ef229ca84c3db47eab9c61b09f046383c563/docs/watchface-installers.md#L122-L130) còn nằm trong danh sách công việc.
- [Tên yêu cầu độ trễ thấp và chỉnh bố cục](https://github.com/cperales/probewatch/blob/e0f9ef229ca84c3db47eab9c61b09f046383c563/docs/commands.md#L90-L120) trong ứng dụng điện thoại chưa xác lập kênh dữ liệu tùy ý. Không có cơ sở dùng chức năng chỉnh bố cục hoặc đồng bộ lại cả mặt cho từng lần đổi khoảng cách.
- [Kết quả thực nghiệm RPK](https://github.com/cperales/probewatch/blob/e0f9ef229ca84c3db47eab9c61b09f046383c563/docs/dynamic-app.md#L45-L62) cho thấy truyền tệp thành công nhưng không có app mới. [M2.2](RPK_INSTALL_HANDLER_RESEARCH.md) và M2.3 chỉ giải thích có điều kiện phản hồi mặc định của nhóm lệnh ứng dụng. Không dùng kết quả đó để kết luận mặt JS cũng bị từ chối, hoặc việc cài được mặt ảnh chứng minh cài được app. Chính sách xác thực của từng loại vẫn phải được hãng xác nhận.

## SDK, công cụ và đường dữ liệu từ iPhone

| Nguồn | Hỗ trợ đã công bố | Giới hạn trên M2351W1 |
|---|---|---|
| Mi Fitness | [Quản lý mặt](https://www.mi.com/global/support/faq/details/KA-484706/) và [tùy chỉnh nền](https://www.mi.com/global/support/faq/details/KA-484713/) bằng chức năng của hãng. | Chưa tìm thấy SDK công khai tạo nhà cung cấp dữ liệu riêng cho mặt của Watch 5 Active hoặc quy trình nhập mặt có script từ bên thứ ba. |
| Xiaomi Vela | [AIoT-IDE](https://iot.mi.com/vela/quickapp/en/tools/) và [manifest](https://iot.mi.com/vela/quickapp/en/guide/framework/manifest.html) cho JS app. [M1](HELLO_WRISTNAV_VELA.md) đã chạy Hello WristNav trong emulator. | [Bảng màn hình](https://iot.mi.com/vela/quickapp/en/guide/multi-screens/) nêu REDMI Watch 5 với độ phân giải khác bản Active. [Debug máy thật](https://iot.mi.com/vela/quickapp/en/tools/devicedebug/start.html) nêu Watch S4 và điều kiện đối tác. Chưa có cấu hình tạo mặt động cho bản Active được xác minh. |
| [openvela QuickApp tại 58af216](https://github.com/open-vela/frameworks_runtimes_quickapp/blob/58af216ec93b13f572aacb3e41b8e39a130056bf/README.md) | Môi trường QuickApp trên NuttX có QuickJS, LVGL, cơ chế tải RPK và vòng đời ứng dụng. | Chưa xác minh khả năng dùng những API này trong mặt đồng hồ của HyperOS trên thiết bị đích. |
| [Mi Create](https://github.com/ooflet/Mi-Create/blob/d7aa9e682d43a2454363dbaaba809125901f7b06/README.md) và [EasyFace](https://github.com/m0tral/EasyFace/blob/b3255e12246181a6287329221f3bed51411d9ba8/README.md#L1-L41) | Công cụ cộng đồng. EasyFace nêu Active/Lite nhưng mô tả emulator dựa trên S3. | [Mi Create #140](https://github.com/ooflet/Mi-Create/issues/140) ghi nhận máy khởi động lại khi chọn mặt. [Một phản hồi](https://github.com/ooflet/Mi-Create/issues/140#issuecomment-6240001974) báo chạy được nền đơn giản. Chưa rõ firmware, không chứng minh an toàn hoặc hỗ trợ script. W0 không tải hay chạy công cụ. |

### Đường truyền phải kết thúc tại mặt đang hiển thị

1. **Mi Fitness và thông báo.** [M0](STOCK_MINI_APP_FEASIBILITY.md) ghi nhận metadata GATT và thông báo vẫn hoạt động trên iPhone. Xiaomi mô tả [thông báo iOS](https://www.mi.com/uk/support/faq/details/KA-485295/) và [lịch sử tin cũ](https://www.mi.com/global/support/faq/details/KA-484680/). Chưa thấy API chuyển nội dung thông báo thành giá trị ô trên mặt. Lịch sử có thể giữ một chỉ dẫn đã hết hiệu lực.
2. **Vela Interconnect.** [Tài liệu](https://iot.mi.com/vela/quickapp/en/features/network/interconnect.html) và [ví dụ gửi ảnh](https://iot.mi.com/vela/quickapp/en/samples/) mô tả app Android và QuickApp. Thiếu cả hỗ trợ ứng dụng đồng hành iOS cho model này và quyền nhận của mặt đang hoạt động.
3. **API Apple.** [Core Bluetooth](https://developer.apple.com/documentation/CoreBluetooth/transferring-data-between-bluetooth-low-energy-devices) cần dịch vụ và characteristic tương ứng ở đầu kia. [Chuyển Live Activities cho phụ kiện](https://developer.apple.com/documentation/accessoryliveactivities/receiving-live-activities-on-an-accessory) cần hỗ trợ ở phụ kiện và các extension giao tiếp. [Accessory Notifications](https://developer.apple.com/documentation/AccessoryNotifications) còn có điều kiện khu vực EU cho bản cài của khách hàng. Không giả định vùng iPhone theo nhãn OTA Global. Chưa xác minh Xiaomi hỗ trợ đường này cho mặt của M2351W1.

**NO-GO cho dữ liệu trực tiếp.** Cần chứng minh đồng thời quyền gửi từ WristNav iOS, nhận và cập nhật tại mặt, cùng khả năng giữ Mi Fitness, gọi và thông báo khi màn hình ngủ, khi có cuộc gọi và sau kết nối lại.

## Ma trận chức năng dẫn đường

Màn hình [320 × 385](https://www.mi.com/my/support/faq/details/KA-728115/). Cột minh họa là đánh giá thiết kế, chưa có phép đo hiển thị W0 trên máy.

| Khả năng | Ảnh tĩnh offline | Mặt cập nhật trên thiết bị và điều kiện còn thiếu |
|---|---|---|
| Hướng rẽ | GO vẽ một mũi tên mẫu | **NO-GO**. Cần chọn biểu tượng theo thao tác rẽ mới, kể cả quay đầu và vòng xuyến. |
| Khoảng cách | GO in số và đơn vị cố định | **NO-GO**. Cần nguồn số tùy ý, đổi đơn vị, nhịp cập nhật và giới hạn trễ đã đo. |
| Tên đường | GO minh họa tên tiếng Việt | **NO-GO**. Cần trường văn bản thay đổi, font đủ dấu và quy tắc ngắt hoặc rút gọn tên dài. |
| ETA | GO hiển thị giờ giả lập | **NO-GO**. Trường giờ hệ thống không cung cấp ETA của tuyến. Cần nhận và thay ETA khi tính lại tuyến. |
| Sơ đồ tuyến | GO minh họa một hình cố định | **NO-GO**. Cần API vẽ hoặc thay ảnh lúc chạy, giới hạn kích thước và chi phí cập nhật. |
| Cảnh báo dữ liệu cũ | GO minh họa màn hình cảnh báo riêng | **NO-GO**. Cần tự kiểm tra thời hạn trên đồng hồ dù điện thoại im lặng, bỏ gói đến muộn hoặc thuộc tuyến cũ, ẩn chỉ dẫn trước khi vẽ lại sau ngủ, mất kết nối hay tính lại tuyến. |

**Điều kiện bắt buộc về độ mới.** Một lần mất liên lạc ngay sau khi nhận mũi tên phải dẫn đến trạng thái hết hạn ngay cả khi không có tin tiếp theo. Nếu không có cách bảo đảm điều này, dừng phương án dẫn đường kể cả khi gửi được dữ liệu.

## Cài đặt, chuyển về mặc định và gỡ

| Tình huống | Bằng chứng và quyết định |
|---|---|
| Mặt trong danh mục khi máy hoạt động | Xiaomi mô tả [tải và xóa](https://www.mi.com/global/support/faq/details/KA-484706/) qua Mi Fitness hoặc xóa trên đồng hồ. [FAQ dung lượng](https://www.mi.com/global/support/faq/details/KA-484712/) nêu ba mặt cài sẵn và tối đa ba mặt tải thêm. Đây là giới hạn của danh mục được mô tả, chưa xác nhận khả năng nhập gói tùy ý. |
| Trở lại giao diện gốc | [Xiaomi](https://www.mi.com/global/support/faq/details/KA-484708/) cho chọn lại mặt cài sẵn trên đồng hồ. Mặt mặc định được bảo vệ khỏi xóa. Về nguyên tắc cần xác nhận mặt gốc đã hoạt động trước khi gỡ mặt tải thêm, rồi xác nhận Mi Fitness và chức năng gốc vẫn ổn định. W0 chỉ rà tài liệu. |
| Đồng bộ gián đoạn hoặc mặt lỗi | [ProbeWatch](https://github.com/cperales/probewatch/blob/e0f9ef229ca84c3db47eab9c61b09f046383c563/docs/watchface-installers.md#L112-L120) ghi nhận một lần gỡ mặt dở dang giúp giải quyết trạng thái truyền cũ. Đây là tình huống máy còn đáp ứng. Chưa xác nhận khả năng quay về mặc định qua phần mềm nếu máy không vào được giao diện hoặc mất kết nối. **NO-GO** thử mặt tự tạo. |
| Hủy ghép nối hoặc đặt lại | [Xiaomi](https://www.mi.com/global/support/faq/details/KA-484663/) cảnh báo mất dữ liệu khi hủy liên kết. Loại phương án này cùng mọi can thiệp phần cứng theo [P0](MODIFIED_STOCK_HYPEROS_FEASIBILITY.md). |

## Điều kiện mở lại và bước có giá trị nhất

**Chưa đề xuất PoC mặt động.** Đầu tiên cần tài liệu hoặc mẫu chính thức cho đúng Watch 5 Active về khả năng một ô hoặc mặt nhận dữ liệu do app iPhone khác cung cấp, có sự kiện cập nhật và hết hạn cục bộ. Đây là câu hỏi phân biệt được ngay hướng dùng widget có sẵn với hướng cần runtime. Chưa gửi yêu cầu đến hãng hay bình luận upstream.

- **Mở lại đánh giá PoC offline** khi có đặc tả dữ liệu và môi trường mô phỏng hoặc mẫu mặt được hỗ trợ cho phép thay đổi giá trị khi đang hiển thị. Phép kiểm tra quyết định là dùng dữ liệu giả, ngừng nguồn, quan sát hết hạn, sau đó đưa bản tin cũ đến trễ và xác nhận nó không khiến chỉ dẫn cũ hiện lại.
- **Tiếp tục NO-GO thiết bị** cho đến khi có bằng chứng đúng model, build và vùng về đường iPhone hoạt động cùng Mi Fitness, cài/gỡ hợp lệ và khôi phục an toàn qua phần mềm ngay cả khi mặt lỗi. Mọi tương tác thiết bị cần phê duyệt riêng. Không thay thế việc cập nhật bằng tải lại mặt liên tục.
- **Nếu chưa có bằng chứng mới, dừng ở W0.** Rà soát bổ sung bằng tài liệu dự kiến 0 đồng. Không mua công cụ, làm lại simulator hoặc thay đổi ứng dụng.
