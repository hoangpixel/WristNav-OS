# F0 — Tính khả thi của firmware WristNav-OS

**V0.0.1 · 18/12/2026 · F0 hoàn tất về nghiên cứu tài liệu**

**GO** cho F1 nghiên cứu offline sau khi người dùng duyệt. **NO-GO** cho nạp firmware tùy chỉnh, thử khởi động custom image hoặc thử phục hồi trên Redmi Watch 5 Active M2351W1 chạy 2.2.111.

| Câu hỏi | Kết quả F0 | Mức bằng chứng |
|---|---|---|
| Có thể nạp custom firmware qua OTA? | ProbeWatch quan sát kênh cập nhật SPP trên 2.2.111 và báo cáo xác minh RSA-2048 trong phân tích firmware. Chưa có custom image được thiết bị chấp nhận và khởi động. | Phần cứng upstream cho kênh truyền, phân tích tĩnh upstream cho xác minh chữ ký. |
| WatchU OS đã chạy trên đồng hồ thật? | Chưa xác minh được trên cả 2.2.110 và 2.2.111. Mã ở commit đã kiểm tra tạo và gửi watchface dưới tên WatchU OS. Giao diện báo thành công mà chưa xác nhận OS boot. | Phân tích tĩnh của F0 trên mã upstream, đặc tả và metadata kho. |
| Có đường nạp qua phần cứng? | Byterialab báo cáo đọc chip nhớ trên Watch 5 Active. Chưa có bằng chứng ghi và boot custom image hoặc phục hồi stock firmware. | Thực nghiệm phần cứng upstream cho thao tác đọc. Firmware của mẫu chưa được xác định trong bài. |
| Có BSP cho đúng board? | SDK SiFli hỗ trợ họ SF32LB55 và có cấu hình kit 551-HDK. Chưa tìm thấy BSP công khai cho M2351W1 trong danh sách board upstream đã kiểm tra. | Tài liệu chính thức của SiFli. |
| Có thể phục hồi firmware gốc khi đồng hồ không boot? | Chưa tìm thấy quy trình hoặc kết quả end-to-end đúng model, revision và firmware/vùng. | FAQ Xiaomi mô tả cập nhật thông thường và đặt lại cài đặt. Byterialab báo cáo đọc dữ liệu. |

Chi tiết và phiên bản cố định nằm trong [danh mục bằng chứng](../research/EVIDENCE.md), [phân tích firmware](FIRMWARE_ANALYSIS.md) và [điều kiện phục hồi](RECOVERY_PLAN.md).

## Phạm vi và nghiệm thu

- Thiết bị chính là iPhone. Redmi Note 9 Pro chạy Android 12 là thiết bị dự phòng. Windows và VS Code là môi trường phát triển.
- Mục tiêu là hiển thị hướng rẽ, khoảng cách, tên đường, ETA và sơ đồ tuyến từ WristNav trên iPhone. Chức năng sức khỏe nằm ngoài yêu cầu. Dẫn đường trực tiếp từ iPhone tới firmware tùy chỉnh vẫn là giả thuyết thiết kế.
- Hồ sơ WristNav trước F0 ghi nhận nhận diện FDAB, khám phá 5 service và 13 characteristic cùng thông báo hoạt động. Đây là quan sát phần cứng được ghi lại từ trước, chưa được tái kiểm trong F0. Chưa xác minh kênh dữ liệu dẫn đường qua BLE hoặc SPP.
- Tiêu chí F0 đạt khi bốn upstream được đối chiếu, mỗi phát hiện có phạm vi và mức bằng chứng, các cổng nạp, boot, BSP và phục hồi có quyết định riêng. F0 chỉ đọc nguồn và kiểm tra tĩnh, không phát sinh kết quả trên đồng hồ. Chi phí phát sinh **0**.
- Đề xuất F1 lập hồ sơ nguồn cho đường nạp được hỗ trợ, BSP và phục hồi khi thiết bị không boot. Ghi từng bằng chứng còn thiếu theo [điều kiện phục hồi](RECOVERY_PLAN.md). Người dùng đã duyệt F1, kết quả ghi bên dưới.

## F1 — Quyết định deployment và recovery

**18/12/2026 · Nghiên cứu hoàn tất · Chi phí thực tế 0 đồng.** F1 đọc tài liệu công khai, đối chiếu metadata và các báo cáo đã công bố. Mức bằng chứng trên thiết bị của người dùng giữ nguyên từ F0.

