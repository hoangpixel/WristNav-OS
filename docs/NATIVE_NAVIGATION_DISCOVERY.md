# W0.16a — Native HyperOS Navigation Discovery

20/12/2026 · Redmi Watch 5 Active M2351W1 · Global n65agl V2.2.111 · 320 × 385 · 0 đồng

**NO-GO cho W0.16b và triển khai thực tế.** Firmware có thể tạo tên đích `amap` và `navigation` trong một nhánh giao diện chung. Cả hai bảng ứng dụng tích hợp mà bộ tra cứu sử dụng đều thiếu hai ID này. Các định danh AutoNavi còn lại đi vào xử lý thông báo. Chưa tìm được nơi nhận tuyến từ WristNav iOS hay ứng dụng gốc có thể hiển thị tuyến đó.

## Ma trận quyết định

VERIFIED là quan sát tái lập được trong ảnh tĩnh hoặc nội dung nguồn nêu rõ. HYPOTHESIS là cách giải thích cần kiểm chứng. UNKNOWN là điều chưa đo hoặc chưa truy được. UNSUPPORTED là kết luận chưa có bằng chứng hỗ trợ trong phạm vi khảo sát. Không kiểm thử trên đồng hồ.

| Khả năng | Phân loại | Kết quả và giới hạn |
|---|---|---|
| A. Nhận tuyến và vẽ bản đồ | UNSUPPORTED | Chưa nối được kênh nhận với dữ liệu điểm tuyến, polyline, vị trí hoặc màn hình bản đồ. |
| B. Chỉ dẫn từng chặng gốc | UNSUPPORTED | Có phân loại thông báo. Chưa thấy trình xử lý chặng, cập nhật lệnh rẽ, ETA hoặc hủy chỉ dẫn riêng. |
| C. Có triển khai nhưng bị chặn theo cấu hình | UNKNOWN | Chưa tìm thấy điểm vào tương ứng để chứng minh có triển khai hoặc điều kiện vô hiệu hóa. Hai lựa chọn bảng đều cho cùng tập ID. |
| D. Đích dùng chung và metadata | VERIFIED trong hai bảng và đường thông báo. HYPOTHESIS nếu mở rộng ra toàn firmware | Đây là cách giải thích phù hợp nhất. Có mã xử lý chung thực sự chạy được về mặt cấu trúc. Không có bằng chứng một ứng dụng dẫn đường đã khởi động. |

## Mẫu và quy ước

Dùng lại [OTA và cách tách image1](QJS_RUNTIME_RESEARCH.md) cùng [quy ước địa chỉ](WATCHFACE_RECOVERY_INVESTIGATION.md) và [bảng nhảy W0.15a](SCRIPTABLE_WATCHFACE_RUNTIME.md). Đã kiểm tra SHA-256 của hai tệp cục bộ trước phân tích.

| Mẫu | Byte | SHA-256 |
|---|---:|---|
| Stock OTA | 3.452.039 | `c3aa723aed0987faec8d568aa25226c35ff2c8e0370b6c9c367b824307e6358e` |
| image1 giải nén | 5.578.752 | `3b903d064de7e82b9237900d6e6760a52fb606748226b4914a787b201fd803b2` |

Các số địa chỉ ngắn là offset hex trong image1, cộng `0x12026000` để có địa chỉ ánh xạ. Đọc little-endian, bỏ bit Thumb khi theo con trỏ hàm. Đối chiếu bằng Python và ARM objdump ở chế độ Thumb. Tìm ASCII không phân biệt hoa thường, UTF-16LE, con trỏ tuyệt đối, ADR Thumb và tham chiếu qua bảng. Không đồng nhất việc quét chuỗi với việc duyệt mọi đích gọi gián tiếp. Không có bản chụp RAM, ROM ngoài image1 hay log thiết bị của phiên này.

## Từ nhãn đến điểm vào

