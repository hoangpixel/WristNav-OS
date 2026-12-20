# W0.12 — Bootloop Recovery Deep Investigation

Redmi Watch 5 Active M2351W1 · Global n65agl V2.2.111 · 20/12/2026 · 0 đồng

**NO-GO cho W1.0.** Nhánh xử lý reset yêu cầu xóa sector chứa bản ghi liên kết cục bộ. Nếu lệnh thành công và không có ghi bù, lần đọc kế tiếp sẽ đặt cờ liên kết về 0. Ngay cả khi đồng hồ hiện lại giao diện, điều kiện giữ Mi Fitness trên iPhone vẫn chưa đạt. Chưa có bằng chứng đồng hồ thực thi nhánh này sau lỗi mặt đồng hồ.

## Phạm vi và cách kiểm chứng

Tiếp nối [W0.10](WATCHFACE_RECOVERY_INVESTIGATION.md) và [W0.11](PROBEWATCH_MIFITNESS_COEXISTENCE.md). Đã kiểm lại SHA-256 của hai tệp cục bộ. Chỉ đọc mã Thumb, đối chiếu thanh ghi, đối số, đích nhảy và mô phỏng số học. Không đọc dữ liệu thiết bị, chạy firmware, tạo gói hay thử Bluetooth.

| Đầu vào | SHA-256 |
|---|---|
| OTA stock | `c3aa723aed0987faec8d568aa25226c35ff2c8e0370b6c9c367b824307e6358e` |
| image1 | `3b903d064de7e82b9237900d6e6760a52fb606748226b4914a787b201fd803b2` |

Các địa chỉ mã dưới đây là offset hex trong image1, XIP cộng 0x12026000. Địa chỉ dữ liệu là địa chỉ ánh xạ tuyệt đối hoặc độ lệch hex từ cơ sở đã ghi. Độ dài tính theo byte thập phân. VERIFIED chỉ áp dụng cho thao tác tĩnh xác định được. OBSERVED là báo cáo thực nghiệm có phạm vi riêng. HYPOTHESIS là suy luận có điều kiện. UNKNOWN là thiếu chứng cứ.

## Luồng khởi động và điều kiện

```text
b7158 -> 1d6050 khởi tạo RAM
b71e8 -> 16666c(0) -> 166702 gọi 2af590
                         |-> 1911ec mặc định, thử đọc cấu hình
                         |-> 25c8dc đọc bản ghi liên kết
                         |-> 25b624 đọc bản ghi phụ
16670c -> 19d448(9) -> R4
16678a -> 17b2f4 xử lý marker riêng
1667a6 -> R4 âm AND 19ffb8 != 0 AND 1a196c == 0
    sai --------------------------------------------------+
    đúng -> 334a0 đọc lịch sử                             |
            nếu đủ bốn và delta <= 63 -> 69fd0, đặt cờ    |
            cập nhật lịch sử                              |
            cờ khác 0 -> 1911ec -> 2af538                 |
1667d8 <- 27cf20 xóa BKP9R <------------------------------+
1667de -> đọc lại cờ
    khác 0 -> hạ cờ -> 162806 -> yêu cầu reboot PMU
    bằng 0 -> tiếp tục khởi tạo bình thường
```

