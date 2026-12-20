# W0.10 — Khả năng phục hồi khi mặt đồng hồ lỗi

20/12/2026 · Redmi Watch 5 Active M2351W1 · mẫu OTA Global n65agl V2.2.111 · Windows x64 · 0 đồng

**NO-GO cho thử trên đồng hồ.** Tìm thấy đường chọn thay thế khi không tìm thấy ID và đường phát hiện nhiều lần reset gần nhau. Chưa chứng minh đường nào đưa máy về mặt mặc định sau lỗi render, duy trì ghép nối iPhone và cho phép gỡ mặt lỗi. Không có ca phục hồi bootloop thỏa cả ba điều kiện trong các nguồn đã đối chiếu.

## Phương pháp và giới hạn

Dùng lại bản cục bộ từ [M2.1](QJS_RUNTIME_RESEARCH.md), kiểm tra trước khi đọc. MD5 OTA khớp `3b86d2fa0b2572e42bd09b4bfd2da6eb`. Giải nén lại 545 khối, kiểm tra độ dài, EOF từng luồng và biên cuối. Không thay đổi đầu vào.

| Đối tượng | Byte | SHA-256 đo lại |
|---|---:|---|
| OTA | 3.452.039 | `c3aa723aed0987faec8d568aa25226c35ff2c8e0370b6c9c367b824307e6358e` |
| image1 | 5.578.752 | `3b903d064de7e82b9237900d6e6760a52fb606748226b4914a787b201fd803b2` |

Địa chỉ hex trong báo cáo là **offset tệp image1**, trừ khi ghi rõ RAM. Theo [M2.3](RPK_RUNTIME_REGISTRATION_RESEARCH.md), địa chỉ liên kết XIP bằng offset cộng `0x12026000`, bản đồ phân tích ProbeWatch cộng `0x12000000`. Dùng Python chuẩn và GNU Arm objdump đã có, chế độ Thumb. Lần theo BL trực tiếp, literal, lệnh so sánh, đích nhảy có điều kiện và bảng TBB. Với mã sao chép sang RAM, đối chiếu scatter trước khi giải nghĩa. Không thực thi mã OTA. Tên hàm theo chuỗi log chỉ giúp định hướng. Các callback gián tiếp, tác vụ song song và dữ liệu lưu trên máy chưa quan sát được.

## Luồng khởi động và tải danh sách

Sơ đồ mô tả thứ tự gọi trong một nhánh nếu các lời gọi trước đó trả về. Mũi tên không biểu thị một mốc thời gian đo trên máy.

```text
0xb71e8 -> 0x16666c(0)
    |-- 0x168750() != 0 -> 0x8a94c -> 0x237518 -> 0xd4ff0
    |                       chờ hai bit trạng thái nội bộ
    |-- 0x166702 -> 0x2af590 (nạp dữ liệu)
    |-- nếu đủ điều kiện -> 0x334a0 (kiểm tra các lần reset)
    |       |-- cờ = 1 -> dọn trạng thái -> yêu cầu reboot
    |       '-- không kích hoạt -> tiếp tục
    v
0xb71f2 -> 0x1c075c (khởi tạo GUI)
0xb720e -> 0x6a018 (duyệt bảng đăng ký clock)
0xb7218 -> 0x16666c(1)
0xb721c -> 0x2a99cc (đọc watchface_order)
    |-- bản ghi 72 byte và trường kiểm tra khác 0 -> duyệt mục có hiệu lực
    '-- nhánh còn lại -> 0x189f48(0) quét lại
```