**VERIFIED tĩnh.** Có đúng một lần xuất hiện ASCII của `navigation` và ba của `amap` trong image1. Không thấy hai từ ở dạng UTF-16LE. Hai chuỗi đầu bảng dưới có một ADR mỗi chuỗi và không có con trỏ tuyệt đối trực tiếp. Hai chuỗi sau được tham chiếu từ đầu tên gói. Mở rộng sang `autonavi` cho thêm hai trường hợp `minimap`.

| Offset chuỗi | Dữ liệu | Nơi sử dụng |
|---|---|---|
| 2a9110 | navigation | ADR 2a8eb0, giá trị 72 |
| 2a911c | amap | ADR 2a8eac, giá trị 71 |
| 2c67b4 | com.autonavi.amap, hậu tố tại 2c67c1 | Con trỏ 2c6990, bảng ANCS |
| 302855 | com.autonavi.amap, hậu tố tại 302862 | Con trỏ 307134, bảng loại thông báo |
| 2e4402 | com.autonavi.minimap | Con trỏ 306fac, cùng bảng loại |
| fd7b8 | com.autonavi.minimap | ADR fd780, so sánh riêng trong đường lưu thông báo |

### Nhánh giao diện và callback

1. Vòng lặp 2a83d8 đọc số mục và mảng tại +160/+164, bước 16 byte. TBB 2a840e phân nhánh theo nibble thấp của byte +3. Giá trị 9 đi qua 2a8464 tới 2a8cc0. Hai BL khác tới cùng hàm ở 2a8c1c và 2a8fa4, gồm đường duyệt con.
2. Hàm tạo đối tượng ở 2a8cce. Bit 0 của halfword +42 tại 2a8d02 kiểm soát nhánh gắn callback. 2a8d12 đọc con trỏ Thumb từ 2a90fc, 2a8d18 truyền nó cùng đối tượng qua 1626ee. TBH 2a8d32 dùng chỉ số `((halfword >> 4) & 255) - 3` trong 0…69. Hai mục cuối 0xbb và 0xbd dẫn tới hai ADR trên. 2a8eb4 truyền đối tượng và tên qua 1625e0.
3. Callback 2aaa4c trả về ngay nếu r1 khác 3. Nhánh còn lại gọi 1974a4, chuyển đối tượng qua 16263a rồi nhảy tới 197454. Hàm này gọi bộ phân tích chuỗi 18e6d8, chuẩn bị bản ghi 132 byte ở +12 và mã 5 ở +4, gọi 13ec1c để gửi tới tác vụ GUI. 19ccbc còn ghi log ID ứng dụng.

**HYPOTHESIS.** Cặp thao tác lưu và đọc tên đích phù hợp với lối tắt mở ứng dụng. Các hàm 1626ee, 1625e0 và 16263a chuyển ra ngoài image1. Chưa xác minh hợp đồng truyền tên xuyên qua các hàm này, ý nghĩa sự kiện 3 hay việc có mục 71/72 trên mặt đang dùng. Không gán giá trị 71/72 cho lệnh điện thoại.

### Khởi tạo và tra cứu ứng dụng

```text
b71f0 (1) → 1c075c → 191ff8 → 204770 → chọn cặp biên bảng
                    → 1c0774/76 → 9e114 → lưu 8053c tại context +44

GUI mã 5 → 9f1d8 → 9f1fa → 1bdf94 (danh sách +72)
  nếu chưa thấy → 9f7de (danh sách +80)
  nếu vẫn thiếu → 9facc → 80268 → 18b85c (5) → 18b978
      → gọi qua +44 → 8053c → so tên từng mục
          khớp → lấy entry +24 → nếu khác 0, thêm node tại 18b988
          thiếu → entry 0 → 18ba18 → đường lỗi, trả -1
```