| Công cụ hoặc đường triển khai | Nhà sản xuất tài liệu hóa cho | Giới hạn trên M2351W1 / 2.2.111 |
|---|---|---|
| OpenSiFli SDK v2.5.2, Kconfig/SCons và `sdk.py` trên Windows với GCC và tùy chọn CodeKit/Keil | Phát triển phần mềm cho họ chip và các target SDK có BSP. Tài liệu 55x đời v2.3 mô tả thêm Keil/Arm Compiler 6 và Visual Studio cho EVB và mô phỏng PC. | Chưa có BSP M2351W1 trong danh mục v2.5.2 đã kiểm tra. Chưa build SDK hoặc chạy ví dụ trong F1. [Release v2.5.2](https://github.com/OpenSiFli/SiFli-SDK/releases/tag/v2.5.2) · [Windows cho SF32LB55x](https://docs.sifli.com/projects/sdk/latest/sf32lb55x/quickstart/install/script/windows.html). |
| Keil Flash và SEGGER J-Link/SWD với driver SiFli | Nạp/debug trên EVB 55x được mô tả trong tài liệu v2.3. BSP 551-HDK được ghi riêng trong danh sách board v2.5.2. | Chưa xác minh truy cập debug, cấu hình flash, quyền nạp hoặc đường boot được hỗ trợ trên bo đồng hồ. [Quick Start 55x v2.3](https://docs.sifli.com/projects/sdk/v2.3/sf32lb55x/app_note/quick_start_55x.html) · [Board v2.5.2](https://docs.sifli.com/projects/sdk/v2.5.2/sf32lb52x/supported_boards/index.html). |
| OpenSiFli SFTool/sftool-gui và Impeller | SFTool là công cụ nối tiếp theo họ SoC. GUI nêu SF32LB55 qua UART cho NOR/SD. SiFli mô tả Impeller cho sản xuất qua UART hoặc J-Link/SWD. | Các công cụ cần đường truy cập và cấu hình bộ nhớ phù hợp. Tài liệu GUI mô tả nạp thành phần hỗ trợ vào RAM để thao tác flash, kể cả khi mục đích là đọc. Chưa có xác nhận hỗ trợ bản retail M2351W1. [Tài liệu sftool-gui](https://docs.sifli.com/projects/sftool/zh_CN/get-started/) · [Impeller](https://docs.sifli.com/projects/sdk/latest/sf32lb55x/tools/Impeller/Impeller_UM.html). |
| Mi Fitness OTA | Xiaomi hỗ trợ nâng cấp stock trên Watch 5 Active đang hoạt động. | Tài liệu Xiaomi chỉ ghi nâng cấp thông thường. ProbeWatch có bằng chứng thực nghiệm về SPP và phân tích tĩnh kiểm tra chữ ký trên 2.2.111. [Xiaomi](https://www.mi.com/global/support/faq/details/KA-484667/) · [ProbeWatch](https://cperales.github.io/probewatch/firmware-flashing/). |

### Cổng GO/NO-GO

| Phạm vi xét duyệt | Quyết định cuối F1 | Điều kiện nghiệm thu hoặc mở lại |
|---|---|---|
| F1 nghiên cứu 0 đồng | **Đạt** | Đã đối chiếu SiFli và Xiaomi, phân biệt kit với đồng hồ, ghi nguồn, phạm vi bản sao và khoảng trống boot/phục hồi. |
| F2 mô hình Windows offline | **Đề xuất GO** | Người dùng duyệt F2, chạy được bằng công cụ hiện có, dùng dữ liệu tổng hợp và đạt các kịch bản dẫn đường trong lộ trình. |
| Cross-build tham chiếu cho `eh-lb551` hoặc mô phỏng SDK | **Chờ duyệt riêng** | Chốt mục tiêu, tag, công cụ và giấy phép. Kết quả build được nghiệm thu cho target tham chiếu đã chọn. |
| Sao lưu đầy đủ có thể phục hồi trên đồng hồ | **NO-GO** | Có danh mục vùng và bằng chứng về độ đầy đủ, tính toàn vẹn, phạm vi revision/vùng và đường phục hồi. |
| Nạp/boot custom image trên đồng hồ | **NO-GO** | Có BSP phù hợp, đường nạp được hỗ trợ, bằng chứng boot đúng image và thỏa cổng phục hồi. |
| Phục hồi stock khi không boot | **NO-GO** | Có bằng chứng phục hồi đã thành công trên cấu hình tương ứng, kiểm tra được firmware và ngoại vi sau phục hồi, có duyệt riêng. |

[Hồ sơ board và ngoại vi](HARDWARE.md) · [Cổng phục hồi](RECOVERY_PLAN.md) · [Đề xuất và ngân sách F2](ROADMAP.md#đề-xuất-f2--mô-hình-dẫn-đường-offline).

## F3.3 — Khả năng build nhúng

| Phạm vi | Quyết định | Bằng chứng và giới hạn |
|---|---|---|
| SiFli SDK v2.5.2 trên 551-HDK | **GO build tham chiếu** | Hello World RT-Thread `eh-lb551_hcpu` đã build và có ELF/map. Chưa có kết quả chạy kit. |
| Navigation Core trên Cortex-M33 | **GO cross-compile** | Object C++17 Armv8-M Mainline hard-float. Kích thước lõi 192 B và snapshot 164 B. Còn cần liên kết vào ứng dụng RT-Thread và kiểm tra stack khi chạy. |
| Map Projection và renderer | **GO đánh giá tiếp offline** | Map Projection đã biên dịch thành object với thư viện chuẩn mặc định. Renderer LVGL và backend phần cứng chưa build cho ARM. |
| M2351W1 / 2.2.111 | **NO-GO** | Thiếu BSP và driver theo revision, thông tin khởi tạo ngoại vi, đường boot được hỗ trợ và bằng chứng phục hồi. |

Chi phí **0 đồng**. Nghiệm thu F3.3 ở mức build đạt. Các số đo Flash/RAM/stack và cách tái lập nằm trong [báo cáo F3.3](EMBEDDED_BUILD.md).

## F4.0 — Ma trận triển khai trên M2351W1 / 2.2.111

**GO cho nhận dạng thụ động và đối chiếu build offline 52x sau khi duyệt bước kế tiếp. NO-GO cho mọi đường nạp WristNav OS lên M2351W1.** Dấu hiệu mới giải quyết hướng chọn họ chip, còn revision, BSP retail, xác thực và cứu hộ là các cổng độc lập. [Nhận dạng và so sánh board](HARDWARE.md#f40--nhận-dạng-lại-phần-cứng) · [Điều kiện phục hồi](RECOVERY_PLAN.md#f40--điều-kiện-xác-thực-sao-lưu-và-phục-hồi).

| Phương thức | Bằng chứng và phạm vi | Quyết định cho M2351W1 và điều kiện mở lại |
|---|---|---|
| Bluetooth OTA qua Mi Fitness | Chính thức cho stock đang chạy, trên iOS/Android. Phần cứng upstream xác nhận có kênh SPP với firmware 2.2.111. Phân tích tĩnh nhận diện xác thực image bằng RSA-2048. | **NO-GO custom / NO-GO cứu hộ không boot.** Đây là kênh chính thức khả thi nhất cho cập nhật stock bình thường. Cần luồng được Xiaomi hỗ trợ nhận image dự án và đường phục hồi độc lập. |
| UART console | Một mẫu mở vỏ không lộ đầu cắm debug có nhãn. Đường UART mà nguồn nêu là giả thuyết hoặc quan sát gắn với phân tích mẫu, chưa xác lập console hay đường rescue trên chiếc đang dùng. | **NO-GO.** Cần tài liệu board, cổng service phù hợp và bằng chứng quyền truy cập đúng revision. Console chẩn đoán và đường nạp BootROM là hai khả năng riêng. |
| UART BootROM / SFTool / sftool-gui | SiFli liệt kê UART và NOR cho 52x và 55x. Tài liệu GUI cho biết đọc flash cũng cần chạy stub trong RAM. Thư viện driver của stub có phạm vi chip giới hạn. | **NO-GO đọc và ghi retail.** Cần xác nhận đường vào chế độ được hỗ trợ, driver đúng NOR, mức điện và quyền bảo mật trên board. Đây là ứng viên kỹ thuật để nghiên cứu **trên kit 52x** trước khi xem xét một quy trình được nhà sản xuất chấp thuận cho retail. |
| SWD/JTAG / J-Link / Impeller | SiFli và SEGGER có hỗ trợ công cụ phát triển/sản xuất ở cấp chip hoặc board tham chiếu. Chưa có bằng chứng đọc ID debug, xác nhận quyền debug hay loader đúng board M2351W1. | **NO-GO.** Chỉ cập nhật quyết định khi có giao diện chính thức trên revision đúng, loader tương thích được xác nhận và phương án phục hồi stock. |
| Truy cập NOR vật lý | Byterialab báo cáo đọc hai chip trên mẫu mở vỏ. Hai dung lượng khớp bảng Xiaomi. Ảnh/mô tả khác nhau về SoC, nên các giả thuyết pinmux và sơ đồ cũ chưa thể chuyển sang máy đích. | **NO-GO.** Đây là bằng chứng tiếp cận hai miền NOR trên một mẫu bên thứ ba. Độ bao phủ toàn thiết bị, tính toàn vẹn, bảo toàn dữ liệu và phục hồi vẫn thiếu. |
| Phục hồi stock qua hậu mãi | Xiaomi chỉ dẫn đến hỗ trợ khi đồng hồ vẫn không mở nguồn. Chưa công bố dịch vụ nào bảo đảm giữ đúng 2.2.111 hoặc dữ liệu. | **GO hỏi thông tin / NO-GO tự phục hồi.** Xác minh trước khả năng cứu hộ, phiên bản trả về và chi phí với Xiaomi. |

Nguồn cho ma trận. [Xiaomi cập nhật](https://www.mi.com/global/support/faq/details/KA-484667/) · [ProbeWatch](https://cperales.github.io/probewatch/firmware-flashing/) · [SFTool GUI](https://docs.sifli.com/projects/sftool/zh_CN/get-started/) · [Impeller](https://docs.sifli.com/projects/sdk/latest/sf32lb55x/tools/Impeller/Impeller_UM.html) · [SiFli 52x](https://wiki.sifli.com/en/hardware/SF32LB520-3-5-7-HW-Application.html) · [Byterialab](https://blog.byterialab.com/reversing-the-xiaomi-redmi-watch-through-crafted-watchfaces/#0x02-hardware).

### Dụng cụ và ngân sách dự kiến

Giá dưới đây là mốc tham chiếu đọc ngày 18/12/2026. Chi phí F4.0 thực tế **0 đồng**. Chưa chọn phụ kiện và chưa mua. Giá USD chưa quy đổi, chưa gồm thuế, vận chuyển, dây hoặc adapter.

| Phạm vi tương lai | Thiết bị hoặc dịch vụ | Mốc chi phí |
|---|---|---|
| Nhận dạng và kiểm tra build 52x | Đồng hồ đóng kín, iPhone đã ghép, hộp/nhãn, máy Windows và SDK hiện có | **0 đồng**, không cần mua kit để build. |
| Thẩm định runtime trên board tham chiếu 52x | Kit có BSP phù hợp hoặc mượn kit. Chọn theo mã chip, bộ nhớ, LCD và đầu debug đã được nhà sản xuất công bố. | **0 đồng nếu mượn**. Giá mua cần báo giá đúng mã kit. |
| UART và debug trên kit | Adapter UART đúng mức logic theo board, probe được SDK hỗ trợ, dây/adapter đúng đầu nối. | USB–UART mẫu Adafruit **9,95 USD**. J-Link EDU Mini **76 USD** từ SEGGER với điều kiện sử dụng giáo dục/cá nhân. Hai giá là tham chiếu dụng cụ, chưa xác nhận phù hợp điện hoặc công cụ nạp đối với đồng hồ. |
| Chẩn đoán board hoặc nghiên cứu NOR được duyệt riêng | Mẫu thử riêng, đồ gá/adapter đúng package NOR, programmer có hỗ trợ chip và mức điện, thiết bị đo nguồn/tín hiệu, dịch vụ phòng lab có kiểm soát ESD. | Giá đồng hồ tham chiếu **880.000–909.000 đồng** theo Xiaomi Việt Nam. Dụng cụ chuyên dụng và dịch vụ chờ báo giá khi có BOM và phạm vi kiểm thử. |
| Phục hồi tại Xiaomi | Trung tâm dịch vụ ủy quyền, xác nhận đúng model, vùng và phiên bản stock có thể trả lại. | Giá do trung tâm báo theo tình trạng và bảo hành. |

[Mốc USB–UART](https://www.adafruit.com/product/954) · [Mốc J-Link và điều kiện sử dụng](https://shop-us.segger.com/product/j-link-edu-mini-8-08-91/) · [Giá Xiaomi Việt Nam](https://www.mi.com/vn/product-list/watches/) · [Hậu mãi Xiaomi](https://www.mi.com/vn/support/warranty/).