- Nhánh BLE có điều kiện tại `0x16668a–0x166696`. Từ `0x8a97e` gọi `0x237518`, khởi tạo qua `0xd4ff0` với callback tại `0xd5036` và `0xd5060`. Vòng `0x237520–0x237532` đợi hai bit thấp cùng bật. Chưa biết ý nghĩa đầy đủ của các bit. Không suy ra quảng bá, kết nối iPhone, xác thực phiên hoặc dịch vụ gỡ đã sẵn sàng. Không có số đo thời gian trước khung hình đầu.
- GUI đăng ký callback và lưu trạng thái ở `0x1c075c–0x1c07ca`. Vòng `0x6a024–0x6a05e` gọi đăng ký khi các trường con trỏ hợp lệ. Đây là thứ tự khởi tạo cục bộ. Chưa nối được thời điểm callback màn hình Clock đầu tiên với lúc hoàn tất mọi tác vụ nền.
- `0x2a99d6` lấy tên watchface_order. Lần đọc ở `0x2a9a32` được kiểm tra với 72 và trường 16 bit ở `0x2a9a36`. Nhánh thường duyệt tối đa ba mục, chỉ gọi `0x189f48` cho mục có trường +6 khác 0. Nhánh khác truyền 0 tại `0x2a9af4`. Quét lại danh sách không chứng minh bỏ chọn mặt đang lỗi.
- Hai đường ở `0x189fae` và `0x18a072` gọi `0x2a939c`, kiểm tra kết quả khác 0 rồi gọi `0x16b0a8` và kiểm tra tiếp. Nhánh trả 0 có thể tiếp tục vòng duyệt. Tại `0x2a93b4` chỉ nhánh có từ đầu `0x1232455a` đi vào vòng gọi `0x2a9c34` ở đây. Đường so sánh tại `0x2a943e–0x2a9448` nhận diện riêng `0x1234a55a` của mẫu Gen2. Không gán nhầm bộ đọc bảng ở nhánh thứ nhất cho tất cả ảnh Gen2. Chưa nối được lỗi DEFLATE tới nhánh chọn mặt dự phòng.

## Cài, chọn, lưu ID và kích hoạt