**VERIFIED tĩnh.** 9e114 khởi tạo hai danh sách ở context `0x2006b42c`, ghi callback ở 9e138. 8053c đọc biên tại `0x6039d788` +12/+16, so sánh tên nội tuyến tại +8, bước 28 byte, dừng trước biên cuối. Log tại 80588 xác định đây là tra cứu ứng dụng tích hợp. Nhánh lỗi 18ba36 tham chiếu thông báo thiếu entry tại 18ba88. Đây là đường lỗi có điều kiện, chưa quan sát log thực tế.

| Điều kiện tại 204772 | Khoảng nửa mở | ID duy nhất | Entry Thumb trỏ trong image1 | amap / navigation |
|---|---|---:|---:|---|
| khác 2, gồm lời gọi với 1 ở b71f2 và 0 ở 8236e | [49a568, 49ac14) | 61 | 61 | 0 / 0 |
| bằng 2, gồm 82816, 1d71be, 2a4198 | [49ac14, 49b2c0) | 61 | 61 | 0 / 0 |

Hai bảng có cùng thứ tự tên và con trỏ hàm. Word +4 khác ở 30 mục, chưa xác minh ý nghĩa. Đối chứng từ cùng TBH có 47 → `rc_main`, 54 → `vitality`, 59 → `world_clock`, cả ba khớp trong cả hai bảng. `Guide` có entry riêng 81bb8, truyền callback 22ee2c ở 81bcc. Nhánh khởi tạo tại 22ee4c tham chiếu `g_power_on_guide`. Không có căn cứ gán Guide cho điều hướng.

**UNKNOWN.** Không gán selector 2 cho vùng, SKU hoặc khóa tài khoản. Hai bảng không loại trừ module ngoài ảnh, ID khác, mục đã tồn tại trong RAM hoặc chức năng con của ứng dụng khác. Chưa chứng minh có màn hình, lifecycle bắt đầu/cập nhật/dừng tuyến, điều kiện bật theo khu vực hoặc hỗ trợ trên firmware khác.

## Đường dữ liệu từ điện thoại

**VERIFIED tĩnh.** Hai không gian số dưới đây độc lập với bảng nhảy giao diện.

- 13eea0 kiểm tra bit 0x10 ở byte +4 của `0x6039a6f8`. Một nhánh chọn 26 mục, nhánh kia chọn 33 mục tại 2c68fc. Trong bảng 33, mã 19 đứng trước con trỏ AMap. 13ef38 duyệt cặp mã và con trỏ, so tên rồi trả byte mã. 13f750 gọi qua 13efa2 và 13ef38, có nhánh ghi log ANCS khi thông báo bị tắt. Chưa biết trạng thái bit trên máy.
- 15f210 ghi log tên gói, so chiều dài và nội dung trong 119 mục từ 306dac. Chỉ số 64 và 113 cùng trả loại 47 qua TBB 15f25a tới 15f294. Đường mặc định tại 15f298 trả 19. Không đồng nhất số 19 này với mã 19 trong bảng ANCS. Bốn BL ở 3ed9e, 3f07e, 3f232 và 59920. Tại 59914–5992e, giá trị đi vào xử lý loại thông báo ANCS.
- 2aed5a kiểm tra byte +139 trước đường gọi fd710 ở 2aed7e. Trong vòng duyệt có điều kiện tại fd770–fd78a, phép so 20 byte với `com.autonavi.minimap` kết hợp giá trị từ +80. Một đường trả 0 khiến 2aed8a đi tới log bỏ lưu thông báo tại 2aee10. **UNKNOWN** về ý nghĩa đầy đủ của các trường và chính sách trên iOS. Không có chứng cứ ở đây về giải mã lệnh rẽ.

