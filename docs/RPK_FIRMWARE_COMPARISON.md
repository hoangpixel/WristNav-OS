# M2.4 — Đối chiếu hỗ trợ RPK trên hai bản HyperOS stock

21/12/2026 · Redmi Watch 5 Active M2351W1 · Nghiên cứu offline · 0 đồng

**NO-GO cho cài hoặc chạy RPK trên đồng hồ.** Cả hai mẫu khởi tạo slot 20 bằng hàm trả 0 ngay. Callback nhận lệnh chung nằm ngoài bảng ở cả hai bản. Trong đoạn đã kiểm tra, không có nhánh riêng cho subtype 4 trước khi dựng phản hồi dự phòng. Chưa biết trạng thái RAM khi nhận lệnh và chưa giải thích được lần đo im lặng.

**Ghi công.** [ComfortableUnhappy69](https://www.reddit.com/user/ComfortableUnhappy69/comments/) đề xuất so sánh slot 20 giữa các OTA và kiểm tra khả năng launch phản hồi bất đồng bộ trong [thảo luận r/embedded](https://www.reddit.com/r/embedded/comments/1yp8gej/im_building_an_opensource_lvgl_navigation_ui_for/). Đây là hai giả thuyết kiểm chứng được. Kết quả dưới đây do WristNav đối chiếu offline, chưa có nhóm khác tái lập độc lập.

Baseline [0726631](https://github.com/hoangpixel/WristNav-OS/commit/0726631a92fdf5f5e96a86f4b84a03aa39d2c3a6) bảo toàn W0.19a. Xem [M2.1](QJS_RUNTIME_RESEARCH.md), [M2.2](RPK_INSTALL_HANDLER_RESEARCH.md) và [M2.3](RPK_RUNTIME_REGISTRATION_RESEARCH.md). Chỉ mở lại câu hỏi về RPK. W1.0 và mọi triển khai thiết bị vẫn NO-GO.

## M2.4a — Nguồn và phạm vi so sánh

[Danh mục XM Firmware Updater](https://xmfirmwareupdater.com/wearables/redmi-watch-5-active/) và [các tag lưu trữ](https://github.com/XiaomiFirmwareUpdaterReleases/wearables_firmware/tags) chỉ cho thấy một bản n65agl và một bản n65ain khi tra cứu theo mã nhánh. Hai nguồn thuộc cùng hệ sinh thái. Chưa tìm được bản Global thứ hai có xuất xứ và checksum đủ kiểm tra. Không loại trừ các bản chưa được lập chỉ mục.

| Bằng chứng | [Global n65agl](https://xmfirmwareupdater.com/wearables/redmi-watch-5-active/n65agl/2.2.111/) | [Global India n65ain](https://xmfirmwareupdater.com/wearables/redmi-watch-5-active/n65ain/3.3.121/) |
|---|---|---|
| Phiên bản và ngày theo danh mục | V2.2.111 · 28/10/2026 | V3.3.121 · 06/02/2025 |
| Phân phối | Mẫu M2.1 từ `sg-res-abroad-cdn.home.mi.com`, đo lại cục bộ | HTTPS 200 trực tiếp từ `in-res-abroad-cdn.home.mi.com`, xử lý trong bộ nhớ |
| Kích thước OTA | 3.452.039 byte | 3.038.773 byte |
| MD5 khớp danh mục | `3b86d2fa0b2572e42bd09b4bfd2da6eb` | `eb7a85380166c0a182863ae99a79aadd` |
| SHA-256 OTA | `c3aa723aed0987faec8d568aa25226c35ff2c8e0370b6c9c367b824307e6358e` | `7f49b8a7f782b9c88870ad49f18c17a7a5ddda041557ef4518874bb7f6baaa36` |
| SHA-256 image0, cùng 190.232 byte | `6277da580ae953ef1e521e5a9c16bebd77a44435fd9640605c601cfa0de27a03` | `588f52c63131c4cbff7b3d6188fa7f5f9f31d317b25cc5cc8efd6085e7aa6df5` |
| image1 giải nén | 545 khối, 5.578.752 byte | 502 khối, 5.140.480 byte |
| SHA-256 image1 | `3b903d064de7e82b9237900d6e6760a52fb606748226b4914a787b201fd803b2` | `e8563655b805e49c629e863ef9822dc8548bcc69d220cb10a5f161b51a84208c` |
| Chuỗi trong image1 | M2351W1 × 4, n65agl × 2 | M2351W1 × 5, n65ain × 2 |
| Thực nghiệm ProbeWatch | Cùng model và phiên bản 2.2.111, chưa xác nhận hash hoặc vùng của máy thử | Chưa có kết quả thiết bị tương ứng |
| Cài và chạy ứng dụng bên thứ ba | Chưa xác minh thành công | UNKNOWN |

XM là chỉ mục độc lập. Đối chiếu mã sản phẩm, vùng, phiên bản, tên tệp dạng `<md5>_upd_lchz.watch.<mã nhánh>.bin`, kích thước, MD5 và SHA-256 trước khi so sánh. Kiểm tra độ dài khai báo, từng khối DEFLATE tối đa 10.240 byte, đầu ra và điểm kết thúc đúng cuối gói. Không thấy chuỗi ASCII phiên bản đầy đủ trong hai ảnh tương ứng. Phiên bản dựa trên metadata và đối chiếu tệp. Hash phục vụ nhận dạng mẫu, chưa xác minh chữ ký nhà sản xuất.

Bản India có ngày sớm hơn dù số phiên bản cao hơn. Cả vùng lẫn thời điểm đều thay đổi, không thể cô lập một yếu tố. Tuyệt đối không coi đây là bản nâng cấp, hạ cấp hay firmware thay thế cho Global.

### Dấu vết ứng dụng

Trong mỗi image1, mỗi đường dẫn `/dynamic_app/qjs_app/`, `/dynamic_app/qjs_wf/`, `/dynamic_app/qjs_aod/` xuất hiện một lần. Mỗi ảnh có một `user_app_list`, một mẫu bốn cột id/name/icon/entry phân cách bằng tab, một `jsApplication`, một `luaApplication` và ba lần xuất hiện chuỗi con `gui_app_run`. Không thấy `QuickJS`, `.rpk` hoặc `manifest.json` khi tìm ASCII không phân biệt hoa thường trong image1. Đây là số lần xuất hiện chuỗi, không phải số hàm. Chưa xác định được loader, engine, bindings và lifecycle hoạt động từ các dấu vết này. [Hello WristNav](HELLO_WRISTNAV_VELA.md) chỉ xác minh UI trên Vela simulator.

## M2.4b — Điều gì có thể tạo ra kết quả im lặng?

[ProbeWatch tại e0f9ef2](https://github.com/cperales/probewatch/blob/e0f9ef229ca84c3db47eab9c61b09f046383c563/docs/dynamic-app.md#L28-L74) và [phản hồi của tác giả](https://github.com/cperales/probewatch/issues/20#issuecomment-7867817127) báo truyền tệp được, 20/0 và 20/1 trả status 1, không có ứng dụng mới trong launcher. Tài liệu ghi 20/4 im lặng. Liệt kê, chuẩn bị cài và mở ứng dụng là ba thao tác khác nhau. Không có đối chứng launch thành công với cùng ID đã cài trên build này. Không thể suy ra launch yêu cầu phản hồi đồng bộ hoặc có một phiên ứng dụng đang chạy.

**Điểm phân biệt mới phía client.** Trong [đường đọc](https://github.com/cperales/probewatch/blob/e0f9ef229ca84c3db47eab9c61b09f046383c563/src/xiaomi_client.py#L312-L350), vòng nhận có thể tiếp tục chờ sau khi [đã giải mã và xếp lệnh vào inbox](https://github.com/cperales/probewatch/blob/e0f9ef229ca84c3db47eab9c61b09f046383c563/src/xiaomi_client.py#L438-L450). [wait_for](https://github.com/cperales/probewatch/blob/e0f9ef229ca84c3db47eab9c61b09f046383c563/src/xiaomi_client.py#L485-L495) kiểm tra thời hạn trước khi quét inbox. Không quét lần cuối sau khi quá hạn. Vì thế ngay cả phản hồi đúng đã giải mã trước hạn cũng có thể còn trong inbox khi hàm trả rỗng. Chưa biết phép thử 20/4 có dùng hàm này hay không. Không gán thời hạn của list hoặc install cho launch.

| Giả thuyết | Điều phân biệt được bằng dữ liệu đã công bố | Cần thêm từ ghi chép cũ đã ẩn danh |
|---|---|---|
| Nhánh bất đồng bộ riêng | Không thấy kiểm tra subtype 4 trong đoạn callback → bảng mặc định → dựng status. Callback chung là đầu vào, chưa có bằng chứng đây là callback hoàn tất launch. | Đường xử lý trước callback, handler khác lúc chạy hoặc sự kiện hoàn tất có liên hệ với launch |
| Phản hồi đến muộn | Hợp lý nếu đã hết thời gian quan sát | Thời điểm tương đối của lệnh đã giải mã so với hạn chờ |
| Bộ lọc hoặc vòng chờ | Có thể sai type, subtype hoặc thiếu lượt quét cuối. Chỉ type khớp khi bỏ lọc subtype chưa đủ liên hệ với yêu cầu. | Phiên bản client, điều kiện ghép, giờ nhận, giờ trả về, inbox trước và sau lọc |
| Vòng đời ứng dụng | Không thấy app vừa cài trong launcher. Chưa biết hành vi với ID chưa đăng ký. | Đặc tả launch và trạng thái app trong lần đo cũ |
| Không có phản hồi giải mã | Không phân biệt được thiếu phản hồi trên đường truyền với dừng trước bước giải mã | Tóm tắt trạng thái từng tầng, không cần khóa hoặc gói thô |

### Kiểm thử mô hình client

Mô hình độc lập dưới đây chỉ xét các lần quét tại 0 và 1 giây, hạn giả lập 2 giây, vòng đọc cuối trả về đúng hạn. Mỗi ca có tối đa một sự kiện đã giải mã. Đơn vị thời gian tùy chọn, không mô phỏng Bluetooth. Kết quả là có khớp trong hạn và có khớp nếu quét thêm tại hạn.

```python
def observe(event, subtype=4):
    def match(t):
        if event is None:
            return False
        arrival, kind, code = event
        return arrival <= t and kind == 20 and (subtype is None or code == subtype)
    return any(match(t) for t in (0, 1)), match(2)

assert observe((0.5, 20, 4)) == (True, True)
assert observe((1.5, 20, 4)) == (False, True)
assert observe((2.1, 20, 4)) == (False, False)
assert observe((0.5, 20, 1)) == (False, False)
assert observe((0.5, 20, 1), None) == (True, True)
assert observe((0.5, 19, 4), None) == (False, False)
assert observe(None) == (False, False)
```

Kết quả rỗng không đủ định vị nguyên nhân. Nếu upstream xác nhận không có lệnh đã giải mã trong toàn bộ khoảng quan sát, bộ lọc inbox không giải thích được sự im lặng trong khoảng đó.

## M2.4c — Bảng ban đầu và đăng ký lúc chạy

**VERIFIED tĩnh trong hai mẫu.** Dùng Python 3.13, zlib, ARM objdump từ bộ GCC 14.2.1 và mô hình lệnh M2.3 có sẵn. Chỉ đọc dữ liệu, không thực thi firmware. Offset tính từ đầu image1 đã giải nén. Địa chỉ mã liên kết bằng offset cộng `0x12026000`. Xóa bit Thumb khi quy đổi con trỏ hàm thành địa chỉ lệnh. Địa chỉ RAM giữ nguyên. Không trộn với cơ sở `0x12000000` của [bản đồ ProbeWatch](https://github.com/cperales/probewatch/blob/e0f9ef229ca84c3db47eab9c61b09f046383c563/docs/firmware-symbols-lcpu.md).

| Dấu kiểm tra | n65agl V2.2.111 | n65ain V3.3.121 |
|---|---|---|
| Offset dispatch / callback nhận lệnh | `0x208068` / `0x2b0d48` | `0x206858` / `0x2aee98` |
| Bản ghi scatter thứ 3, offset | `0x49bed8` | `0x389c3c` |
| Nguồn liên kết → RAM, độ dài | `0x125388e8` → `0x60397c90`, `0x4ef0` | `0x12427468` → `0x603963a0`, `0x4ef8` |
| SHA-256 vùng khởi tạo | `a4982f5df7743141670732f696b631e7b94353b26dbf44de0421d60435d0c6ab` | `5e3923098da6c22c3996ff82903da4939a5ca10dd14f438f917902a74cdbb0a8` |
| Bảng 24 mục, RAM / độ lệch trong vùng | `0x6039a1f8` / `0x2568` | `0x603988fc` / `0x255c` |
| SHA-256 bảng 96 byte | `968489258850c213e9b1c4be6fe7a05b0ab2d410bf7b54733978ba05b156dd9a` | `920cc38c5d92173c8f2e02556e3b736b56ee9b9994ba838437678a4ca61c5ecd` |
| RAM slot 20 → con trỏ Thumb | `0x6039a248` → `0x12066b05` | `0x6039894c` → `0x1206697d` |
| Offset ghi callback / gọi gián tiếp | `0x15daea` / `0x15d746` | `0x15c6ba` / `0x15c316` |
| RAM lưu callback chung | `0x6039cbb8` | `0x6039b2d0` |
| Offset gọi dispatch / đặt giá trị 1 | `0x2b0d6a` / `0x2b0d74` | `0x2aeeba` / `0x2aeec4` |

### Cách kiểm tra lại

1. Từ [phương pháp M2.3](RPK_RUNTIME_REGISTRATION_RESEARCH.md), đối chiếu reset và entry ở hai bản. Từ mốc liên kết `0x120296a4` đọc giới hạn bảng scatter gồm 11 bản ghi 16 byte little-endian. Chỉ bản ghi thứ ba giao vùng bảng dispatch. Đoạn giải nén tại offset `[0x36ac,0x3710)` giống nhau từng byte.
2. Dùng 24 byte đầu hàm dispatch Global để tìm ứng viên duy nhất trong India. Kiểm tra lại logic đọc type, giới hạn 23, lấy con trỏ theo bước 4 byte và nhảy gián tiếp. Đọc literal riêng ở offset hàm + 24. Không dùng địa chỉ RAM Global cho India.
3. Mô hình hóa giải nén theo bản ghi tương ứng, kiểm tra giới hạn đọc/ghi và độ dài đầu ra. Global đọc 11.935 byte nguồn, India 11.922, còn 1 và 6 byte 0 trước nguồn tiếp theo. Không gán ý nghĩa cho các byte dư. Cả 24 con trỏ mỗi bảng có bit Thumb và đích trong ảnh. Tại cùng 11 chỉ số (0, 1, 3, 5, 6, 9, 11, 14, 15, 20, 22), đích bắt đầu bằng thao tác đặt R0 bằng 0 rồi trở về.
4. Lần theo literal của callback ở offset `0x20aee8` và `0x209678`. Đối chiếu nơi lưu với nơi đọc trước lệnh gọi gián tiếp và đích gọi dispatch trong từng callback. Cả hai gọi dispatch tại callback + 34 byte. Nếu trả 0, đoạn dự phòng dùng lại type và subtype để dựng status 1. Chưa xác minh encoder tạo được phản hồi cho mọi subtype hay client thực sự nhận được.

```text
Khởi tạo RAM → bảng theo type → slot 20 mặc định trả 0
Đăng ký callback nhận chung → ô RAM riêng → có thể gọi callback
  → nếu qua điều kiện đầu vào và cấp phát → dispatch(type)
  → nếu trả 0 → chuẩn bị status 1 với type/subtype gốc
  → nếu độ dài mã hóa khác 0 → gọi đường gửi
```

| Nhận định | Mức bằng chứng |
|---|---|
| Bảng khởi tạo chứa handler cài RPK thực sự ở slot 20 | Bị bác bỏ trong cả hai bảng ban đầu. Đích trả 0 không đọc subtype. |
| Tính năng chưa được tích hợp đầy đủ | HYPOTHESIS phù hợp với stub và kết quả upstream. Chưa đủ bằng chứng về thành phần được nạp muộn. |
| Model hoặc vùng bị giới hạn theo chính sách | UNKNOWN. Hai bảng cùng hành vi, chưa có đối chứng dương hay tài liệu xác nhận chính sách. |
| Slot 20 được đăng ký lại lúc chạy | UNKNOWN. Tìm kiếm giới hạn ở M2.3 trên Global không tìm thấy lần ghi sau. Chưa loại trừ ghi gián tiếp. Đối chiếu India chỉ xác minh khởi tạo và callback chung. |
| 20/4 đi nhánh riêng trước fallback | HYPOTHESIS chưa được ủng hộ trong đoạn đã đối chiếu. Đường trước callback, thay đổi bảng, mã hóa và giao nhận vẫn có thể khác. |
| Simulator xác nhận ứng dụng chạy trên stock | Không có bằng chứng. M1 kiểm tra UI và mô hình M2.4b chỉ kiểm tra cách quan sát. |

## Kiểm thử, quyết định và điều kiện xem xét lại

Đã kiểm tra hai OTA, 1.047 khối, hai bảng và 48 con trỏ, tái lập hash Global của M2.3 và kiểm tra 7 ca mô hình client. Dùng lại công cụ cục bộ nên kết quả cùng phương pháp có thể cùng sai số. Không có phép đo RAM thật, không chạy thử RPK hoặc gửi lệnh, không lấy khóa, không thay đổi HyperOS, Mi Fitness, tài khoản hay ghép nối. Không đưa OTA hoặc dump vào Git. CI của PR chỉ kiểm tra hồi quy dự án, không phân tích OTA.

**GO cho việc ghi nhận đối chứng offline này. Kết quả M2.4 đã được nghiệm thu.** Đầu mối hữu ích nhất là tóm tắt đã ẩn danh từ lần đo 20/4 có sẵn, nhất là có lệnh giải mã trước khi lọc hay còn trong inbox khi hết hạn. Đối chứng khác là một OTA n65agl khác có nguồn và checksum tin cậy, hoặc tài liệu đúng build về đăng ký handler. Ngay cả một đích khác stub cũng cần xác minh chức năng trước khi kết luận.

**NO-GO cho W1.0 và thiết bị thật.** Cần đường cài đặt được hỗ trợ trên đúng model/build và quy trình gỡ, phục hồi an toàn không reset, giữ nguyên dữ liệu và ghép nối Mi Fitness trên iPhone. Cần phê duyệt riêng trước bất kỳ thử nghiệm thực tế nào. Không mở W2.0.
