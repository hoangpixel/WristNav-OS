# M2.2 — Điều tra phản hồi cài đặt RPK trên HyperOS

**19/12/2026 · Redmi Watch 5 Active M2351W1 · OTA Global n65agl V2.2.111 · 0 đồng**

**Phát hiện chính.** Dữ liệu khởi tạo RAM của bản Global đặt slot 20 của `pb_dispatch` vào một hàm chỉ trả về 0. Hàm gọi xử lý giá trị đó bằng cách tạo phản hồi chung có `status = 1`. Chuỗi gọi này giải thích được cả hai phản hồi `20/1` và `20/0` do ProbeWatch ghi nhận, với điều kiện bảng vẫn giữ giá trị ban đầu lúc xử lý yêu cầu. M2.2 chỉ kiểm chứng tĩnh. **NO-GO cho cài ứng dụng trên đồng hồ.**

## Phản hồi của ProbeWatch và thay đổi so với M2.1

Đối chiếu ngày 19/12/2026 tại [ProbeWatch `e0f9ef2`](https://github.com/cperales/probewatch/commit/e0f9ef229ca84c3db47eab9c61b09f046383c563). [Issue #19](https://github.com/cperales/probewatch/issues/19#issuecomment-7295816584) đã đóng sau khi ghi nhận kết quả truy vết. Bản đồ symbol vẫn đánh dấu đích của slot là chưa xác định. Tác giả đóng [#20 sau khi trả lời WristNav](https://github.com/cperales/probewatch/issues/20#issuecomment-7867817127). [#21](https://github.com/cperales/probewatch/issues/21) còn mở và đang vướng ở bước cài app.

| Phạm vi | Bằng chứng và giới hạn |
|---|---|
| Định dạng và lưu trữ | Tác giả xác định Dynamic App dùng Vela QuickApp RPK, mỗi app có thư mục `/dynamic_app/qjs_app/<id>/`. Theo phân tích của họ, FlashDB lưu danh mục `user_app_list` với các cột id, tên, biểu tượng và entry. [M2.1](QJS_RUNTIME_RESEARCH.md) xác nhận các chuỗi liên quan. [M1](HELLO_WRISTNAV_VELA.md) đã chạy RPK trên emulator, khớp `designWidth = 320`. Khả năng chạy app trên thiết bị retail vẫn cần xác minh. [Mô tả lưu trữ](https://github.com/cperales/probewatch/blob/e0f9ef229ca84c3db47eab9c61b09f046383c563/docs/dynamic-app.md#L13-L27) · [Phân loại installer](https://github.com/cperales/probewatch/blob/e0f9ef229ca84c3db47eab9c61b09f046383c563/docs/watchface-installers.md#L70-L98) |
| Truyền tệp trên máy thật, 03/12 | ProbeWatch báo nhận đủ RPK thử nghiệm qua kênh truyền tệp, ACK có `errno = 0`, kích thước, CRC và MD5 đạt. Kết quả chỉ xác nhận bước truyền. [Phép đo upstream](https://github.com/cperales/probewatch/commit/74130ee505eaa6f9877867c7a0af553f07898b68) |
| Chuẩn bị cài và liệt kê | Trên máy của ProbeWatch, `20/1` trả `status = 1` ở cả hai biến thể đã thử và thiếu `rpkInstallStart`. `20/0` cũng trả 1 và không cung cấp danh sách. Chưa thể kết luận danh mục thực sự trống. Không thấy app mới trong launcher. Client mới dừng khi nhận lỗi ở bước chuẩn bị. [Kết quả thực nghiệm](https://github.com/cperales/probewatch/blob/e0f9ef229ca84c3db47eab9c61b09f046383c563/docs/dynamic-app.md#L45-L63) · [Thay đổi client](https://github.com/cperales/probewatch/commit/0161a5bd7bbb9dd0aeaea7a7fadbfedc6c38473c) |
| Khởi chạy và kênh chính thức | `20/4` im lặng trong phép đo. Mi Fitness 3.60.0i trên cấu hình tác giả kiểm tra ngày 19/12 chỉ cho cấu hình app tích hợp. Phiên thu phía điện thoại ghi nhận đồng bộ mặt đồng hồ. Chưa có mẫu cài app chính thức thành công cho model này. [Phản hồi của tác giả](https://github.com/cperales/probewatch/issues/20#issuecomment-7867817127) |

## Kiểm tra mẫu và công cụ Windows

Dùng lại [mẫu OTA M2.1](QJS_RUNTIME_RESEARCH.md#nguồn-và-xác-minh-mẫu-trước-khi-phân-tích) từ CDN Xiaomi. Đo lại **3.452.039 byte**, MD5 `3b86d2fa0b2572e42bd09b4bfd2da6eb`, SHA-256 `c3aa723aed0987faec8d568aa25226c35ff2c8e0370b6c9c367b824307e6358e`. Kiểm tra lại 545 khối của `image1`, đầu ra **5.578.752 byte**, SHA-256 `3b903d064de7e82b9237900d6e6760a52fb606748226b4914a787b201fd803b2`. Mọi kết luận về mã máy bên dưới áp dụng cho mẫu này. Vùng firmware trên máy của người dùng vẫn chưa xác minh.

- GNU Arm Toolchain 14.2.Rel1 có `objdump` và `readelf` phiên bản 2.43.1.20241119. Đã dùng `arm-none-eabi-objdump` ở chế độ nhị phân thô, Thumb little-endian. Java và javac 21.0.12 khả dụng. Chưa tìm thấy launcher Ghidra hoặc `analyzeHeadless` trên PATH và trong các thư mục công cụ đã kiểm tra. M2.2 dùng disassembly của GNU và hai phép dựng dữ liệu cục bộ.
- Địa chỉ mã trong báo cáo dùng quy ước ProbeWatch, `image1` bắt đầu tại `0x12000000`. Với con trỏ tuyệt đối đến flash trong vùng đang xét, trừ `0x26000` để quy về bản đồ này và bỏ bit Thumb khi lấy địa chỉ lệnh. Giữ nguyên địa chỉ RAM và nhánh tương đối theo PC. [Bản đồ địa chỉ upstream](https://github.com/cperales/probewatch/blob/e0f9ef229ca84c3db47eab9c61b09f046383c563/docs/firmware-symbols-lcpu.md#L11-L28)

## Từ bảng khởi tạo đến slot 20

1. **Tham chiếu trực tiếp.** `pb_dispatch` ở `0x12208068` lấy byte type, kiểm tra giới hạn 23, đọc con trỏ 32 bit theo chỉ số rồi chuyển điều khiển. Tìm giá trị little-endian của cơ sở `0x6039a1f8` trong hai ảnh cho một kết quả ở `0x12208080` trong `image1`. Địa chỉ slot 20 bằng `0x6039a1f8 + 20 × 4 = 0x6039a248`. Không thấy literal chính xác của slot trong hai ảnh. Phép tìm literal không bao phủ các địa chỉ tạo bằng phép tính. [Mô tả dispatcher](https://github.com/cperales/probewatch/blob/e0f9ef229ca84c3db47eab9c61b09f046383c563/docs/commands-internal.md#L178-L216)
2. **Khởi tạo RAM.** Reset vector dẫn tới `0x12003748`, rồi tới entry `0x120007c0` và vòng lặp scatter-load tại `0x12003678`. Hai độ lệch tại `0x120036a4` xác định bảng 11 bản ghi, mỗi bản ghi 16 byte, từ offset `0x49beb8` tới trước `0x49bf68` trong `image1`. Duy nhất bản ghi thứ ba ở offset `0x49bed8` bao trùm toàn bộ 24 slot. Hai vùng xóa về 0 liền kề kết thúc hoặc bắt đầu đúng ở biên của vùng này.
3. **Lớp nén thứ hai.** Bản ghi có nguồn `0x125388e8` (offset tệp `0x5128e8`), đích `0x60397c90`, độ dài đầu ra `0x4ef0` và hàm khởi tạo `0x120296ac` (địa chỉ phân tích `0x120036ac`). Hàm xen kẽ sao chép byte trực tiếp với sao chép lùi từ dữ liệu đã tạo. Dựng lại bằng Node.js 24.20.0 và Python 3.13.18, gồm cả trường hợp hai vùng sao chép chồng nhau. Hai cách triển khai dùng cùng mô hình lệnh và cùng đầu vào. Cả hai cho cùng SHA-256 của vùng đầu ra.
4. **Kiểm tra biên.** Tiêu thụ 11.935 byte nguồn, còn một byte 0 trước nguồn của bản ghi kế tiếp. Đầu ra dài 20.208 byte, phạm vi `[0x60397c90, 0x6039cb80)`. Bảng 96 byte nằm tại offset `0x2568` của đầu ra, slot 20 tại `0x25b8`. Cả 24 con trỏ có bit Thumb và trỏ vào phạm vi ảnh theo quy ước trên.

| Đối tượng đối chiếu | SHA-256 |
|---|---|
| Toàn vùng RAM dựng lại | `a4982f5df7743141670732f696b631e7b94353b26dbf44de0421d60435d0c6ab` |
| 96 byte của bảng, giữ nguyên con trỏ gốc | `968489258850c213e9b1c4be6fe7a05b0ab2d410bf7b54733978ba05b156dd9a` |

**Kết quả mới.** Giá trị khởi tạo ở slot 20 là `0x12066b05`, tương ứng offset `0x40b04` trong `image1`, địa chỉ phân tích `0x12040b04`. Hàm chỉ đặt giá trị trả về bằng 0 rồi trở về ngay. Hàm này không đọc subtype, manifest, nội dung gói hay thông tin vùng. Có 11/24 slot cùng kiểu hàm trả 0, gồm cả slot 15. Để đối chứng, slot 4 và 17 dẫn tới hai hàm có rẽ nhánh theo subtype. Kết quả đặt trọng tâm vào khởi tạo dữ liệu toàn vùng khi khởi động. Không cần giả định có hàm đăng ký riêng cho từng subtype để giải thích bảng ban đầu.

## Vì sao giá trị trả về 0 có thể tạo status 1

| Điểm gọi theo bản đồ phân tích | Quan sát tĩnh |
|---|---|
| `0x122b0d48` và `0x122b0d6a` | Hàm gọi chuẩn bị bộ đệm, gọi trực tiếp `pb_dispatch` và kiểm tra giá trị trả về. |
| `0x122b0d6e` đến `0x122b0d8a` | Khi kết quả bằng 0, nhánh dự phòng lấy lại type và subtype của yêu cầu, đặt một byte bằng 1 và chuyển địa chỉ byte đó cho hàm tạo phản hồi. |
| `0x12191eca` và `0x121919c4` | Hàm bao chọn trường 100, độ dài 1. Hàm phía dưới điền type, subtype và trường đã chọn trước khi mã hóa. Mô tả trường có tag 100, khớp `Command.status` của ProbeWatch. [Schema đối chiếu](https://github.com/cperales/probewatch/blob/e0f9ef229ca84c3db47eab9c61b09f046383c563/docs/protocol.md#L105-L114) |
| `0x122b0d90` đến `0x122b0d9a` | Nếu độ dài phản hồi khác 0, hàm gọi chuyển bộ đệm đi tiếp. |

**Diễn giải có điều kiện.** Nếu yêu cầu đến dispatcher này và slot 20 vẫn giữ giá trị khởi tạo, nhánh trên đủ tạo lỗi chung trước khi có logic riêng cho cài đặt. Điều này phù hợp với việc cả liệt kê và chuẩn bị cài đều trả 1. Đường truyền tệp được xử lý riêng. Phản hồi im lặng của `20/4` vẫn chưa giải thích được bằng chuỗi gọi này. [Đối chiếu đường truyền](https://github.com/cperales/probewatch/blob/e0f9ef229ca84c3db47eab9c61b09f046383c563/docs/commands-internal.md#L197-L216)

**Giới hạn.** Chưa quan sát bảng khi máy đang chạy, chưa loại trừ thay đổi sau khởi tạo hoặc tuyến xử lý khác. Chưa có căn cứ quy lỗi cho vùng, cờ tính năng, chứng chỉ, quyền tài khoản hay nội dung RPK. Không thể suy ra chính sách xác thực từ hàm trả 0 hoặc từ việc thiếu tham chiếu chữ ký. Tài liệu runtime trên model khác chưa xác nhận API hoạt động trên 5 Active.

## Quyết định và bước tiếp theo

**GO cho đối chiếu độc lập, offline, 0 đồng.** Đề nghị đối chiếu trên cùng SHA-256 của `image1`, dùng cách đọc scatter-load độc lập, kiểm tra hash toàn vùng và bảng, sau đó kiểm tra đích slot 20 cùng nhánh tạo trường 100. Nếu khác biệt, đối chiếu quy ước địa chỉ và biên vùng trước khi kết luận. Nếu trùng, ghi nhận đã tái lập cơ chế dự phòng tĩnh. **NO-GO cho thử cài RPK trên M2351W1.** Cần bằng chứng hỗ trợ từ Xiaomi hoặc ca cài hợp lệ trên đúng phiên bản và model trước khi trình duyệt một bước có tương tác thiết bị.

## English draft for ProbeWatch — pending review

Thanks for documenting the 2.2.111 results in #20. I found a possible explanation for the matching 20/0 and 20/1 replies in the Global n65agl OTA. This is an offline result. I have no live RAM observation.

The startup scatter-load table in the unpacked image1 has an entry at file offset `0x49bed8` covering the dispatch table. Its compressed source starts at file offset `0x5128e8`. It expands to `0x4ef0` bytes at `0x60397c90`. Two local reconstructions agreed on the region SHA-256, `a4982f5df7743141670732f696b631e7b94353b26dbf44de0421d60435d0c6ab`.

At offset `0x25b8` in that region, slot 20 contains `0x12066b05`. In your analysis map this resolves to `0x12040b04`, a function that immediately returns zero. The caller at `0x122b0d6a` takes a fallback path on zero, preserves the request type and subtype, and supplies 1 for field 100 (`Command.status`). This would explain both replies if the slot still holds its initial value when the request arrives.

Could you independently check the initialized table and the fallback branch against your image? This leaves the silent 20/4 result, later changes to the table and any app authentication policy unresolved.