| Thành phần | Phân loại | Phép kiểm tra |
|---|---|---|
| Bản đồ, polyline, tên đường, ETA | UNSUPPORTED | Không thấy ASCII `polyline`, `maneuver`, `map_view`, `road name`, `turn left`, `turn right` hoặc ETA độc lập giữa hai NUL. Không có đường vẽ tương ứng từ các tham chiếu trên. |
| Mũi tên, vận tốc và khoảng cách dẫn đường | UNKNOWN | Ba kết quả `arrow` liên quan tới LVGL. Không nối được chúng hay số liệu tập luyện với chặng và hướng rẽ. |
| Từ khóa đa ngôn ngữ | VERIFIED | `Navigație` tại 3bec54 được trỏ từ 487654. Cùng vị trí theo bước 0x2488 tại 479b24 là `Sailing` giữa các môn thể thao. `Route` tại 3154b0 có 28 con trỏ, chưa xác định nơi tiêu thụ là giao diện dẫn đường. |
| Nhận dữ liệu từ WristNav iOS | UNSUPPORTED | Chưa có API hỗ trợ, schema, nơi cập nhật và cơ chế hết hạn được xác minh cho renderer gốc. |
| Hiển thị thẻ thông báo thông thường | HYPOTHESIS cho WristNav | Có cơ sở nghiên cứu riêng. Chưa đo độ trễ, cập nhật, thu hồi, lưu lịch sử hoặc hành vi khi mất liên lạc trên cặp iPhone này. |

## Đối chiếu nguồn công khai

