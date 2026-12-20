# W0.19a — Gen2 Dynamic Data Source Investigation

20/12/2026 · Redmi Watch 5 Active M2351W1 · Global n65agl HyperOS V2.2.111 · Mi Create 3651 · 320 × 385 · 0 đồng

**NO-GO cho W0.19b–d và triển khai thật.** Có bằng chứng tĩnh cho việc liên kết trường dữ liệu với hàm đọc, nhóm tác vụ làm mới và chọn ảnh có sẵn theo giá trị. Chưa xác minh nguồn do WristNav iOS sở hữu, giao diện thay ảnh trong RAM, hay cơ chế tự hết hạn khi điện thoại im lặng. Đề xuất W2.0 Notification Navigation offline, chờ duyệt.

## Đối chiếu 40 mục

Đã đọc lại [sources.json tại d7aa9e6](https://github.com/ooflet/Mi-Create/blob/d7aa9e682d43a2454363dbaaba809125901f7b06/src/data/sources.json#L4594-L4835) theo khóa `redmi_watch_5_active`. 40 mục gồm 1 lựa chọn trống, 6 cờ và 33 trường khác. Mã dưới đây là chuỗi FPRJ, không phải mã truyền qua Bluetooth. Cột mẫu chỉ tính Value_Src hoặc Index_Src và đối chứng nhị phân theo [W0.2](DYNAMIC_WIDGET_RESEARCH.md), [W0.3](DYNAMIC_WATCHFACE_PACKAGE.md). Dấu — nghĩa là không thấy trong năm mẫu khảo sát.

| Nhóm | Mã và ý nghĩa trong profile | Mẫu có liên kết |
|---|---|---|
| Trống và trạng thái hợp lệ | 0 trống, 1/4 nhiệt độ, 2/5 pin, 3/6 sức khỏe | —. Visible_Src 0 riêng biệt. Tên mục 4 ghi invalid nhưng tip mô tả valid, chưa dùng làm điều kiện. |
| Giờ | 0811 toàn bộ, 0911 đơn vị, 1000911 hàng chục | DOTs, NothingRus, Two Skies dùng giờ nguyên. Dash và Tech HUD dùng hai chữ số. |
| Phút | 1011 toàn bộ, 1111 đơn vị, 1211 hàng chục | Cùng phân bố như giờ |
| Giây | 1811 toàn bộ, 1911 đơn vị, 1001911 hàng chục | DOTs và Two Skies dùng giây nguyên. Dash dùng hai chữ số. |
| Ngày | 1812 toàn bộ, 1912 đơn vị, 1001912 hàng chục | Cả năm dùng 1812. Hai phần chữ số — |
| Lịch | 2012 thứ, 1012 tháng, 0812 năm, 0813 AM/PM | Cả năm có thứ. Trừ Two Skies đều có tháng. Năm và AM/PM — |
| Pin | 0841 phần trăm | DOTs, Dash, Tech HUD, NothingRus |
| Trạng thái máy | 1841 ngủ, 2041 Bluetooth, 3041 khóa màn hình | —. Tín hiệu kết nối không cho biết tuổi dữ liệu. |
| Cảm biến và sức khỏe | 0822 nhịp tim, 1022 khoảng HRM, 0826 căng thẳng, 0828 điểm ngủ | 0822 trong DOTs, Dash và Tech HUD. Còn lại — |
| Hoạt động | 0821 bước, 1021 tiến độ bước, 0823 calo, 1023 tiến độ calo, 0824 đứng | DOTs, Dash, Tech HUD, NothingRus có 0821 và 0823. Còn lại — |
| Thời tiết, ứng viên đồng bộ qua điện thoại | 2031 °C, 40009031 °F, 3031 biểu tượng, 5031 chưa rõ | 2031 trong DOTs, Tech HUD, NothingRus, Two Skies. °F chỉ DOTs. Biểu tượng trong NothingRus và Two Skies. 5031 —, tên nói thời tiết nhưng tip nói điểm ngủ. |

**VERIFIED về metadata.** Hợp năm mẫu có 19 mã trong profile. Đối chiếu chuỗi thiếu số 0 đầu theo mã profile. Giữ riêng quy tắc đã quan sát 1000911 → byte 0a 11 của Tech HUD, không suy ra phép chuyển đổi chung cho 1001911 hay 40009031. [Wiki EasyFace](https://github.com/m0tral/EasyFace/wiki) mô tả vùng chạm, danh sách ảnh và số. [DOTs và Dash](https://github.com/m0tral/MiWatchLuaWatchfaces/tree/5af6e14ea92830a394c88dc04f76ceef697a6ded/_NonLuaModels/RedmiWatch5_Active) thuộc NON LUA. Hai XML có lần lượt 12 và 18 liên kết giá trị/chỉ số trong 13 và 26 widget. Không có BIN đối chứng cho hai mẫu đó. Xem [W0.15a](SCRIPTABLE_WATCHFACE_RUNTIME.md).

**UNKNOWN về nguồn gốc runtime.** Tên trường sức khỏe không xác nhận cảm biến trực tiếp hay giá trị tổng hợp. Dữ liệu thời tiết có thể do điện thoại đồng bộ qua dịch vụ hệ thống. Không có trường dành riêng cho văn bản, đường gấp khúc, tọa độ GPS, mã phiên hoặc dấu thời gian từ ứng dụng iPhone trong danh sách. Không thay đổi hoặc tái sử dụng sai mục đích bất kỳ nguồn hệ thống nào.

## Ba mẫu nhị phân và bằng chứng mới

Đọc lại bản cục bộ đã khóa SHA-256 theo [W0.5](GEN2_ASSET_DECODER.md) và [W0.7](GEN2_PACKAGE_VALIDATOR.md). So sánh bản ghi nhóm 7 và danh sách khung nhóm 3. Two Skies là đối chứng theo tên sản phẩm, chưa có FPRJ xác nhận profile. Không nâng mức WARNING của validator.

| Mẫu | Bản ghi nhóm 7 | Mã nguồn riêng | Dạng số | Dạng danh sách ảnh |
|---|---:|---:|---:|---:|
| Tech HUD VI | 12 | 12 | 11 | 1 thứ |
| NothingRus V2 | 11 | 10 | 8 | 1 thứ, 1 bước, 1 thời tiết |
| Two Skies Pop | 59 | 7 | 6 | 51 giờ, 1 thứ, 1 thời tiết |
| Tổng | 82 | 16 trong hợp | 25 | 57 |

Cả 57/57 danh sách có bit 1 của byte +13 bật. Đọc từ +16 theo từng số nguyên 32 bit little-endian cho dãy tăng nghiêm ngặt. Độ dài dãy bằng số khung của nhóm 3 được tham chiếu. Có **1.385 lượt ngưỡng**, gồm 51 × 24 cho giờ, 3 × 7 cho thứ, 61 cho bước, 36 và 43 cho thời tiết. Đây là tổng theo lượt dùng, có thể trùng ảnh. 51 danh sách theo giờ giải thích cách một cảnh thay đổi nhiều lớp cùng lúc mà không cần đổi ảnh từ điện thoại.

## Truy vết firmware chỉ đọc

Dùng Python và GNU ARM objdump Thumb trên image1 của [M2.1](QJS_RUNTIME_RESEARCH.md), SHA-256 đã đối chiếu `3b903d064de7e82b9237900d6e6760a52fb606748226b4914a787b201fd803b2`. Các offset hex cộng 0x12026000 để có địa chỉ ánh xạ. Chỉ đọc mã và dữ liệu, không thực thi firmware. Đường dưới là kết quả tĩnh có điều kiện, không phải log thiết bị.

### Gắn nguồn và lập lịch

1. Từ [đường tạo giao diện W0.16a](NATIVE_NAVIGATION_DISCOVERY.md), TBB 2a840e cho loại 7 đi tới 2a8440 và gọi 2a8470. Hàm lấy nibble cao byte +3. TBH 2a8488 chọn 2a84a6 cho dạng 1 và 2a857c cho dạng 2. Cả hai đọc tham chiếu +8 qua 18cfc4.
2. 2a84ec và 2a85d8 gọi 131d58 với con trỏ bản ghi và số lượng 1. 131dd0–131df6 giữ số lượng tại +2 của cấu trúc cơ sở, cấp vùng dài hai lần số lượng, lưu con trỏ ở +36 và chép ID. 133048 ghi callback ở +48 tại 1330c2. Địa chỉ Thumb của `clock_data_refresh` là 0xf3861 theo offset, literal tại 2a8b9c, có sáu nơi nạp gồm 2a8514 và 2a8600. Đây là đăng ký hàm đọc nội bộ cho widget. Chưa thấy API đăng ký nguồn từ xa.
3. 137c5c → 200abc tìm tác vụ cùng chu kỳ hoặc tạo tác vụ qua 19b25c. 200a30 gắn đối tượng và hàm xử lý. 200a00 duyệt danh sách và gọi gián tiếp tại 200a1a. Dạng 1 dùng 1f2360, dạng 2 dùng 1e9210. Cả hai đọc +48, chuyển +36 và +2 vào callback. Đường số chuyển kết quả tới 25e210.
4. Với hai nhánh trên, halfword +6 của mẫu số đều là 1000, danh sách đều là 0. Với nhóm thời gian, phép so unsigned tại 2a84f2 hoặc 2a85de giữ 1…99, còn lại chọn 100. Nhóm khác giữ giá trị ban đầu, 0 được thay bằng 1000 tại 137cd2. Đây là tham số lập lịch. Chưa đo đơn vị thực, thời điểm thức/ngủ, độ trễ hay tần số vẽ.

### Đọc giá trị và chọn ảnh

- **VERIFIED tĩnh.** f3866–f38ae đọc u16 LE rồi tách bit 15…12, 11…8, 7…3 và 2…0. TBB phân nhánh cho nhóm 1…5. Ví dụ byte 08 11 thành 0x1108, các phần là (1,1,1,0). Nhánh thời gian f38b8 và TBH f3a6e dẫn tới f3a80, f3d5e, f3d9c cho giờ, phút, giây. 12c46c xét ba bit thấp, có hai nhánh lấy phần dư chia 10 và chia trước cho 10 rồi lấy phần dư. Điều này khớp 09 11 và 0a 11 trong Tech HUD.
- **VERIFIED tĩnh.** Với giả thiết 2041 mã hóa thành 20 41, phép tách cho (4,1,4,0). TBH f39a6 dẫn đến f3cec, truy vấn 0x8010 qua 19f7e4 và 16de60, duyệt danh sách theo ID rồi đọc +16 nếu tìm thấy. **HYPOTHESIS** đây là trạng thái BT theo profile. Chưa có mẫu 2041 để kiểm tra quy ước, chưa chứng minh phản ánh kết nối riêng của WristNav. 3041 nếu diễn giải tương tự đi thẳng tới f3f54 từ bảng này. Không mặc định mọi mục của công cụ có nhà cung cấp trên firmware.
- **VERIFIED tĩnh.** 2a8634–2a8646 kiểm tra bit 1 tại +13, đặt kiểu 1 qua 174558 và truyền bảng +16 qua 1e93bc. Thuộc tính ảnh giữ kiểu tại +42 và con trỏ ngưỡng tại +56. 1e9230 gọi hàm đọc. Có hằng số 1/256 tại 1e93b0 trong đường chuyển giá trị. 1e924e–1e9254 có thể trả về sớm nếu giá trị thô bằng lần trước. Nhánh 1 của TBB 1e9298 so các cặp ngưỡng tại 1e92ea, chọn i nếu giá trị thuộc [ngưỡng i, ngưỡng i+1). 1e9392 kiểm tra bằng ngưỡng cuối. Không suy ra quy tắc kẹp mọi giá trị vượt biên.
- **VERIFIED tĩnh.** 176308 kiểm tra chỉ mục, bỏ qua khi không đổi, đọc con trỏ ảnh từ bảng +28 tại 1763bc rồi chuyển tới 18d384. Các offset thuộc cấu trúc ảnh khác với cấu trúc cơ sở. Có trạng thái thay đổi trong RAM, chưa thấy giao diện được hỗ trợ để điện thoại ghi hoặc thay bitmap, quản lý thời gian sống bộ đệm hay cập nhật nguyên tử. [W0.4](GEN2_COMPILER_VALIDATION.md) và [W0.6](GEN2_IMAGE_ENCODER.md) chỉ cung cấp giới hạn công cụ và codec.

## Ma trận quyết định

| Khả năng | Mức | Giới hạn áp dụng |
|---|---|---|
| Nguồn widget | VERIFIED | 40 mục công cụ, 19 có đối chứng mẫu, 16 mã nhị phân khác nhau. Không phải 40 API đã thử trên máy. |
| Làm mới | VERIFIED tĩnh | Có callback và bộ lập lịch. Chu kỳ thực và hành vi khi màn hình tắt UNKNOWN. |
| Số, chữ và ảnh | VERIFIED một phần | Chữ số bitmap, nhãn vẽ sẵn và ảnh theo chỉ mục có đối chứng. Dấu vết lv_baselabel ở f3f56 chưa chứng minh nhận tên đường UTF-8 tùy ý. |
| Dữ liệu bên ngoài | UNSUPPORTED | Không có giao diện công khai đã xác minh cho iPhone cung cấp trường Gen2 tùy chỉnh. |
| Thay ảnh RAM | UNKNOWN | Thay chỉ mục ảnh có sẵn khác với cập nhật dữ liệu pixel. [ProbeWatch](https://cperales.github.io/probewatch/watchface-installers/) tách luồng mặt thường và AIShan, chưa chứng minh cập nhật tại chỗ. |
| Vẽ tuyến và vị trí theo thời gian thực | UNSUPPORTED | 2a85b2 đọc tọa độ có dấu từ mục bố cục. Nhiều lớp hoặc chọn cảnh không chứng minh có tọa độ động, canvas, polyline, heading hay zoom do điện thoại điều khiển. |
| Tự ẩn chỉ dẫn cũ | UNSUPPORTED | 1e927a và 1e9286 có hai đường truyền cờ khác nhau tùy giá trị. Chưa nối được với timestamp, hạn hiệu lực hoặc bộ đếm từ lần nhận cuối. Phiên có thể còn kết nối khi iPhone đã ngừng gửi. |
| Đồng tồn tại Mi Fitness | UNKNOWN | [Xiaomi](https://www.mi.com/global/support/faq/details/KA-484706/) mô tả quản lý mặt thông thường. Chưa có kiểm chứng cho kênh tùy chỉnh với ghép nối iPhone hiện tại. |
| Phục hồi không reset | UNSUPPORTED | [W0.12](BOOTLOOP_RECOVERY_DEEP_INVESTIGATION.md) và [W0.17a](ANDROID_ASSISTED_PHONE_MIGRATION.md) chưa chứng minh phục hồi an toàn và giữ dữ liệu. |

[W0.8](GEN2_PACKAGE_BUILDER.md) và [W0.9](GEN2_OFFLINE_RENDERER.md) kiểm tra mô hình, lớp ảnh và quy ước widget trên máy tính. [W0.14c](ALBUM_WATCHFACE_DYNAMIC_UPDATE.md) kiểm tra hết hạn ở simulator. Không chuyển các kết quả đó thành bằng chứng thiết bị. Không có phép đo mới trên đồng hồ.

## Tái lập phép đếm offline

Python 3, chạy từ gốc repository với các bản sao nghiên cứu cục bộ đúng hash bên dưới. Chỉ dùng cho ba mẫu đã qua kiểm tra cấu trúc. Không tải mẫu trong CI. Trường đầu ra mỗi tệp là SHA-256, số bản ghi và số ID riêng.

```python
from pathlib import Path
from collections import Counter
from hashlib import sha256
from struct import unpack_from

def audit(path):
    data = Path(path).read_bytes()
    n, table = unpack_from("<II", data, 176 + 7 * 8)
    assert n <= 256 and table + 16 * n <= len(data)
    counts = Counter()
    for i in range(n):
        key, _, offset, size = unpack_from("<4I", data, table + 16 * i)
        assert key == 0x07000000 + i and size >= 16 and offset + size <= len(data)
        source, _, style, _, period, ref = unpack_from("<HBBHHI", data, offset)
        assert ref >> 24 == 3
        assert (style >> 4, period) in ((1, 1000), (2, 0))
        if style >> 4 == 2:
            assert data[offset+13] & 2 and (size-16)%4 == 0
            m, images = unpack_from("<II", data, 176 + 3*8)
            assert (ref & 0xffffff) < m
            k, _, pos, length = unpack_from("<4I", data, images + 16*(ref & 0xffffff))
            assert k == ref and pos+length <= len(data) and length >= 2
            frames = data[pos+1]
            thresholds = unpack_from("<"+"i"*((size-16)//4), data, offset+16)
            assert frames == len(thresholds) and frames > 0
            assert all(a < b for a,b in zip(thresholds, thresholds[1:]))
            counts[source, frames] += 1
        else:
            counts[source, 0] += 1
    print(sha256(data).hexdigest(), n, len({k[0] for k in counts}))
    return counts

total = Counter()
for path in ("build/w05/tech-hud-vi.bin", "build/w07/n.bin", "build/w05/two-skies-pop.bin"):
    total.update(audit(path))
print(len({k[0] for k in total}), sum(total.values()))
print(sum(n for (_, f), n in total.items() if f), sum(f*n for (_, f), n in total.items()))
```

- Tech HUD VI · `6499c8028245a4c6f0a5b2f352fabb14f639667a4587af0c587d67e94bfe135b`
- NothingRus V2 · `23d334eca378f97348413e93ff74424287b77e6c878b14c957326a150b0dbc9b`
- Two Skies Pop · `6a461ee1df39a0c23fa290a3b6678caf367d4a0a5eb3122d3dd1fe2b2a7c18f1`

## Điều kiện mở lại

Cần bằng chứng đúng model về giao diện được hỗ trợ để nhận giá trị ngoài hoặc thay tài nguyên đang hiển thị mà không cài lại. Chỉ sau khi xác định được bên nhận và vòng đời cập nhật mới xem xét PoC. Cần cơ chế xử lý im lặng ngay phía hiển thị trước khi xem xét dẫn đường. Không giả mạo dữ liệu, không dùng lại đường cài mặt để truyền liên tục. Chỉ phân tích offline, không thay đổi thiết bị, iOS hay ghép nối. Dừng tại W0.19a.
