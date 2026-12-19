# P0 — Khả năng bổ sung WristNav vào HyperOS gốc

**19/12/2026 · Redmi Watch 5 Active M2351W1 · HyperOS V2.2.111 · Mẫu OTA Global n65agl · 0 đồng**

**NO-GO cho Modified Stock HyperOS.** Chưa có bằng chứng rằng chỉ cần một thay đổi nhỏ để chạy WristNav. Ba điều kiện độc lập còn thiếu là môi trường chạy ứng dụng đủ chức năng, đường triển khai được ủy quyền có bằng chứng khởi động, và quy trình phục hồi khi máy không boot. Giữ HyperOS gốc là lựa chọn phù hợp nhất để bảo toàn Mi Fitness và các chức năng hiện có. Khả năng cài ứng dụng riêng trên stock vẫn để ngỏ.

## Giới hạn bắt buộc của dự án

Áp dụng [quy tắc toàn dự án](../AGENTS.md) cho cả triển khai, sao lưu và cứu máy. Giữ nguyên HyperOS, ứng dụng mặc định và Mi Fitness. Không mở vỏ, hàn dây, tháo chip nhớ, dùng cổng debug nội bộ hay can thiệp phần cứng. Loại mọi phương án cần các bước này, kể cả khi chỉ cần lúc phục hồi. Firmware thay thế chỉ được dùng làm đối chứng.

**Chỉ nghiên cứu offline** cho đến khi xác minh cả đường triển khai và đường phục hồi an toàn qua phần mềm. Ưu tiên Bluetooth, OTA và API được hãng hỗ trợ. Với ứng dụng stock, cần cơ chế gỡ hoặc vô hiệu hóa ứng dụng lỗi và khôi phục trạng thái gốc mà giữ ghép nối. Với cập nhật hệ thống của hãng, cần đường cứu hộ phần mềm còn dùng được khi HyperOS không khởi động. Chưa có bằng chứng Mi Fitness thực hiện được việc đó trên M2351W1. Nếu không đáp ứng, dừng ở NO-GO.

## Ma trận quyết định

| Tiêu chí | Stock HyperOS | Modified Stock HyperOS | Custom WristNav OS |
|---|---|---|---|
| Phạm vi | Giữ hệ thống và ứng dụng gốc. Chỉ dùng giao diện do Xiaomi hỗ trợ. | Giữ nền Xiaomi, bổ sung chức năng qua thay đổi phần mềm hệ thống do nhà sản xuất cho phép. | Thay hệ thống bằng firmware riêng. |
| WristNav trên đồng hồ | Có RPK chạy trong simulator. Chưa có ca cài, chạy, gỡ trên máy đích. | Chưa biết có thể dùng lại loader hoặc tích hợp một màn hình native với API của hãng. | V0.0.6 đã liên kết cho hai BSP 523 với ngoại vi mock. Chưa chạy trên máy đích. |
| Giao diện, mặt đồng hồ, Mi Fitness, Bluetooth, gọi và thông báo | Mốc đối chiếu hiện tại. Không cần đổi firmware để tiếp tục dùng các chức năng sẵn có. | Có thể phụ thuộc cùng dịch vụ, bộ nhớ, dữ liệu ghép nối và lịch thực thi tác vụ. Chưa có kiểm thử hồi quy. | Chưa có triển khai tương đương các dịch vụ Xiaomi. Nguy cơ mất chức năng cao nhất. |
| Đường triển khai và quay lui | Mi Fitness hỗ trợ cập nhật của hãng. Cần kênh cài và gỡ riêng cho ứng dụng. | Thiếu bản tích hợp hợp lệ, chính sách chấp nhận image, bằng chứng boot và cứu máy đúng revision. | Thiếu cả BSP retail, driver, quy trình triển khai và phục hồi. |
| Quyết định | **GO** duy trì stock và đối chiếu tài liệu. **NO-GO** thử cài RPK. | **NO-GO** phát triển bản sửa, nạp hay thử boot. | **NO-GO** vì thay hệ điều hành trái mục tiêu. Bảo lưu V0.0.6. |
| Chi phí | P0 và rà soát hồ sơ tiếp theo 0 đồng. | P0 0 đồng. Chưa có báo giá hỗ trợ OEM hoặc phục hồi. | P0 0 đồng. Chưa có căn cứ dự toán thử trên retail. |