- **VERIFIED theo Xiaomi.** [Định vị khi tập luyện](https://www.mi.com/my/support/faq/details/KA-484796/) dựa vào điện thoại và Mi Fitness. [FAQ Active](https://www.mi.com/my/support/faq/details/KA-483511/) mô tả liên kết iOS. [Thông báo ứng dụng](https://www.mi.com/global/support/faq/details/KA-484864/) phụ thuộc quyền và trạng thái hiển thị trên điện thoại. Các tài liệu theo model này chưa chỉ ra API route cho V2.2.111. Thiếu GNSS riêng cũng không loại trừ dẫn đường từ điện thoại.
- **VERIFIED theo Gadgetbridge.** [Nguồn chỉ dẫn](https://gadgetbridge.org/basics/integrations/navigation/) gồm OsmAnd, CoMaps và thông báo Google Maps trên Android. [Phân loại theo thiết bị](https://gadgetbridge.org/basics/features/navigation/) và [Xiaomi protobuf](https://gadgetbridge.org/basics/topics/xiaomi-protobuf/) mô tả chỉ dẫn dưới dạng thông báo có biểu tượng. [Mục Active](https://gadgetbridge.org/gadgets/wearables/xiaomi/#redmi-watch-5-active) có cờ experimental. Không suy ra hỗ trợ renderer gốc, tùy chọn biểu tượng trên iPhone hay khả năng đồng tồn tại với Mi Fitness từ tích hợp Android.
- **UNKNOWN trên đúng phiên bản.** ProbeWatch [danh mục lệnh](https://github.com/cperales/probewatch/blob/e0f9ef229ca84c3db47eab9c61b09f046383c563/docs/commands.md), [router](https://github.com/cperales/probewatch/blob/e0f9ef229ca84c3db47eab9c61b09f046383c563/docs/commands-internal.md) và [kết quả thiết bị](https://github.com/cperales/probewatch/blob/e0f9ef229ca84c3db47eab9c61b09f046383c563/docs/commands-tested.md) có kiểm thử thiết lập thông báo. Không tìm thấy phép thử chứng minh nhận tuyến hoặc khởi động AMap. Không coi danh mục là đầy đủ.
- **UNSUPPORTED khi suy rộng.** [openvela QuickApp](https://github.com/open-vela/frameworks_runtimes_quickapp/blob/dev/README_en.md) mô tả runtime ứng dụng trên NuttX. Không xác nhận entry gốc của ảnh này. [Apple ANCS](https://developer.apple.com/library/archive/documentation/CoreBluetooth/Reference/AppleNotificationCenterServiceSpecification/Specification/Specification.html) mô tả sự kiện thông báo iOS, gồm thay đổi và gỡ. Sự kiện đó không bảo đảm đồng hồ xóa nội dung cũ khi điện thoại ngừng gửi.

## Tái kiểm tra bảng ngoại tuyến

Chạy Python 3 từ gốc repository nếu đã có bản trích xuất riêng đúng hash, bật assert. Đoạn kiểm tra chỉ đọc, không chạy firmware. Nó kiểm tra dữ liệu và đích nhảy, không thay thế việc đọc luồng lệnh trên.

```python
from hashlib import sha256
from pathlib import Path
from struct import iter_unpack, unpack_from
import re

data = Path("build/w010/image1.bin").read_bytes()
assert sha256(data).hexdigest() == "3b903d064de7e82b9237900d6e6760a52fb606748226b4914a787b201fd803b2"
for term, offsets in [(b"amap", [0x2a911c, 0x2c67c1, 0x302862]),
                      (b"navigation", [0x2a9110]),
                      (b"com.autonavi.minimap", [0xfd7b8, 0x2e4402])]:
    assert [m.start() for m in re.finditer(re.escape(term), data, re.I)] == offsets
tables = []
for lo, hi in [(0x49a568, 0x49ac14), (0x49ac14, 0x49b2c0)]:
    rows = list(iter_unpack("<II16sI", data[lo:hi]))
    pairs = [(name.split(b"\0")[0], fn) for _, _, name, fn in rows]
    assert len(rows) == len(dict(pairs)) == 61
    assert all(fn & 1 and 0x12026000 <= fn - 1 < 0x12026000 + len(data) for _, fn in pairs)
    tables.append(pairs)
    print(hex(lo), len(rows), sha256(data[lo:hi]).hexdigest())
assert tables[0] == tables[1]
for code, expected in [(47, b"rc_main"), (54, b"vitality"), (59, b"world_clock"),
                       (71, b"amap"), (72, b"navigation")]:
    pc = 0x2a8d36
    adr = pc + 2 * unpack_from("<H", data, pc + 2 * (code - 3))[0]
    op = unpack_from("<H", data, adr)[0]
    assert op & 0xff00 == 0xa100
    off = ((adr + 4) & ~3) + 4 * (op & 255)
    assert data[off:off + len(expected) + 1] == expected + b"\0"
    assert (expected in dict(tables[0])) == (code < 71)
    print(code, hex(adr), expected, expected in dict(tables[0]))
for index, offset in [(64, 0x2e4402), (113, 0x302855)]:
    ptr, kind = unpack_from("<II", data, 0x306dac + 8 * index)
    assert (ptr, kind) == (0x12026000 + offset, 47)
    assert 0x15f25e + 2 * data[0x15f25e + kind - 1] == 0x15f294
```

## Cổng mở lại

- **W0.16b NO-GO.** Cần bằng chứng mới như điểm vào nhận tuyến có đường gọi tới màn hình trên đúng bản Global, hoặc tài liệu model-specific xác nhận giao diện dẫn đường từ điện thoại. Chỉ có nhãn, định vị tập luyện hay thông báo có icon chưa đạt. W0.16c/d chưa mở.
- **W2.0 dự phòng, chờ duyệt.** Nghiên cứu offline thông báo iOS do ứng dụng sở hữu, với chỉ dẫn ngắn, thời điểm hiệu lực hiển thị rõ và tình huống cập nhật, mất GPS, mất kết nối, đến nơi. Cần xác định liệu nội dung cũ có thể bị hiểu nhầm khi không còn sự kiện thu hồi. Dừng nếu không bảo toàn Mi Fitness và dữ liệu người dùng. Chưa sửa iOS hoặc gửi thông báo.
- W0.15b/c và W0.14b tạm hoãn. W1.0 NO-GO. Không dùng khóa, không ghép nối, không gửi Bluetooth/OTA, không cài gói hoặc tác động thiết bị. Bảo toàn HyperOS, liên kết tài khoản, ghép nối iPhone, sức khỏe, đồng bộ, thông báo và cuộc gọi là điều kiện bắt buộc.
