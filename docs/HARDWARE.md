# Phần cứng — hồ sơ F1

Đối chiếu 18/12/2026. Thiết bị đích là Redmi Watch 5 Active **M2351W1 / 2.2.111** theo thông tin người dùng. Mã vùng `n65agl` Global có trong danh mục OTA, chưa xác minh trực tiếp trên đồng hồ. Bản công bố EU của Xiaomi ghi phiên bản phần cứng `LTAM608` và phần mềm vô tuyến `V2.1.41`. Đây là mốc nhận dạng của hồ sơ chứng nhận. Revision bo mạch và cấu hình phần cứng trên máy chạy 2.2.111 còn bỏ ngỏ. [Tuyên bố EU của Xiaomi](https://i02.appmifile.com/502_operatorx_operatorx_xm/29/08/2026/2fcc090840966c72db4fc1b0b1e0df.pdf) · [Danh mục Global 2.2.111](https://xmfirmwareupdater.com/wearables/redmi-watch-5-active/n65agl/2.2.111/).

## SF32LB55x, kit 551-HDK và đồng hồ

Datasheet SiFli phân biệt SF32LB551 với LB553, LB555 và LB557 theo package và ngoại vi. SF32LB551 dùng QFN68L và có hai lõi Cortex-M33, HCPU tối đa 240 MHz và LCPU tối đa 48 MHz. Phiên bản đóng gói quyết định cấu hình bộ nhớ tích hợp và giao diện màn hình khả dụng. ProbeWatch suy ra họ SF32LB5x từ firmware 2.2.111 và để ngỏ SKU. Byterialab báo cáo SF32LB551 trên mẫu đã mở, chưa nêu phiên bản firmware. [Datasheet SF32LB55x V1.6, bảng Product Series](https://downloads.sifli.com/silicon/DS0001-SF32LB55x-Datasheet%20V1p6.pdf#page=8) · [Quy cách mã chip SiFli](https://github.com/OpenSiFli/SiFli-Wiki/blob/main/source/en/silicon/%E8%8A%AF%E7%89%87%E5%9E%8B%E5%8F%B7%E6%8C%87%E5%8D%97.md) · [ProbeWatch](https://cperales.github.io/probewatch/device/) · [Byterialab, phần cứng](https://blog.byterialab.com/reversing-the-xiaomi-redmi-watch-through-crafted-watchfaces/#0x02-hardware).

SDK OpenSiFli hỗ trợ họ SF32LB55 từ v2.3.0. Danh sách board v2.5.2 ghi 551-HDK là `EH-SS6600A8`, BSP `eh-lb551`, có cấu hình HCPU và LCPU. BSP có lựa chọn bộ nhớ cho các package 6600/551 và có pinmux, khởi tạo board cùng bảng phân vùng riêng. SDK v2.5.2 còn giữ thư mục 551-EVB (`ec-lb551xxx`), được tài liệu xếp vào nhóm board ngừng duy trì. Kiểm tra danh mục `customer/boards` đúng tag v2.5.2 không tìm thấy target mang tên M2351W1, n65agl, Redmi hoặc Xiaomi. [Danh sách board v2.5.2](https://docs.sifli.com/projects/sdk/v2.5.2/sf32lb52x/supported_boards/index.html) · [BSP và cấu hình package tại tag v2.5.2](https://github.com/OpenSiFli/SiFli-SDK/blob/v2.5.2/customer/boards/eh-lb551/Kconfig.board).

| Hạng mục | Bằng chứng trên M2351W1 hoặc mẫu Watch 5 Active | Còn thiếu để phát triển cho board đích |
|---|---|---|
| Màn hình và đèn nền | Xiaomi công bố LCD 2 inch, 320 × 385. | Mã panel/IC, bus, chân reset và đèn nền, trình tự cấp nguồn, cấu hình ngủ/thức và thông số thời gian. |
| Cảm ứng | Xiaomi mô tả thao tác và xử lý sự cố cảm ứng ở cấp sản phẩm. | Mã controller, bus/địa chỉ, chân reset/IRQ, trình tự khởi tạo và ánh xạ tọa độ theo revision. |
| Flash và boot | Byterialab báo cáo đọc hai chip NOR ngoài 16 MiB và 8 MiB trên một mẫu. WatchU OS nêu mã chip 8 MiB khác với bài Byterialab. Chưa rõ đó là khác biệt revision hay khác biệt mô tả. | Mã chip thực tế, bộ nhớ tích hợp nếu có, sơ đồ kết nối, phân vùng và vùng cấu hình boot theo revision. |
| Pin, nguồn và sạc | Xiaomi công bố 470 mAh và sạc từ tính. Hồ sơ EU liệt kê pin BW42. | IC sạc hoặc sơ đồ PMU trên board, đường đo pin và nhiệt độ, hiệu chuẩn, ngưỡng bảo vệ và hành vi khi ngủ, pin yếu hoặc mất nguồn. |
| Bluetooth, nút và rung | Hồ sơ iOS trước F0 ghi nhận GATT. ProbeWatch quan sát SPP trên 2.2.111. | Cấu hình LCPU/radio, đường dữ liệu dẫn đường từ iPhone, pinmux nút/rung và driver theo board. |

Nguồn cho thông số và các khác biệt nằm trong [danh mục bằng chứng](../research/EVIDENCE.md#f1--nguồn-đối-chiếu-bổ-sung). Các bảng của 551-HDK giúp xác định những hạng mục cần đối chiếu khi phát triển BSP. Chúng xác nhận cấu hình của kit SiFli.
