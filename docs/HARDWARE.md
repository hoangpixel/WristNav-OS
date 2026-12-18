# Phần cứng — hồ sơ F0

| Thông tin | Bằng chứng và giới hạn |
|---|---|
| Redmi Watch 5 Active / M2351W1 | Người dùng cung cấp model. Tài liệu chính thức Xiaomi đối chiếu mã và tên sản phẩm. |
| Firmware 2.2.111 | Người dùng cung cấp phiên bản. Danh mục bên thứ ba ghi `n65agl` Global nhưng vùng và revision máy người dùng chưa được xác minh. |
| SoC | ProbeWatch suy ra họ SF32LB5x từ firmware 2.2.111, để ngỏ SKU chính xác. Byterialab báo cáo SF32LB551 trên mẫu nghiên cứu. |
| Màn hình | Xiaomi công bố LCD 2 inch, 320 × 385. IC điều khiển, cảm ứng, chân và trình tự cấp nguồn của board đích còn thiếu bằng chứng. |
| Bộ nhớ và ngoại vi | Byterialab mô tả hai chip flash trên mẫu của họ. Sơ đồ đầy đủ theo revision, phân vùng và cấu hình boot của máy người dùng chưa xác minh. |
| Nguồn và sạc | Tài liệu Xiaomi công bố pin 470 mAh và sạc từ tính. Điều khiển sạc và bảo vệ nguồn ở mức board còn thiếu tài liệu kiểm chứng. |
| BLE và Classic SPP | Hồ sơ iOS trước F0 ghi nhận metadata GATT. ProbeWatch đã quan sát SPP trên 2.2.111. Kênh dữ liệu dẫn đường từ iPhone còn là giả thuyết. |
| BSP | SDK có BSP kit 551-HDK. Chưa xác minh BSP M2351W1 cho màn hình, cảm ứng, rung, Bluetooth và quản lý nguồn. |

Nguồn và phiên bản tham chiếu nằm trong [danh mục bằng chứng](../research/EVIDENCE.md). Mọi đối chiếu board trong F0 giới hạn ở M2351W1.