- 19d448 đọc 0x500cb030 + 4 × 9. 27cf20 ghi 4 byte 0 tại cùng 0x500cb054 kể cả khi bỏ qua lịch sử trên luồng này. Đối chiếu SDK v2.5.2 [RTC_BASE](https://github.com/OpenSiFli/SiFli-SDK/blob/v2.5.2/drivers/cmsis/sf32lb52x/register.h#L401), [BKP9R](https://github.com/OpenSiFli/SiFli-SDK/blob/v2.5.2/drivers/cmsis/sf32lb52x/rtc.h#L33) và [PMU reboot](https://github.com/OpenSiFli/SiFli-SDK/blob/v2.5.2/drivers/hal/bf0_hal_pmu.c#L659). BGT sau so sánh với −1 loại giá trị không âm. Chưa gán dấu âm cho riêng watchdog hay lỗi đồ họa.
- 19ffb8 đọc byte đầu của bản ghi liên kết đã nạp. Cổng chỉ kiểm tra khác 0. Chưa chứng minh phiên đang kết nối hay tài khoản còn hợp lệ trên máy chủ.
- 1a196c trả 1 nếu word tại 0x6039f9f0 bằng 0xaaabacad. Trường hợp này bỏ qua lịch sử. Trước đó 17b2f4 với cùng marker yêu cầu ghi 8.356 byte từ 0x6039fb70 tới 0x134c6000 + 0x15000 qua 1a1c2c. Đây là đường riêng, mục đích marker chưa rõ.
- 3352a đặt byte 0x2006b0ac. 1667e4 hạ byte này trước yêu cầu reboot. Theo ánh xạ RAM W0.10, 51fcb8 dẫn tới 51abc8 và vòng chờ. Chưa có xác nhận reboot hoàn tất.

### Vì sao ngưỡng là 63 giây

334a6 gọi 19f940 lấy thời gian lịch qua 16273e và 161726. 18f1dc điều chỉnh tháng/ngày rồi gọi 19d6b8. Phép tính tương đương giây + 60 × (phút + 60 × giờ) + số ngày 16 bit × (675 × 128). Hệ số ngày bằng 86.400. 18f208 cộng thêm byte có dấu nhân −900, có thể là hiệu chỉnh múi giờ. Chưa xác nhận nguồn đồng bộ, độ chính xác hoặc tính đơn điệu.

334ce đọc 28 byte tại 0x13528000. Marker 0xaaaaaaaa ở +0, số đếm u16 ở +4, bốn mốc u32 ở +8, +12, +16, +20. Chưa gán nghĩa các byte còn lại. Khi marker sai, khởi tạo lại với mốc hiện tại và đếm 1. Khi đếm đã ≥4, 33518–33520 so sánh hiệu unsigned của **mốc thứ tư và thứ nhất đã lưu**. Sau so sánh cả hai nhánh đều bắt đầu nhóm mới. Lần xét thứ năm có thể cách rất xa lần thứ tư. Không có căn cứ gọi đây là cửa sổ trượt hay năm lần reboot trong 63 giây.

Mô hình Python độc lập đã kiểm tra 8/8 trường hợp với mốc mới 5000, giả định ghi thành công và cờ ban đầu bằng 0. Bảng dùng giây giả lập. Không mô phỏng lỗi nguồn hoặc lịch sử bị hỏng.

| Mốc trước | Cổng | Đặt cờ | Đếm sau |
|---|---|---|---|
| Trống | Đủ | Không | 1 |
| 0,21,42 | Đủ | Không | 4 |
| 0,21,42,63 | Đủ | Có | 1 |
| 0,21,42,64 | Đủ | Không | 1 |
| 10,11,12,9 | Đủ | Không, hiệu modulo 2³² | 1 |
| 0,21,42,63 | BKP9R bằng 0 | Không | 4 |
| 0,21,42,63 | Cờ liên kết bằng 0 | Không | 4 |
| 0,21,42,63 | Marker đặc biệt | Không | 4 |

## Bằng chứng trực tiếp về bản ghi liên kết

Ba đường độc lập cùng trỏ tới B = 0x134f4000.

1. **Ghi thông thường.** 19cbd6–19cc00 ghép marker bốn byte 0xaa với 164 byte từ 0x603a3f58, gọi 1a1c2c(B, 0, buffer, 168). Chuỗi user_account_data đi kèm hai byte ở +0 và +102. Đây là đối chứng về nơi lưu, chưa thấy lời gọi khôi phục tương ứng sau thao tác xóa.
2. **Nạp khi boot.** 2af946 gọi 25c8dc đọc 200 byte. Nếu cả bốn byte marker hợp lệ, 25c914 sao chép 164 byte từ +4 vào cùng RAM. +102 chỉ giữ 0xaa hoặc 0xbb, còn lại về 0. Nếu marker sai, 25c92c đặt +0 và +1 về 0 rồi xóa 101 byte từ +2. Log ở 25c940 dùng +0 cho log_bind112 và +102 cho phone_device_type. 19ffb8 kiểm tra đúng byte +0. Trước đó b7158 đã xóa hai byte đầu và 162 byte kế.
3. **Xử lý reset.** 1667d4 → 2af54c → 10f18 → 1a1578(B, 0, 4096). Vùng yêu cầu xóa bao trọn cả 168 byte ghi và 200 byte đọc. Nếu lần đọc sau thấy sector trống, nhánh marker sai sẽ chạy. Đây là rủi ro cụ thể với liên kết cục bộ. Không suy ra vị trí khóa, thay đổi phía máy chủ hay xóa toàn bộ bond Bluetooth.

## Ma trận thao tác và vùng lưu trữ

1a1578 cộng hai đối số đầu, kiểm tra địa chỉ và độ dài chia hết cho 4096, khóa, gọi 1627f2 rồi mở khóa. 194d20 chuyển thẳng tới hàm này. 1627f2 đi qua 0x200642c9, tương ứng 522290 theo scatter-load. 1834a8 gọi đường ghi 1623ba. Với đầu ghi thẳng sector và phần thay đổi dưới 4096 byte, 1a1c2c đọc sector, sửa buffer, yêu cầu erase rồi ghi lại 4096 byte nếu có bộ nhớ. Chưa chứng minh tính nguyên tử hay kết quả vật lý. 1a1578 còn trả 0 sau mở khóa mà không chuyển tiếp kết quả driver.

Bảng ghi thao tác VERIFIED theo luồng tĩnh. Các hàng từ 2af544 tới 2af58c cùng yêu cầu qua cổng và cờ khác 0, giả định lời gọi trước trả về. Các vùng chưa xác định chủ sở hữu được giữ UNKNOWN. A = 0x134e0000, B = 0x134f4000.

| Điểm gọi / điều kiện | Đích và độ dài | Tác động và giới hạn |
|---|---|---|
| 33522 nếu hiệu đạt | Danh sách RAM 0x2006b7cc | 69fd0 tháo từng nút, giải phóng có điều kiện con trỏ +76, xử lý +72 nếu có rồi giải phóng nút. Danh sách rỗng trả ngay. |
| 2a9724 nếu +72 khớp đối tượng trong danh sách thứ hai và địa chỉ D ở +8 khớp một trong ba mục | D và D + 0xc7000, mỗi nơi 4096 | **Bổ sung cho W0.10**. 2a9758 xóa một word RAM, 2a9762 và 2a9774 gọi trực tiếp 1627f2. D phụ thuộc runtime. Không thể coi toàn bộ nhánh là chỉ dọn RAM. Chưa biết có mục khớp trước đăng ký mặt hay không. |
| 2a977c khi tìm thấy đối tượng | Con trỏ động | 172664 có callback gián tiếp, 137d0c duyệt và giải phóng tài nguyên lồng nhau, sau đó tháo nút. Chưa xác định mọi tác dụng của callback. |
| 3353a hoặc 3355c rồi 33584 mỗi lần qua cổng | B + 0x34000, 4096 | Erase rồi ghi cả sector, chỉ thấy sao chép 28 byte lịch sử vào buffer mới. Không bảo đảm phần đuôi giữ nguyên. |
| 1667d0 → 1911ec | RAM 0x603e1ec8, 0x603e0f58, 0x603bef98, 0x603cb36c | Sau chuỗi khởi tạo 2afc10, lần lượt xóa 8, 472, 5684, 5745 byte. Chưa phân loại hết các hàm con đặt mặc định. |
| 2af544 | A, 4096 | Erase sector đầu. 2af5b2 đọc 81920 byte, cần bốn byte 0xbc ở đầu để nạp phần thân. Mất marker có thể làm bỏ qua cả khối dù chưa xóa phần còn lại. |
| 2af548 → fae08 → 13ca04 | 0x12fb6000, 4096 | Erase. Xóa 170 byte RAM tại 0x603c9630 và 3 byte tại 0x6039e585. |
| 2af548 → 2349b4 → 147ef8 | 0x12f03000, 4096 | Qua 107f48 → 199278 → 2349d8. Đặt độ dài 98 và xóa 98 byte sau trường độ dài tại 0x6039a3b8, dọn cờ RAM. |
| 2af548 → 20b50c → 1225d0 | 0x134c0000, 8192 | Erase và xóa 12 byte RAM tại 0x603ca820. |
| 2af548 → 2889fc → 137970 | 0x13475000, 4096 | Erase và xóa 86 byte RAM tại 0x603ccc4c. |
| 2af548 → 47894 → 128a28 | 0x134c2000, 4096 | Erase, chủ sở hữu UNKNOWN. |
| 2af54c → 10f18 | B, 4096 | Erase vùng bản ghi liên kết đã đối chiếu ở trên. |
| 2af550 → 2ae718 | B + 0x39000, 4096 | Erase, chủ sở hữu UNKNOWN. |
| 2af554 → f3060 | B + 0x29000, 4096 | Erase, đặt lại RAM 0x6039e250, các cờ ở 0x603d4c30 và bảng từ 0x603dea6c qua f2cc4. |
| 2af558 → 1d60d4 → 186c80 nếu cấp phát được | B + 0x2c000, 646 | Ghi mặc định dữ liệu ngày. Marker 4 byte, 11 + 15 byte cấu hình từ 0x6039e200 và 616 byte vừa xóa tại 0x603e1680. |
| 2af55c → 10b9c | B + 0x30000, 4096 | Erase. 25b624 đọc 8 byte, marker sai đưa word 0x6039e1dc về 0. Đối chiếu đường ghi 2662cc. Ý nghĩa word UNKNOWN. |
| 2af560, 564, 568, 56c qua f2edc, fb484, f30b4, f30a4 | B + 0xa000, 0x5000, 0x35000, 0x37000 tương ứng, mỗi nơi 4096 | Bốn yêu cầu erase, chưa gán tên dữ liệu. |
| 2af570 → 266278 nếu cấp phát được | B + 0x38000, 73 | Ghi marker, 68 byte từ RAM 0x603b3748 + 476 thập phân và một byte cuối. |
| 2af574 → 209d18 rồi 2af584 | B + 0x1000, 12288 rồi 4096 | Erase ba sector rồi lặp sector đầu. |
| 2af58c → 1093c | 0x12f66000 + 0x4000 + i × 0x5000, i từ 0 đến 10 | 11 yêu cầu erase mỗi lần 4096, giữ khoảng cách giữa các đích. |

**Dữ liệu ngày có đường đọc lại.** 2af974 gọi 1b96ac đọc 8192 byte tại B + 0x2c000. Với marker 0xa4 lặp bốn lần, nó nạp 11, 15 và 612 byte rồi chép word +576 sang +612. Marker sai cũng gọi 1d60d4. Hai chuỗi save_app_daily_data và get_app_daily_data phù hợp với địa chỉ và bố cục hai chiều. Đây là rủi ro mất trạng thái ngày. Chưa xác định từng chỉ số sức khỏe, lịch sử đã đồng bộ hay bản sao trên điện thoại.

**Giới hạn truy vết.** Chưa giải hết callback, mọi ghi gián tiếp trong bộ khởi tạo, hành vi driver khi lỗi và các tác vụ đồng thời. Không dùng tổng độ dài yêu cầu để tính dữ liệu đã mất. 197822–19782a cũng gọi 69fd0 và 2af538 qua một đường khác có thêm 10bac. Chia sẻ hàm dọn dẹp chưa xác nhận hai quy trình tương đương factory reset. Chưa xác nhận xóa tệp theo tên hoặc xóa từng khóa FlashDB trong chuỗi trên.

## Lần boot tiếp theo và fallback

- Nếu BKP9R vẫn bằng 0 hoặc bản ghi B không được phục hồi, một cổng có thể đóng. Điều đó chỉ bỏ qua kiểm tra lịch sử. Lỗi khởi tạo giao diện vẫn có thể xảy ra.
- Nếu tới 6a018 và 2a99cc, có đường đăng ký lại và đọc watchface_order. Kiểm tra 72 byte, tối đa ba mục, hoặc quét lại qua 189f48(0). Có tham chiếu 0x135a8000 tại 18a032. Chưa ánh xạ đầy đủ mặt tải thêm, cache, cấu hình render, địa chỉ D, danh mục bền vững và vùng mặt mặc định. Không biết danh sách sau khi quét có còn mặt lỗi hay không.
- 233012 đọc ID qua 19128c, khóa 0x8017. 187868 tra theo hai tên. Khi không tìm thấy, 23301e dùng mục đầu nếu có. Chưa chứng minh đó là mặt mặc định. ID hợp lệ nhưng ảnh lỗi có thể qua tra cứu, tới setter 198d00 ở 233048 trước callback khởi tạo 69c3a. Chưa thấy cô lập ID lỗi, kiểm tra vẽ thành công rồi mới chọn, rollback hoặc chế độ an toàn.
- Setter cập nhật con trỏ RAM và truyền 16 byte qua 167a9c. Cờ thay đổi trong 11d5b0 chưa chứng minh ghi bền vững vì bỏ qua đường ghi ngay tại 11d660. Chưa nối được khóa này tới một sector xóa cụ thể. Không có bằng chứng qua thêm một lần reboot.

## Ba lớp kết nối và đối chứng

| Lớp | Sau nhánh dọn dẹp | Khoảng trống |
|---|---|---|
| Liên kết tài khoản Xiaomi | Bản ghi cục bộ nằm trong vùng bị yêu cầu xóa. | Trạng thái tài khoản phía Xiaomi và cơ chế tái lập tại chỗ chưa rõ. |
| Bluetooth pairing iPhone | Chưa ánh xạ kho bond trên đồng hồ với các sector trên. | iPhone còn nhớ thiết bị cũng không bảo đảm hai bên đồng nhất. Chưa chứng minh bảo toàn khóa xác thực ứng dụng. |
| Phiên hoạt động | Nếu reboot, phiên phải thiết lập lại. Chỉ khi dịch vụ sẵn sàng, liên kết và thông tin xác thực hai phía còn hợp lệ mới có cơ sở kỳ vọng kết nối lại. | Chưa thấy bằng chứng tự nối lại, đồng bộ sức khỏe, nhận thông báo, gọi hoặc giữ cấu hình sau nhánh này. Bản sao khóa phía iPhone không tái lập được toàn bộ trạng thái. |

- [ProbeWatch, FlashDB](https://github.com/cperales/probewatch/blob/e0f9ef229ca84c3db47eab9c61b09f046383c563/docs/firmware-symbols-flash.md) phân biệt del_kv, FAL và NOR. Không ánh xạ trực tiếp địa chỉ symbol của dự án đó sang offset ở đây. [Cài mặt](https://cperales.github.io/probewatch/watchface-installers/) và dọn truyền dở cần phiên hoạt động. Chưa chứng minh có thể can thiệp trước khi render.
- [Xiaomi, quản lý mặt](https://www.mi.com/uk/support/faq/details/KA-483511/) mô tả mặt mặc định được bảo vệ và thao tác gỡ bình thường. [Xiaomi, hủy liên kết](https://www.mi.com/global/support/faq/details/KA-484663/) xác nhận hủy liên kết dẫn tới factory reset và xóa dữ liệu, reset cũng tự hủy liên kết. Không tìm được quy trình chính thức phục hồi bản ghi mất mà giữ ghép nối.
- OBSERVED theo [xag](https://github.com/ooflet/Mi-Create/issues/140#issuecomment-6240001974) và [Tech HUD VI](https://github.com/khahdihdz/redmi-watch-5-active-tech-hud-vi/blob/45dd5e4a7bd95eee07433abdd465ddc877d4a5d3/docs/device-test.md) có reboot liên quan mẫu mặt. [Hướng dẫn xag](https://github.com/xag/watch-faces/blob/main/redmi-watch-5-active/README.md) dùng Android. Không có chuỗi quan sát xác nhận cùng firmware, kích hoạt nhánh, tự thoát vòng lặp, giữ iPhone và dữ liệu. Một reboot, một mẫu khác chạy được và phục hồi sau bootloop là ba kết quả riêng.

## Quyết định P0

| Điều kiện | Mức bằng chứng | Quyết định |
|---|---|---|
| Phát hiện bootloop | VERIFIED với bộ dò lịch sử reset có cổng, UNKNOWN độ bao phủ bootloop thực | GO đối chiếu offline |
| Chấm dứt bootloop | UNKNOWN, chỉ thấy yêu cầu reboot | NO-GO |
| Fallback watchface | HYPOTHESIS mục đầu an toàn khi mất ID | NO-GO |
| Bảo toàn FlashDB | UNKNOWN phạm vi phân vùng và ghi gián tiếp | NO-GO |
| Bảo toàn auth key | UNKNOWN lưu trữ và hiệu lực sau reboot | NO-GO |
| Bảo toàn account binding | VERIFIED yêu cầu xóa sector liên kết cục bộ, UNKNOWN phía máy chủ | NO-GO |
| Bảo toàn Bluetooth pairing iPhone | UNKNOWN kho bond | NO-GO |
| Bảo toàn dữ liệu sức khỏe | VERIFIED đường ghi mặc định dữ liệu ngày, UNKNOWN phạm vi mất dữ liệu | NO-GO |
| Mi Fitness kết nối lại | HYPOTHESIS nếu chỉ mất phiên | NO-GO |
| Phục hồi không factory reset | UNKNOWN, chưa chứng minh đường không phá hủy | NO-GO |

Chỉ mở lại đánh giá khi có bằng chứng độc lập đúng phiên bản về đường khởi động an toàn bỏ qua mặt lỗi, giữ hoặc tự khôi phục bản ghi liên kết và dữ liệu, giữ bond, xác thực, kết nối và chức năng qua reboot tiếp theo. Ưu tiên tài liệu chính thức hoặc quan sát đã công bố có đủ trạng thái trước và sau. Không tạo lỗi để thu bằng chứng. W1.0 vẫn cần xác nhận tương thích, cài đặt an toàn và phê duyệt riêng.