[ProbeWatch](https://cperales.github.io/probewatch/watchface-installers/) ghi nhận cài mặt thông thường trên 2.2.111 qua luồng chuẩn bị, truyền khối, kết thúc rồi kích hoạt. Kiểm tra chéo trong image1 cho thấy các đoạn sau. Chưa chứng minh một chuỗi gọi liên tục từ mọi biến thể truyền tới lần vẽ thành công.

1. Ở `0x29c654` chỉ một nhánh theo loại truyền mới đi tiếp tới kiểm tra tại `0x29c682`. Hàm `0x2a9b8c` so bốn byte đầu và trả 0 khi sai. Không suy rộng nhánh này cho mọi kiểu upload hoặc xem kiểm tra header là kiểm tra khả năng render.
2. Hai nơi `0xd438c` và `0xd48e0` gọi `0x12ef50`. Trong đường xử lý hoàn tất có log thành công, các điều kiện tại `0x12ef8e`, `0x12ef98` và `0x12eff0` tách nhiều trường hợp. Nhánh `0x12f026` gọi `0x101e3c`. Cả hai đích `0x101f00` và `0x101f1c` gọi setter ID. Chỉ nhánh đầu tiếp tục ghi tên Watchface và gọi với tên Clock. Hoàn tất truyền và hiển thị là hai mốc riêng.
3. Kiểm tra độc lập từ phía khởi tạo Clock cho thấy **setter chạy trước callback khởi tạo mặt trên nhánh này**.

```text
0x232f8c, sự kiện 0 -> 0x232f9e
  0x233012 -> 0x19128c -> 0x19f7e4 đọc mục 0x8017
  0x233016 -> 0x187868 duyệt danh sách, so hai tên
    khớp -> dùng descriptor tìm được
    hết danh sách -> trả 0 -> 0x23301e lấy nút đầu trừ 60
  0x233048 -> 0x198d00 với descriptor +20
    cập nhật cờ chọn -> lưu con trỏ RAM -> setter 0x8017, 16 byte
  0x23304e -> cập nhật descriptor hiện hành
  0x23306a -> 0x69a20, yêu cầu trạng thái 1
    nếu cần khởi tạo và có callback -> BLX tại 0x69c3a
```

- Con trỏ Thumb của hàm sự kiện xuất hiện tại `0x49eb24`. `0x187884–0x1878ac` duyệt tới nút canh, so hai trường ở +20 và +36 của descriptor. Khi không khớp, `0x18d0ec` trả địa chỉ đầu danh sách, sau đó tải con trỏ đầu. Chưa thấy kiểm tra ID mặc định cố định hoặc bảo đảm danh sách không rỗng trên nhánh này. Nếu ID còn hợp lệ nhưng ảnh gây lỗi, điều kiện không tìm thấy ID có thể không xảy ra.
- `0x198d00` bỏ qua đầu vào null. Nếu có ID, `0x2a98b4` so và điều chỉnh cờ chọn, `0x18fb94` lưu con trỏ RAM. `0x167a9c` đặt đối số thứ tư bằng 0 rồi vào `0x11d5b0`. Nhánh cập nhật có thay đổi đánh dấu byte +12, tại `0x11d660` bỏ qua đường ghi tiếp khi đối số này bằng 0. **Xác minh thời điểm yêu cầu cập nhật trong bộ nhớ. Chưa xác minh thời điểm ghi bền vững, tính nguyên tử hay ID sau mất nguồn.**
- `0x69a50` cho phép trả sớm nếu đã cùng trạng thái. Với trạng thái cũ 0 và đích 1, TBB ở `0x69a64` đến `0x69afc`, rồi `0x69c0e`. Khi callback tồn tại, sau BLX tại `0x69c3a` đường trả bình thường cập nhật trạng thái ở `0x69c3e` mà không kiểm tra mã trả về trước đó. Chưa biết callback có tự xử lý lỗi hay không. Chưa chứng minh hồi phục khi lỗi giải nén, lỗi cấp phát, treo hoặc reset giữa lúc vẽ. [27 ngoại lệ EOB](GEN2_PACKAGE_VALIDATOR.md) vẫn là kết quả công cụ offline.

## Phát hiện reset liên tiếp

**Có cơ chế phát hiện lặp có điều kiện trong mã. Chưa xác minh cơ chế cứu mặt đồng hồ.**

| Bước | Bằng chứng lệnh và điều kiện |
|---|---|
| Cho phép kiểm tra | `0x16670c` đọc qua `0x19d448(9)`. Tại `0x1667a6–0x1667b8`, chỉ gọi `0x334a0` nếu giá trị có dấu âm, `0x19ffb8` khác 0 và `0x1a196c` bằng 0. Chưa xác định đầy đủ ý nghĩa runtime của các cổng này. |
| Lịch sử | `0x334a6–0x334ce` lấy mốc từ dữ liệu thời gian và đọc bản ghi 28 byte. Kiểm tra dấu nhận diện, bộ đếm 16 bit tại +4 và các mốc từ +8. Nếu dấu không khớp, khởi tạo đếm 1. |
| Ngưỡng | Khi dấu hợp lệ và bộ đếm **đã ≥ 4** lúc đọc, `0x33518–0x33520` xét hiệu không dấu giữa mốc +20 và +8 **≤ 63**. Đây là các mốc trước khi thêm mốc hiện tại. Không khẳng định đơn vị giây hoặc số reboot cần thiết trên máy. |
| Hành động | Nếu đạt, `0x33522` gọi `0x69fd0` duyệt, tháo và giải phóng các nút của cùng danh sách RAM dùng trong tra ID. `0x3352a` đặt cờ. Khi đã xét ngưỡng, bộ đếm được đưa về 0 trước khi thêm mốc mới, kể cả khi hiệu quá lớn. Không thấy chọn một ID mặc định cụ thể tại đây. |
| Sau kiểm tra | Cờ khác 0 tại `0x1667be` dẫn đến `0x1911ec` và `0x2af538`. Có nhiều lời gọi khởi tạo và thao tác vùng lưu trữ căn 4 KiB. Sau `0x27cf20`, nếu cờ vẫn bật thì xóa cờ và gọi `0x162806`. Chưa định danh đủ dữ liệu bị tác động. Không bảo đảm giữ cấu hình, dữ liệu hoặc ghép nối. |

Đối chứng reboot qua scatter-load ở `0x49bee8` cho vùng RAM bắt đầu `0x200577c0`. Đích Thumb `0x20061cf1` tương ứng offset `0x51fcb8`. Từ đó có đường tắt ngắt, chuyển sang `0x51abc8`, đặt bit 2 của thanh ghi điều khiển PMU rồi chờ ở `0x51ac0e`. Đối chiếu SDK SiFli v2.5.2 cục bộ với [địa chỉ PMUC](https://github.com/OpenSiFli/SiFli-SDK/blob/v2.5.2/drivers/cmsis/sf32lb52x/register.h#L400), [bit REBOOT](https://github.com/OpenSiFli/SiFli-SDK/blob/v2.5.2/drivers/cmsis/sf32lb52x/pmuc.h#L62) và [HAL_PMU_Reboot](https://github.com/OpenSiFli/SiFli-SDK/blob/v2.5.2/drivers/hal/bf0_hal_pmu.c#L659). Đây là bằng chứng yêu cầu reboot, chưa chứng minh lần boot tiếp theo thành công. Không thử kích hoạt.

## Gỡ mặt và bằng chứng thực tế

`0x168ea8` nhận ID, duyệt danh sách tới khi khớp và có trường +72 khác 0. `0x168ed0–0x168ede` chọn nút kế, hoặc nút trước nếu gặp nút canh, rồi gọi setter. Sau đó mới có thao tác dọn và tháo nút. Có nơi gọi ở `0xd472a`, `0xd4a56` và `0xd4a6e`. Chưa chứng minh mọi đường gỡ từ xa đi qua hàm này, việc xóa bền vững, hay xử lý khi không có nút thay thế hợp lệ.

| Nguồn | Quan sát | Giới hạn |
|---|---|---|
| [Xiaomi FAQ REDMI Watch 5 Active](https://www.mi.com/uk/support/faq/details/KA-483511/) | Hỗ trợ gỡ trên đồng hồ hoặc trong Mi Fitness khi kết nối. Mặt mặc định được bảo vệ khỏi xóa. Có khởi động lại cưỡng bức. | Một mặt mặc định tồn tại không bảo đảm tự chuyển về mặt đó. Khởi động lại không chứng minh bỏ chọn ID. |
| [ProbeWatch, thử ngày 29/11/2026](https://cperales.github.io/probewatch/watchface-installers/) | Trên 2.2.111, gỡ mục truyền dở đã giải quyết trạng thái tiếp tục truyền cũ. | Trường hợp xử lý được trên thiết bị còn đáp ứng. Chưa xác nhận gỡ khi lặp reboot hoặc bảo toàn phiên iPhone. |
| [xag, Mi Create #140](https://github.com/ooflet/Mi-Create/issues/140#issuecomment-6240001974) | Báo reboot trên profile 3651 rồi chạy được mẫu nền khác sau thay đổi mã hóa. | Không xác định firmware, số lần reboot, trình tự thoát lỗi hoặc tính liên tục ghép nối. |
| [Tech HUD VI, nhật ký](https://github.com/khahdihdz/redmi-watch-5-active-tech-hud-vi/blob/45dd5e4a7bd95eee07433abdd465ddc877d4a5d3/docs/device-test.md) | Reboot khi chọn một số bản cũ. Tác giả ghi nhận cấu hình khác hoạt động. | Khuyến nghị xóa và quay về mặc định trong nhật ký chưa phải quan sát fallback tự động. Thiếu firmware và log khởi động sau lỗi. |

## Ma trận quyết định

| Trường hợp | Mức xác minh | Quyết định |
|---|---|---|
| Máy hoạt động, có UI hoặc Mi Fitness kết nối | Gỡ thông thường có tài liệu. Một ca gỡ truyền dở được báo cáo. | GO ghi nhận bằng chứng. Không thao tác máy. |
| Không tìm thấy ID | Có nhánh chọn nút đầu trong mã | NO-GO coi đây là mặt mặc định an toàn. |
| Reboot đơn lẻ | Có báo cáo reboot khi chọn, thiếu theo dõi liên tục để đếm chính xác | NO-GO suy ra fallback hoặc bootloop. |
| Fallback thành công | Cần thấy đổi sang mặt tốt, vào UI ổn định, giữ ghép nối và qua lần mở tiếp theo | Chưa xác minh. |
| Bootloop liên tục | Cần chuỗi boot lặp, cùng nguyên nhân và không tới UI ổn định. Có logic phát hiện reset chung, thiếu bằng chứng thoát vòng lặp. | NO-GO dựa vào bộ đếm hoặc cửa sổ BLE. |
| Xuất BIN, cài mặt, thử lỗi, dẫn đường thật | Chưa có bằng chứng phục hồi đáp ứng ràng buộc | NO-GO. |

**GO cho W0.11 chỉ nghiên cứu offline sau nghiệm thu.** Ưu tiên tìm báo cáo hoặc log đã ẩn định danh có sẵn cho đúng firmware, ghi trình tự chọn mặt, thời điểm mất kết nối, lần boot, mặt xuất hiện sau đó và khả năng gỡ khi iPhone vẫn ghép nối. Không yêu cầu tái tạo lỗi. Đánh giá riêng việc duy trì liên kết Mi Fitness theo [ROADMAP](ROADMAP.md). Nếu cần reset hoặc hủy ghép nối, giữ NO-GO. Không truy xuất khóa thật, kết nối, sửa firmware, chạy compiler hay tạo gói.

## Kiểm tra hồi quy

Windows đạt CTest 2/2, web 14/14, RGB565, widget 17/17, LVGL headless, mock, decoder 19/19, encoder 6/6, validator 14/14, builder 14/14, renderer 10/10. Các bài này kiểm tra mã dự án. Không bài nào đo khả năng phục hồi của đồng hồ.