### Mốc kế thừa và giới hạn

- [F0–F1](FIRMWARE_ANALYSIS.md) đánh giá WatchU, OTA và [điều kiện phục hồi](RECOVERY_PLAN.md). F2–F3.4 xác minh giao diện, Core, simulator và [build tham chiếu](EMBEDDED_BUILD.md). [F4.0](HARDWARE.md) cập nhật nhận dạng sang họ 523. F4.1 tại [556ffb8](https://github.com/hoangpixel/WristNav-OS/commit/556ffb812efeb02801ac19fa14577edda4b2ca75) và [F4.2](DEPLOYMENT_INVESTIGATION.md) phân biệt build kit với boot trên thiết bị.
- [M0](STOCK_MINI_APP_FEASIBILITY.md), [M1](HELLO_WRISTNAV_VELA.md) và [M2.1](QJS_RUNTIME_RESEARCH.md) tách app simulator, giao tiếp điện thoại và dấu vết trong OTA. [M2.2 tại 51457a8](https://github.com/hoangpixel/WristNav-OS/pull/12) và [M2.3 tại ea180cc](https://github.com/hoangpixel/WristNav-OS/pull/13) là hai Draft PR trước P0. P0 dựa trực tiếp trên M2.3. Không build lại simulator hay thử thiết bị.
- Model và phiên bản được chủ máy xác nhận. [Xiaomi](https://www.mi.com/my/support/faq/details/KA-728115/) ghi SF32LB523 và NOR 16M + 8M cho Watch 5 Active. Ảnh một mẫu trong F4.0 củng cố họ chip. Chưa xác định package, revision PCB hoặc vùng của chiếc đang dùng. Chưa thể coi máy và OTA Global đồng nhất từng byte.

## OTA bao phủ những gì?

P0 đọc lại tệp cục bộ đã xác minh ở M2.1. Nguồn phiên bản là [mục Global 2.2.111](https://xmfirmwareupdater.com/wearables/redmi-watch-5-active/n65agl/2.2.111/), tên gói, kích thước và checksum. Chuỗi model và nhánh trong image1 củng cố nhận dạng. MD5 khớp `3b86d2fa0b2572e42bd09b4bfd2da6eb`. Kiểm tra SHA-256 toàn gói trước khi tách và giải nén trong RAM máy tính. Không ghi ảnh ra đĩa trong P0.

| Thành phần | Byte | Kết quả và phạm vi |
|---|---:|---|
| Header | 168 | Metadata kích thước khớp các biên tệp. |
| image0 | 190.232 | Ảnh thực thi có dấu vết RT-Thread và trình cài DFU theo [ProbeWatch](https://github.com/cperales/probewatch/blob/e0f9ef229ca84c3db47eab9c61b09f046383c563/docs/firmware.md#L23-L56). |
| image1 lưu trong OTA | 3.261.639 | Gồm luồng bản ghi nén. SHA-256 phần lưu `057f7b4cfa479d03c35ef428dd10c5c63e8b24ea6cde140119de2a47edc105ff`. |
| Toàn gói | **3.452.039** | Tổng đúng ba phần trên, dư **0 byte**. SHA-256 `c3aa723aed0987faec8d568aa25226c35ff2c8e0370b6c9c367b824307e6358e`. |
| image1 sau giải nén | 5.578.752 | 545 khối raw DEFLATE. SHA-256 `3b903d064de7e82b9237900d6e6760a52fb606748226b4914a787b201fd803b2`. Có dấu vết Bluetooth, GUI và quản lý ứng dụng. Dòng này thay thế phần nén khi tính payload. |

Hai ảnh sau giải nén cộng lại **5.768.984 byte**. Không có phần thứ ba độc lập ngoài hai ảnh và header trong bố cục này. Không có bản sao riêng của dữ liệu ghép nối hay hiệu chuẩn của chiếc đồng hồ người dùng trong gói phân phối chung. P0 chưa xác định đầy đủ nội dung lồng trong từng ảnh, ánh xạ theo lõi, bảng phân vùng, bootloader, tài nguyên, vùng dự phòng hoặc chính sách giữ dữ liệu qua cập nhật. Không thể lấy hiệu dung lượng NOR và OTA để suy ra dung lượng trống hay phạm vi có thể phục hồi.

## Bốn câu hỏi riêng về tính hợp lệ

| Bước | Bằng chứng | Điều chưa thể kết luận |
|---|---|---|
| Tải và chuyển tệp | Checksum nhận dạng gói. [Mi Fitness](https://www.mi.com/global/support/faq/details/KA-484667/) hỗ trợ cập nhật của hãng qua iOS và Android. ProbeWatch quan sát kênh SPP trên 2.2.111. | Khớp hash hoặc ACK truyền tệp chưa chứng minh nguồn phát hành được phép hay kết quả cài đặt. |
| Chấp nhận cập nhật | [ProbeWatch](https://github.com/cperales/probewatch/blob/e0f9ef229ca84c3db47eab9c61b09f046383c563/docs/firmware.md#L124-L131) báo cáo RSA-2048 và chuỗi chứng thư dựa một phần trên Byterialab. [Ghi chú chi tiết](https://github.com/cperales/probewatch/blob/e0f9ef229ca84c3db47eab9c61b09f046383c563/docs/firmware-symbols.md#L107-L113) đánh dấu vị trí kiểm tra tại bootloader là suy luận. | Chưa xác minh độc lập thành phần nào kiểm tra từng payload, phạm vi dữ liệu được ký hay chính sách phiên bản trên máy đích. Chưa có quy trình Xiaomi cho phép bên thứ ba phát hành bản sửa. |
| Khởi động sau cài đặt | [SiFli 52x](https://docs.sifli.com/projects/sdk/latest/en/sf32lb52x/middleware/security.html) mô tả secure boot và kiểm tra image trước khi chuyển quyền chạy. [Tài liệu bootloader](https://docs.sifli.com/projects/sdk/latest/en/sf32lb52x/bootloader.html) mô tả năng lực nền tảng. | Chưa xác minh cấu hình bảo mật retail hay thành phần được kiểm tra mỗi lần khởi động. Việc bootloader tham gia cập nhật không tự chứng minh chính sách lúc bật nguồn. Chưa có log boot gắn với image đã thay đổi được ủy quyền. |
| Cho phép ứng dụng | [ProbeWatch](https://github.com/cperales/probewatch/blob/e0f9ef229ca84c3db47eab9c61b09f046383c563/docs/dynamic-app.md#L45-L74) xác nhận truyền RPK trên máy của họ. Bước chuẩn bị cài trả 1, không có ứng dụng mới trong launcher. | Chính sách danh tính, quyền và chữ ký của RPK là câu hỏi riêng. Thiếu dấu vết kiểm tra chưa chứng minh thiếu xác thực. |

[Đánh giá các đường triển khai](https://github.com/cperales/probewatch/blob/e0f9ef229ca84c3db47eab9c61b09f046383c563/docs/firmware-flashing.md) chưa xác nhận cách nạp image sửa đổi được hỗ trợ. Công cụ phát triển SiFli, UART, debug và truy cập NOR trên một mẫu không thiết lập quyền triển khai trên sản phẩm bán lẻ. **NO-GO cho tất cả đường thay đổi firmware.**

## Có thể chỉ bổ sung một ứng dụng không?

**Giả thuyết thay đổi tối thiểu chưa đạt.** Nếu Xiaomi xác nhận sẵn kênh cài và runtime đầy đủ, ưu tiên dùng stock. Nếu chỉ có một phần runtime, cần biết chính xác phần còn thiếu, giao diện tích hợp được hỗ trợ và ngân sách RAM, Flash, CPU, pin khi các dịch vụ gốc cùng hoạt động. Không có số đo dư địa trên máy retail. Nếu chọn màn hình native do OEM tích hợp, có thể không cần QuickJS nhưng vẫn cần mã nguồn hoặc SDK đối tác, ABI tương thích, quản lý vòng đời và quy trình phát hành của hãng.

| Thành phần | Bằng chứng trên Watch 5 Active hoặc mẫu OTA | Còn thiếu để chạy WristNav |
|---|---|---|
| Engine và loader | [Tác giả ProbeWatch](https://github.com/cperales/probewatch/issues/20#issuecomment-7867817127) nhận dạng Vela RPK và cấu trúc lưu ứng dụng. M2.1 thấy `qjs_app`, `jsApplication` và `user_app_list`. | Phiên bản engine, loader đọc manifest, entry, tài nguyên và quyền. Chưa có ca cài, mở lại sau reboot và gỡ sạch đúng build. |
| Đăng ký | [M2.2](RPK_INSTALL_HANDLER_RESEARCH.md) và [M2.3](RPK_RUNTIME_REGISTRATION_RESEARCH.md) tái lập slot 20 ban đầu trả 0. Callback chung nằm ngoài bảng. | Giá trị runtime chưa biết. Nhánh dự phòng phù hợp với 20/0 và 20/1, chưa giải thích 20/4. Không có cơ sở coi đây là trở ngại duy nhất. |
| GUI và vòng đời | Có tên liên quan LVSF, xử lý đầu vào, timer và GUI native. Hello WristNav hoạt động trong emulator Vela. | Cần API cho app bên thứ ba về font tiếng Việt, đồ họa, cảm ứng, timer, tạm ẩn, đánh thức, nhường màn hình cho cuộc gọi và loại bỏ chỉ dẫn cũ. |
| Dữ liệu iPhone | [Xiaomi](https://www.mi.com/my/support/faq/details/KA-483511/) cho biết định vị cần hỗ trợ từ điện thoại. [Interconnect](https://iot.mi.com/vela/quickapp/en/features/network/interconnect.html) mô tả tích hợp app Android. | Chưa xác nhận endpoint được hỗ trợ từ WristNav iOS đến app trên M2351W1, kể cả khi Mi Fitness đang chạy. GATT metadata và kết nối gọi thoại chưa chứng minh kênh này. |

### Phép đối chiếu mới trong P0

Chọn chín tên hàm công khai trong [header openvela tại 58af216](https://github.com/open-vela/frameworks_runtimes_quickapp/blob/58af216ec93b13f572aacb3e41b8e39a130056bf/include/quickapp.h). Đếm chuỗi con ASCII chính xác, phân biệt hoa thường, riêng trong image0 và image1 đã giải nén, sau khi kiểm tra hash. Không chạy mã firmware.

| Nhóm | Chuỗi theo thứ tự | image0 | image1 |
|---|---|---|---|
| Cài và gỡ | `QApplicationInstallRpk`, `QApplicationUninstallRpk` | 0 / 0 | 0 / 0 |
| Manifest và điều hướng | `QApplicationGetManifest`, `QApplicationRoute` | 0 / 0 | 0 / 0 |
| Vòng đời | `QApplicationCreate`, `QApplicationStart`, `QApplicationShow`, `QApplicationHide`, `QApplicationRequestExit` | 0 / 0 / 0 / 0 / 0 | 0 / 0 / 0 / 0 / 0 |
| Đối chứng M2.1 | `qjs_app`, `gui_app_run`, `user_app_list` | 0 / 0 / 0 | 1 / 3 / 1 |

Không tìm được liên hệ trực tiếp qua chín tên này. Một bản biên dịch có thể bỏ tên hàm, dùng cách triển khai khác hoặc nạp thành phần ngoài hai ảnh. Đối chứng chỉ xác nhận khả năng đọc lại các chuỗi đã biết. Kết quả không chứng minh thiếu QuickJS, cũng không xác nhận tương thích nhị phân.

### Đối chứng công khai và giới hạn chuyển giao

| Dự án | Có thể học được gì? | Giới hạn |
|---|---|---|
| [OpenSiFli v2.5.2](https://github.com/OpenSiFli/SiFli-SDK/blob/v2.5.2/customer/boards/eh-lb523/ptab.yaml) và [523 dual](https://github.com/OpenSiFli/SiFli-SDK/blob/v2.5.2/customer/boards/eh-lb523_dual/doc/index.md) | V0.0.6 đã link RT-Thread/LVGL cho `eh-lb523_hcpu` và `eh-lb523_dual_hcpu`, binary 563.192 và 563.464 byte. | Bản dual dùng hai NOR 16 MiB, khác cấu hình sản phẩm 16M + 8M. Kích thước ứng dụng tham chiếu không đo chi phí bổ sung vào stock. |
| [RT-Thread tại 310cafd](https://github.com/RT-Thread/rt-thread/blob/310cafd2029829f3d6b20ec559bef7a8026b56fc/components/libc/posix/Kconfig#L108-L116) | Hỗ trợ module động là tùy chọn, mặc định tắt trong cấu hình upstream này. | Không biết cấu hình Xiaomi. Module native và loader Vela RPK có yêu cầu riêng. |
| [openvela QuickApp](https://github.com/open-vela/frameworks_runtimes_quickapp/blob/58af216ec93b13f572aacb3e41b8e39a130056bf/README.md#L78-L101) | Container công khai chạy trên openvela/NuttX, dùng QuickJS mặc định cùng LVGL, Yoga, libuv và protobuf-c. | Có GUI và RT-Thread chưa đủ để dùng trực tiếp container này. [Tài liệu debug Vela](https://iot.mi.com/vela/quickapp/en/tools/devicedebug/start.html) chỉ nêu Xiaomi Watch S4. [Bảng màn hình](https://iot.mi.com/vela/quickapp/en/guide/multi-screens/) có Watch 5, khác Watch 5 Active. |
| [BipOS / libbip tại df2e012](https://github.com/MNVolkov/libbip/blob/df2e0122fa7fd3954df818c63ab9a43f29fa0b1b/README.md) | Ví dụ firmware gốc đã sửa trên Amazfit Bip có loader ứng dụng ELF và thư viện tương thích. | Thiết bị, định dạng và ABI khác. Không có bằng chứng chuyển được sang Xiaomi. |
| [WatchU OS tại 7eee280](https://github.com/triwahyu45/RE_Redmi-Watch-5-Active/tree/7eee280719fe747a6c7dcea90dab90f4007d2a34) và [Byterialab](https://blog.byterialab.com/reversing-the-xiaomi-redmi-watch-through-crafted-watchfaces/#0x03-external-flash-analysis) | WatchU cùng model nhưng nền 2.2.110. Byterialab báo đọc hai NOR và khởi động lại với nội dung gốc. | Chưa có minh chứng boot một bản HyperOS sửa đổi trên 2.2.111 hoặc phục hồi từ trạng thái không boot. Mẫu Byterialab chưa rõ revision và phiên bản. |

## Bảo toàn dữ liệu và phục hồi

**Chưa có bản sao toàn thiết bị đã kiểm chứng.** Byterialab ghi nhận bản sao nén ứng dụng và dữ liệu ghép nối trên NOR. Chưa có bằng chứng bản sao đó bao phủ mọi miền trạng thái. [Xiaomi](https://www.mi.com/global/support/faq/details/KA-484663/) cảnh báo hủy liên kết sẽ đặt lại thiết bị và xóa dữ liệu. [Hướng dẫn khi không lên nguồn](https://www.mi.com/global/support/faq/details/KA-484834/) chuyển trường hợp chưa giải quyết đến hậu mãi. Cả hai đều chưa xác nhận khôi phục phiên bản gốc mà giữ nguyên ghép nối.

| Phạm vi phải giữ | Bằng chứng yêu cầu trước khi xem xét thử nghiệm |
|---|---|
| Boot, firmware, tài nguyên và cấu hình | Manifest đúng revision và vùng, phạm vi backup, danh sách miền được giữ hoặc tái tạo, quy trình cứu hộ của hãng độc lập với HyperOS đang chạy. Có bằng chứng máy không boot trở về stock đúng phiên bản và khởi động lại ổn định. |
| Mi Fitness, radio và dữ liệu người dùng | Chính sách giữ hoặc phục hồi ghép nối và dữ liệu riêng trên chính thiết bị. Xác nhận đồng bộ, kết nối lại, gọi hai chiều, âm thanh và thông báo với iPhone. Hồ sơ chỉ cần kết quả chức năng. |
| Hiệu chuẩn và ngoại vi | Xác nhận hãng về phạm vi dữ liệu hiệu chuẩn. Đối chiếu cảm biến, LCD, cảm ứng, đèn nền, nút, rung, mặt đồng hồ và chuyển đổi giữa app gốc. |
| Nguồn, pin và sạc | Cần tiêu chuẩn hãng cho báo pin, bảo vệ nhiệt, sạc, ngủ/thức và tiêu hao. Dòng vào tối đa ghi trên máy chưa xác định ngưỡng hiệu chuẩn. |

## Quyết định tiếp theo

**Ưu tiên đối chiếu phản hồi đã yêu cầu từ Xiaomi.** Chỉ mở P1 để rà soát tài liệu khi có thông tin mới. Chi phí dự kiến 0 đồng, không cần mua kit. Câu hỏi có giá trị nhất là liệu Xiaomi hỗ trợ ứng dụng bên thứ ba hoặc tích hợp đối tác cho **M2351W1 Global V2.2.111** và cung cấp đường nhận dữ liệu từ iPhone trong khi duy trì Mi Fitness hay không. Chưa gửi thêm thư hay bình luận.

1. Nếu có SDK, ca cài/chạy/gỡ được xác minh và API iOS phù hợp, ưu tiên đánh giá **stock**. Nếu chỉ có [thông báo iOS](https://www.mi.com/uk/support/faq/details/KA-485295/), chỉ xem xét phương án thông báo giới hạn sau phê duyệt riêng. [Lịch sử thông báo](https://www.mi.com/global/support/faq/details/KA-484680/) có thể giữ chỉ dẫn cũ. Cần giải quyết hết hạn và thứ tự trước khi dùng cho dẫn đường. Chưa có bằng chứng hiển thị sơ đồ tương tác bằng kênh này.
2. Chỉ mở lại đánh giá **Modified Stock** nếu Xiaomi cung cấp cách tích hợp chính thức giữ nguyên HyperOS và ứng dụng gốc, kèm đường phục hồi phần mềm. Loại phương án tự sửa image. Trước khi đề xuất thử phải đạt đồng thời ba điều kiện đầu báo cáo, nhận dạng đúng máy và có kế hoạch nghiệm thu đủ các chức năng trên. Cần phê duyệt mới cho mọi tương tác thiết bị.
3. Nếu chưa có bằng chứng mới, **dừng**. Giữ M2.4 đóng băng đến khi có dữ liệu mới từ [ProbeWatch #20](https://github.com/cperales/probewatch/issues/20#issuecomment-7868106674) hoặc [#21](https://github.com/cperales/probewatch/issues/21). Lần kiểm tra P0 chưa thấy xác nhận độc lập mới. Giữ nhánh firmware thay thế ở V0.0.6.
