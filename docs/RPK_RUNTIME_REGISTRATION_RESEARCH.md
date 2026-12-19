# M2.3 — Khởi tạo bảng lệnh và đăng ký callback nhận lệnh trên HyperOS

**19/12/2026 · Redmi Watch 5 Active M2351W1 · OTA Global n65agl V2.2.111 · Phân tích offline · 0 đồng**

**Đã tái lập giá trị ban đầu của slot 20.** Trong mô hình khởi tạo, bốn byte tại `0x6039a248` tạo con trỏ đến hàm trả 0. M2.3 xác định được một đường đăng ký callback nhận lệnh chung tại **`0x6039cbb8`**, bên ngoài bảng. Chưa thấy bằng chứng ghi lại slot 20 sau khởi tạo. Giá trị khi máy nhận yêu cầu vẫn chưa biết.

**NO-GO cho cài hoặc chạy thử RPK trên đồng hồ.** Nếu cả ba yêu cầu đi qua cùng nhánh dự phòng với cùng điều kiện, mô hình dự đoán cả ba đều trả `status = 1`. Kết quả im lặng của `20/4` giới hạn khả năng giải thích của mô hình này.

## Đối chiếu với ProbeWatch

Baseline là [M2.2 tại 51457a8](https://github.com/hoangpixel/WristNav-OS/blob/51457a841e67d354e8b3238ef2469a78293a262a/docs/RPK_INSTALL_HANDLER_RESEARCH.md), [Draft PR #12](https://github.com/hoangpixel/WristNav-OS/pull/12). Khi kiểm tra ngày 19/12, ProbeWatch vẫn ở [e0f9ef2](https://github.com/cperales/probewatch/commit/e0f9ef229ca84c3db47eab9c61b09f046383c563). [#19](https://github.com/cperales/probewatch/issues/19#issuecomment-7295816584) và [#20](https://github.com/cperales/probewatch/issues/20#issuecomment-7867817127) đã đóng. Bình luận mới nhất ở #20 là [đề nghị kiểm chứng M2.2](https://github.com/cperales/probewatch/issues/20#issuecomment-7868106674) lúc 13:39:01 UTC, chưa có phản hồi độc lập. [#21](https://github.com/cperales/probewatch/issues/21) còn mở, chưa có bình luận hay kết quả chạy ứng dụng.

| Câu hỏi | ProbeWatch | WristNav M2.2 | WristNav M2.3 | Mức kết luận |
|---|---|---|---|---|
| Ai đặt giá trị ban đầu? | [Bản đồ symbol](https://github.com/cperales/probewatch/blob/e0f9ef229ca84c3db47eab9c61b09f046383c563/docs/firmware-symbols-lcpu.md#L68-L73) để ngỏ đích của slot 20 | Hai bộ giải nén cho cùng bảng | Mô hình lệnh Thumb xác định bốn lần ghi byte từ bản ghi scatter thứ ba | Tái lập tĩnh trong dự án |
| Đăng ký gì khi khởi tạo? | [Router và callback](https://github.com/cperales/probewatch/blob/e0f9ef229ca84c3db47eab9c61b09f046383c563/docs/commands-internal.md#L197-L216) | Xác định hàm gọi dispatcher | Xác định nơi lưu và nơi gọi callback chung, tách khỏi 24 con trỏ theo type | Có đường mã, chưa xác định thời điểm chạy |
| Slot 20 có đổi sau đó? | Chưa phân giải được hàm ghi | Chưa quan sát | Không có bản ghi scatter sau chồng lấn. Quét giới hạn chưa tìm thấy lệnh ghi thay thế | Chưa biết khi chạy |
| Liệt kê và chuẩn bị cài | [Đo trên máy 03/12](https://github.com/cperales/probewatch/blob/e0f9ef229ca84c3db47eab9c61b09f046383c563/docs/dynamic-app.md#L45-L62) cho `20/0` và `20/1` cùng trả 1, thiếu danh sách và `rpkInstallStart` | Nhánh dự phòng đặt 1 | Xác nhận luồng qua callback nếu còn giữ giá trị ban đầu | Phù hợp có điều kiện |
| Khởi chạy theo ID | Cùng nguồn ghi nhận `20/4` im lặng | Chưa giải thích | Hàm mặc định không đọc subtype. Chưa biết tiêu chí nhận phản hồi của lần đo này | Chưa phân biệt được các nguyên nhân |
| Truyền và chạy ứng dụng | ACK truyền tệp thành công, không thấy ứng dụng mới trên launcher | Đường truyền riêng | Type 22 rẽ trước callback chung, nên ACK không chứng minh slot 20 hoạt động | Chưa xác minh cài, chạy hoặc gỡ |

## Tái lập từ đầu vào đã xác minh

Dùng lại [gói stock từ M2.1](QJS_RUNTIME_RESEARCH.md#nguồn-và-xác-minh-mẫu-trước-khi-phân-tích). Kiểm tra kích thước và cả hai checksum của OTA trước khi tách ảnh. MD5 của OTA là `3b86d2fa0b2572e42bd09b4bfd2da6eb`. Python 3.13.18 đọc lại header 168 byte, tách image0 và giải nén raw DEFLATE từ gói ban đầu. Cả 545 khối đạt kiểm tra độ dài và kết thúc đúng cuối tệp. Hash chỉ nhận dạng dữ liệu đã so sánh.

| Dữ liệu | Byte | SHA-256 |
|---|---:|---|
| OTA | 3.452.039 | `c3aa723aed0987faec8d568aa25226c35ff2c8e0370b6c9c367b824307e6358e` |
| image0 | 190.232 | `6277da580ae953ef1e521e5a9c16bebd77a44435fd9640605c601cfa0de27a03` |
| image1 sau DEFLATE | 5.578.752 | `3b903d064de7e82b9237900d6e6760a52fb606748226b4914a787b201fd803b2` |
| Vùng khởi tạo dựng lại | 20.208 | `a4982f5df7743141670732f696b631e7b94353b26dbf44de0421d60435d0c6ab` |
| Bảng 24 con trỏ, giữ bit Thumb | 96 | `968489258850c213e9b1c4be6fe7a05b0ab2d410bf7b54733978ba05b156dd9a` |

### Quy ước địa chỉ

M2.3 dùng GNU Arm objdump 2.43.1.20241119, binary little-endian, force-thumb, với **cơ sở phân tích B = `0x12026000`** để giữ nguyên image1. [ProbeWatch và M2.2](https://github.com/cperales/probewatch/blob/e0f9ef229ca84c3db47eab9c61b09f046383c563/docs/firmware-symbols-lcpu.md#L11-L28) dùng P = `0x12000000`. Với offset tệp f, hai cột mã bằng B + f và P + f. Đối với con trỏ hàm tuyệt đối trong phạm vi này, xóa bit 0 rồi trừ B để lấy f. Giữ nguyên địa chỉ RAM. Chênh lệch này chỉ là quy ước phân tích, chưa đo địa chỉ thực thi trên thiết bị.

| Điểm đối chiếu | Offset image1 | M2.3 (B) | ProbeWatch (P) |
|---|---|---|---|
| Vòng scatter | `0x3678` | `0x12029678` | `0x12003678` |
| Hàm giải nén | `0x36ac` | `0x120296ac` | `0x120036ac` |
| Đích ban đầu slot 20 | `0x40b04` | `0x12066b04` | `0x12040b04` |
| Lưu callback chung | `0x15daea` | `0x12183aea` | `0x1215daea` |
| `pb_dispatch` | `0x208068` | `0x1222e068` | `0x12208068` |
| Callback nhận lệnh | `0x2b0d48` | `0x122d6d48` | `0x122b0d48` |

### Phép kiểm tra độc lập về cách triển khai

M2.2 lập trình trực tiếp thuật toán giải nén bằng Node.js và Python. Lần này trình mô phỏng cục bộ đọc danh sách lệnh từ objdump, theo dõi PC, thanh ghi, cờ dùng trong nhánh, điều kiện IT và từng lần đọc/ghi byte. GDB sẵn có không hỗ trợ `target sim`. Mô hình chỉ bao phủ hàm giải nén đã đi qua, dùng cùng OTA và disassembler với M2.2. Chưa có bên thứ ba tái lập hay phép đo RAM thật.

1. Lần theo reset tại `0x12029748` đến entry `0x120267c0`, rồi vòng scatter. Cộng hai độ lệch ở `0x120296a4` vào chính địa chỉ mốc này. Đọc 11 bản ghi, mỗi bản gồm bốn số 32 bit little-endian (nguồn, đích, độ dài, hàm) trong khoảng offset `[0x49beb8, 0x49bf68)`. Có bốn bản sao chép, một bản giải nén và sáu bản xóa về 0.
2. Chỉ bản thứ ba tại `0x49bed8` giao với bảng. Đặt R0 = `0x125388e8` (offset `0x5128e8`), R1 = `0x60397c90`, R2 = `0x4ef0`. Theo lệnh từ `0x120296ac` đến khi trở về tại `0x1202970e`. Với thao tác sao chép lùi, chỉ đọc từ vùng đã sinh, kiểm tra từng địa chỉ đích tăng liên tục trong biên.
3. Mô hình đi qua 117.587 vị trí lệnh tính cả lệnh có điều kiện bị bỏ qua, đọc 11.935 byte nguồn, còn một byte 0 trước nguồn kế tiếp. Mỗi byte trong `[0x60397c90, 0x6039cb80)` được ghi một lần. Tám bản ghi tiếp theo không chồng lên bảng.
4. Lấy 96 byte ở độ lệch `0x2568` trong vùng kết quả. Cả 24 con trỏ có bit Thumb và đích trong ảnh. Slot 20 ở độ lệch `0x25b8`, tức `0x6039a1f8 + 20 × 4 = 0x6039a248`. Lệnh tại `0x120296ce` ghi byte đầu từ nguồn trực tiếp, lệnh tại `0x120296fe` ghi ba byte tiếp theo từ vùng đã sinh. Đọc lại được `0x12066b05`. Có 11/24 đích bắt đầu bằng thao tác trả 0 ngay, gồm cả slot 20.

## Đăng ký callback và tìm lần ghi sau khởi tạo

Hai địa chỉ RAM có vai trò khác nhau. Theo [router của ProbeWatch](https://github.com/cperales/probewatch/blob/e0f9ef229ca84c3db47eab9c61b09f046383c563/docs/commands-internal.md#L197-L216), lệnh thông thường đi qua một callback trước khi tra bảng theo type. Lần theo cả nơi ghi và nơi đọc trên image1 cho kết quả dưới đây. Địa chỉ mã dùng cột B.

| Bước | Bằng chứng tĩnh |
|---|---|
| Chuẩn bị | Bản ghi thứ 10 xóa vùng `[0x6039cb80, 0x603ebec8)` về 0, bao gồm `0x6039cbb8`. Bảng 24 mục kết thúc trước đó tại biên loại trừ `0x6039a258`. |
| Đăng ký | Hai lệnh gọi tại `0x1225d54a` và `0x1225d5be` cùng dẫn tới `0x12230ec0`. Tại `0x12230ec6`, hàm nạp `0x122d6d49` từ `0x12230ee8` rồi gọi `0x12183ac8`. Lệnh tại `0x12183aea` lưu đối số này vào địa chỉ `0x6039cbb8` lấy từ `0x12183b84`. Chưa xác định nhánh khởi tạo nào chạy trên máy retail. |
| Nhận | Trong router `0x1218073c`, type 22 có nhánh riêng. Đường chung tại `0x1218090c` truyền đối số đầu bằng 0 qua `0x12180d00` tới `0x12183728`. Hàm này kiểm tra callback khác 0 rồi gọi gián tiếp tại `0x12183746`. |
| Tra bảng | Với giá trị đã đăng ký ở trên, callback vào `0x122d6d48`, gọi dispatcher tại `0x122d6d6a`. Dispatcher kiểm tra type ≤ 23, nạp cơ sở từ `0x1222e080`, đọc con trỏ theo chỉ số ở `0x1222e076` và chuyển điều khiển. |
| Trả lời | Khi kết quả bằng 0, nhánh `0x122d6d74` giữ type và subtype, truyền giá trị 1 đến `0x121b7eca`. Hàm này chọn trường 100, dài một byte, khớp [Command.status](https://github.com/cperales/probewatch/blob/e0f9ef229ca84c3db47eab9c61b09f046383c563/docs/protocol.md#L105-L114). Chỉ khi độ dài mã hóa khác 0 tại `0x122d6d90` mới gọi bước gửi tiếp. |

### Phạm vi tìm lệnh ghi

- Quét từng offset byte của image0, image1 và vùng giải nén 20.208 byte để tìm số 32 bit little-endian thuộc `[0x6039a1f8, 0x6039a258)`. Chỉ có một kết quả, cơ sở bảng ở offset `0x208080` của image1 dùng để đọc. Không thấy literal của riêng slot 20. Quét từng nửa từ tìm cặp Thumb `MOVW` và `MOVT` liền nhau cùng thanh ghi cũng không tạo địa chỉ trong bảng.
- Kiểm tra bổ sung trên image1 với mỗi khoảng đích [L, H). Tại từng offset chẵn, tìm `LDR` literal Thumb 16/32 bit với giá trị trong [L − 4098, H), bỏ đích PC. Duyệt tuyến tính tám lệnh kế tiếp để tìm `STR`, `STRH`, `STRB` dùng cùng thanh ghi cơ sở, độ dời tức thời không âm (dạng ngắn hoặc imm12) và vùng ghi giao khoảng đích. Đây là phép lọc ứng viên, có thể đọc nhầm dữ liệu thành lệnh hoặc gặp thanh ghi đã đổi.
- **Kết quả và đối chứng.** Với bảng 96 byte, 235 ứng viên nạp địa chỉ, 0 cặp khớp. Với bốn byte callback ở `0x6039cbb8`, 103 ứng viên, đúng một cặp khớp tại `0x12183ae6` và `0x12183aea`, đã kiểm tra lại luồng đối số. Các con số này không đếm số lần thực thi.
- Phép quét có thể bỏ sót địa chỉ tính qua nhiều thanh ghi, độ dời âm, sao chép khối, ghi gián tiếp qua hàm khác, mã ngoài ảnh hoặc tác nhân khác lúc chạy. Chưa chứng minh slot bất biến, chưa quan sát lần ghi thứ hai và chưa biết quyền ghi thực tế của vùng nhớ sau khởi tạo.

## Vì sao 20/4 còn bỏ ngỏ?

Hàm mặc định trả 0 trước khi đọc subtype. Dưới cùng điều kiện vào dispatcher, giữ nguyên bảng, mã hóa và gửi thành công, cả `20/0`, `20/1` và `20/4` đều dẫn tới nhánh tạo 1. Hai kết quả đầu khớp dự đoán, nhưng riêng mã 1 không xác định duy nhất hàm nào đã chạy.

| Khả năng cần phân biệt | Điều đã kiểm tra | Bằng chứng còn thiếu |
|---|---|---|
| Phía client không ghép được phản hồi | [wait_for](https://github.com/cperales/probewatch/blob/e0f9ef229ca84c3db47eab9c61b09f046383c563/src/xiaomi_client.py#L485-L495) lọc type và subtype khi được chỉ định. Client hiện hành chờ [10 giây cho 20/0](https://github.com/cperales/probewatch/blob/e0f9ef229ca84c3db47eab9c61b09f046383c563/src/xiaomi_client.py#L742-L750) và [15 giây cho 20/1](https://github.com/cperales/probewatch/blob/e0f9ef229ca84c3db47eab9c61b09f046383c563/src/mass_transfer.py#L393-L410). | Phiên bản client, cách gọi, tiêu chí ghép và thời hạn thực tế của lần đo 20/4. Chưa có căn cứ áp hai thời hạn trên cho 20/4. |
| Yêu cầu hoặc phản hồi dừng ở bước khác | Có kiểm tra callback rỗng, cấp phát bộ đệm thất bại và độ dài mã hóa bằng 0. Kiểm tra đối số đầu khác 0 trong callback không giải thích được đường chung đã truyền 0. | Cần biết có phản hồi nào đã giải mã trước bước lọc, có đến muộn hay khác subtype không. Chưa thấy điều kiện nào trong số này đặc thù cho 20/4. |
| Đường xử lý hoặc trạng thái runtime khác | Bảng ban đầu không phân biệt ba subtype. Chưa thấy phép ghi lại slot 20. | Cần luồng điều khiển đã xác nhận hoặc tài liệu đúng build. Riêng sự im lặng chưa chứng minh cơ chế chạy một chiều hoặc đăng ký muộn. |

**Giới hạn về sản phẩm.** [Tác giả ProbeWatch](https://github.com/cperales/probewatch/issues/20#issuecomment-7867817127) mô tả Vela RPK, thư mục ứng dụng và danh mục `user_app_list`. Chưa xác định đủ engine và binding JS trong hai ảnh để xác nhận chúng hoạt động hoặc vắng mặt trên máy. [Đường nhận tệp](https://github.com/cperales/probewatch/blob/e0f9ef229ca84c3db47eab9c61b09f046383c563/docs/watchface-installers.md#L88-L101), [RPK chạy trên simulator](HELLO_WRISTNAV_VELA.md) và trang ứng dụng tích hợp của Mi Fitness 3.60.0i trên cấu hình tác giả đều chưa xác nhận quyền cài ứng dụng bên thứ ba. Mẫu phân tích là Global n65agl. Chưa xác minh vùng của máy người dùng hay sự đồng nhất từng byte với mẫu của ProbeWatch. Chưa có so sánh có kiểm soát giữa vùng, model hoặc cấu hình tính năng. Không suy ra chính sách xác thực từ lỗi chung hoặc từ [việc chưa lần được kiểm tra chữ ký](https://github.com/cperales/probewatch/blob/e0f9ef229ca84c3db47eab9c61b09f046383c563/docs/dynamic-app.md#L64-L74).

## Quyết định và điều kiện mở lại

**GO có điều kiện cho M2.4, chỉ đối chiếu offline.** Ưu tiên bản tóm tắt đã ẩn danh từ lần đo 20/4 có sẵn, gồm phiên bản client, thời gian tương đối, type, subtype, trạng thái, cửa sổ chờ và kết quả trước/sau bộ lọc. Không cần gói thô hay thử lại trên đồng hồ. Nếu có phản hồi giải mã nhưng bị loại, đối chiếu quy tắc ghép. Nếu không có phản hồi giải mã, giữ nguyên kết luận chưa định vị được điểm dừng. Đối chiếu độc lập cùng hash cũng hữu ích để kiểm tra bảng ban đầu, vẫn cần bằng chứng riêng cho trạng thái lúc chạy.

**Tạm dừng nếu chưa có dữ liệu mới. NO-GO cho thử trên M2351W1.** Chỉ xem xét đề xuất tương tác thiết bị khi có đường cài được Xiaomi hỗ trợ hoặc ca cài hợp lệ được kiểm chứng trên đúng model và build, kèm cách gỡ an toàn và phê duyệt riêng. Chưa đăng phản hồi upstream.

## English draft for ProbeWatch — pending review

I rechecked the Global n65agl 2.2.111 OTA offline using a small instruction-level model of the startup decompressor. This is a second method within WristNav. External replication and live state are still open.

1. Check the unpacked image1 SHA-256 against `3b903d064de7e82b9237900d6e6760a52fb606748226b4914a787b201fd803b2`. For this unmodified image I used file offsets plus `0x12026000`. The code addresses below use your `0x12000000` map. RAM addresses stay unchanged.
2. Read scatter record 3 at file offset `0x49bed8`. Follow the routine at `0x120036ac` from input offset `0x5128e8` to produce `0x4ef0` bytes at `0x60397c90`. The region SHA-256 is `a4982f5df7743141670732f696b631e7b94353b26dbf44de0421d60435d0c6ab`. The 96 bytes at region offset `0x2568` hash to `968489258850c213e9b1c4be6fe7a05b0ab2d410bf7b54733978ba05b156dd9a`.
3. Slot 20 at region offset `0x25b8` initially contains `0x12066b05`, resolving to `0x12040b04` in your map. It returns zero immediately. No subsequent scatter record overlaps the table.
4. I found a separate registration path. At `0x1220aec6` the code loads the receive callback and calls `0x1215dac8`. The store at `0x1215daea` targets `0x6039cbb8`. The indirect call at `0x1215d746` can then reach `0x122b0d48`, which calls `pb_dispatch`. My bounded store search recovered this registration but found no later writer to slot 20. Indirect writes remain possible.

If that slot stays unchanged and all three requests reach the same fallback with successful encoding and delivery, I would expect status 1 for all three. The silent 20/4 observation is still unexplained. If your existing notes cover it, did “silent” mean no decoded inbound command at all, or no matching reply before the deadline? The client revision, match criteria and relative timing alone would help. No new device test or raw capture is needed.
