# W0.2 — Widget giờ, ngày và pin trên Redmi Watch 5 Active

**19/12/2026 · Đích M2351W1 / HyperOS V2.2.111 · Windows x64 · 0 đồng**

**GO cho bản xem trước V0.0.2 trên máy tính. NO-GO cho gói động và thử trên đồng hồ.** Đã đối chiếu được các trường giờ, phút, giây, thứ và ngày giữa profile Watch 5 Active của Mi Create và một mẫu cộng đồng dành cho đúng tên sản phẩm. Chưa có đối chứng tương đương cho pin, tháng và năm trong mẫu. Chưa có bằng chứng mẫu chạy trên đúng bản Global 2.2.111 của đích nghiên cứu.

[W0.1 tại 292694f](https://github.com/hoangpixel/WristNav-OS/pull/16) vẫn là công cụ xuất **ảnh tĩnh**. W0.2 giữ nguyên công cụ đó, [quy tắc dự án](../AGENTS.md), HyperOS, Mi Fitness và ứng dụng gốc. Không đọc lại OTA, không cài công cụ, không giao tiếp với thiết bị.

## Xem và kiểm thử

Mở [watchface/widgets.html](../watchface/widgets.html) từ thư mục dự án bằng Edge. Không cần máy chủ. Giữ [widgets.js](../watchface/widgets.js) và [ảnh W0.1](../watchface/wristnav-demo.png) cạnh trang HTML.

![Bản xem trước offline với mặt 320 × 385 và điều khiển mô phỏng](../watchface/widgets-preview.png)

- **Giờ máy tính** lấy giờ địa phương, thứ và ngày từ máy tính. Hiển thị 24 giờ, ngày/tháng/năm và quy ước thứ bằng tiếng Việt là lựa chọn của WristNav.
- **Ngày nhuận** và **Giao thừa** đưa đồng hồ mô phỏng về một giây trước mốc chuyển ngày. Chọn **+1 giây**, **+1 phút** hoặc **Chạy** rồi **Tạm dừng**. Lịch giả lập dùng UTC và thời gian trôi đo bằng đồng hồ đơn điệu của trình duyệt. Khi trang ẩn thì ngừng vẽ, khi hiện lại thì tính lại giờ.
- **Pin mô phỏng** nhận 0–100% từ thanh trượt. Khi không có dữ liệu, dấu gạch ngang thay cho giá trị và vạch pin được xóa. Màu vàng ở mức ≤ 15% chỉ là quy ước UI. Không đọc pin của đồng hồ, iPhone hay máy tính.
- Khung 320 × 385 dùng 66 px trên cho widget và 319 px dưới từ ảnh gốc WristNav. Mũi tên, khoảng cách, sơ đồ và ETA giữ nguyên, có thể khác giờ hiển thị. Không dùng để dẫn đường. Trang này không xuất tệp cài đặt.

Chạy từ thư mục gốc với Python 3.10+ và Edge trên Windows. Ví dụ dùng Python đã có trong môi trường dự án.

```powershell
$python = (Get-ChildItem "$env:LOCALAPPDATA/WristNav-Toolchains/sifli-python" -Recurse -File -Filter python.exe | Select-Object -First 1).FullName
& $python -I -B -W error watchface/test_widgets.py
```

## Từ trường thiết kế đến tài nguyên của mặt đồng hồ

### Mi Create và nguồn hệ thống

[Mi Create](https://github.com/ooflet/Mi-Create/blob/d7aa9e682d43a2454363dbaaba809125901f7b06/src/data/devices.json#L74-L79) tách Watch 5 Active 320 × 385 khỏi Watch 5 và 5 Lite. [Bảng thiết bị](https://github.com/ooflet/Mi-Create/blob/d7aa9e682d43a2454363dbaaba809125901f7b06/src/utils/data.py#L282-L296) ánh xạ mã công cụ `3651` tới `redmi_watch_5_active`. Đây là mã của công cụ, không thay thế mã model Xiaomi.

[Danh sách nguồn](https://github.com/ooflet/Mi-Create/blob/d7aa9e682d43a2454363dbaaba809125901f7b06/src/data/sources.json#L4594-L4835) có 40 mục, gồm cả trạng thái hợp lệ và mục trống. [Mô hình dự án](https://github.com/ooflet/Mi-Create/blob/d7aa9e682d43a2454363dbaaba809125901f7b06/src/utils/project.py#L676-L703) chọn bảng theo thiết bị. Đối tượng số lấy nguồn từ `Value_Src`, danh sách ảnh lấy chỉ số từ `Index_Src`. [Trường bố cục](https://github.com/ooflet/Mi-Create/blob/d7aa9e682d43a2454363dbaaba809125901f7b06/src/utils/project.py#L170-L200) mô tả vị trí, kích thước, danh sách bitmap, số chữ số, căn lề, khoảng cách và xử lý số 0 đầu. [Canvas](https://github.com/ooflet/Mi-Create/blob/d7aa9e682d43a2454363dbaaba809125901f7b06/src/widgets/canvas.py#L1326-L1390) ghép ảnh chữ số. Không có căn cứ chuyển trực tiếp font Segoe UI của bản xem trước thành font của firmware.

**Giới hạn vòng đời.** [Nguồn giờ của editor](https://github.com/ooflet/Mi-Create/blob/d7aa9e682d43a2454363dbaaba809125901f7b06/src/widgets/canvas.py#L185-L217) lấy thời gian máy tính, dùng định dạng giờ 12 tiếng dù mô tả trường Hour ghi 0–23. Bộ vẽ số có [timer 100 ms](https://github.com/ooflet/Mi-Create/blob/d7aa9e682d43a2454363dbaaba809125901f7b06/src/widgets/canvas.py#L1280-L1294) và [thao tác bắt đầu/dừng](https://github.com/ooflet/Mi-Create/blob/d7aa9e682d43a2454363dbaaba809125901f7b06/src/widgets/canvas.py#L1437-L1453). [Pin xem trước](https://github.com/ooflet/Mi-Create/blob/d7aa9e682d43a2454363dbaaba809125901f7b06/src/data/preview_data.json) có giá trị mẫu. Chưa xác định chu kỳ cập nhật trên đồng hồ, cách xử lý đổi múi giờ, nguồn không hợp lệ hay thời điểm làm mới khi màn hình thức dậy.

### Mẫu cộng đồng và kiểm tra độc lập

[xag / Two Skies Pop](https://github.com/xag/watch-faces/blob/169d3913a4e23b060913a3fcfc89d5f81c1db561/redmi-watch-5-active/two-skies/README.md) mô tả mặt hai thành phố với giờ, giây và ngày cho Watch 5 Active. Tác giả mô tả phần giờ thứ hai dùng chênh lệch cố định. Không có phiên bản HyperOS hay log chạy đủ để xác nhận M2351W1 V2.2.111. Không dùng hình hoặc gói này làm tài nguyên WristNav.

Mẫu 449.052 byte từ [commit 169d391](https://github.com/xag/watch-faces/commit/169d3913a4e23b060913a3fcfc89d5f81c1db561), Git blob `0d7df39cd1b0c530852c749848c6d42ab1719199`, SHA-256 `6a461ee1df39a0c23fa290a3b6678caf367d4a0a5eb3122d3dd1fe2b2a7c18f1`. [Trình kiểm tra độc lập](../watchface/study_widgets.py) chỉ đọc mẫu có hash này. Kết quả là cách diễn giải có kiểm tra chéo của một tệp, không phải đặc tả biên dịch.

1. Tại offset 176, cách đọc mười cặp số little-endian 32 bit theo số mục và vị trí cho bốn nhóm có dữ liệu. Nhóm 0, 2, 3, 7 lần lượt có 64, 5, 50, 59 mục. Bảng bắt đầu ở 256. Tổng 178 khoảng dữ liệu liên tục, không chồng lấn từ sau bảng đến biên 438.364. Còn 10.688 byte cuối chưa phân loại.
2. Trong nhóm 0 có 59 liên kết duy nhất tới 59 mục nhóm 7. Hai số 16 bit kế tiếp ở từng mục liên kết cho tọa độ trong màn hình. Mọi mục nhóm 7 có tham chiếu ở độ lệch 8 trỏ tới nhóm 3. Các kích thước dưới đây là giá trị đọc trong tài nguyên đích, chưa xác minh mọi quy tắc căn chỉnh hay giải mã bitmap.
3. So hai byte đầu mỗi mục nhóm 7 theo thứ tự lưu với chuỗi bốn ký tự `id_fprj` trong Mi Create. Đối chiếu bằng hai cách đọc riêng bằng JavaScript và Python. Không mặc định mọi mã FPRJ đều được mã hóa theo quy tắc này.

| Nguồn ứng viên | Cặp byte | Số mục | Ví dụ chỉ số nhóm 7 → vị trí → tài nguyên nhóm 3 | Kết luận |
|---|---|---:|---|---|
| Giờ | `0811` | 52 | 51 → (30, 42) → 44, 37 × 80 | Có liên hệ tĩnh. Nhiều mục có thể chọn cảnh theo giờ, không suy ra có 52 đồng hồ. |
| Phút | `1011` | 2 | 52 → (113, 42) và 58 → (168, 256) → 44 | Dùng chung tài nguyên với giờ. |
| Giây | `1811` | 1 | 53 → (185, 86) → 45, 16 × 33 | Khớp đồng hồ có giây trong mô tả. |
| Thứ | `2012` | 1 | 54 → (32, 124) → 46, 58 × 29 | Có ứng viên cho thứ. |
| Ngày | `1812` | 1 | 55 → (86, 124) → 47, 14 × 29 | Có ứng viên cho ngày trong tháng. |
| Tháng và năm | `1012`, `0812` | 0 / 0 | Chỉ thấy trong profile | Hiển thị bằng lịch trình duyệt. |
| Pin | `0841` | 0 | Mi Create còn nêu cờ dữ liệu pin hợp lệ và không hợp lệ | Chưa có liên kết nhị phân được kiểm chứng. Chỉ mock. |
| Thời tiết, nhiệt độ | `3031`, `2031` | 1 / 1 | Khớp mô tả chức năng mẫu | Chỉ đối chiếu. Không dùng làm kênh dẫn đường. |

Tổng các dòng có kết quả bằng 59. Số 0 chỉ diễn tả không tìm thấy cặp byte ở vị trí khảo sát trong mẫu. Không suy ra model thiếu tính năng đó. [Xiaomi xác nhận biểu tượng pin trên một số mặt](https://www.mi.com/global/support/faq/details/KA-484653/) và [nhịp tim trực tiếp](https://www.mi.com/global/support/faq/details/KA-491274/). Điều này không cung cấp đặc tả trường phần trăm pin cho mặt tự tạo.

Nếu đã có bản mẫu và dữ liệu Mi Create hợp lệ tại máy, có thể tái lập ngoại tuyến bằng các đường dẫn ví dụ sau. Tham số `--sources` là tùy chọn. Công cụ không tải tệp, không giải nén ảnh đồ họa và không ghi gói.

```powershell
& $python -I -B watchface/study_widgets.py ..\watch-faces\redmi-watch-5-active\two-skies\two-skies-pop.bin --sources ..\Mi-Create\src\data\sources.json
```

## Kiểm thử và giới hạn của công cụ

| Kiểm tra thực hiện | Kết quả |
|---|---|
| [Kiểm thử giao diện](../watchface/test_widgets.py) trong Edge headless | **17/17 đạt**. Khung 320 × 385, giờ máy, qua ngày nhuận và năm mới, bước phút, sáu mức pin, mất và khôi phục pin, chạy, dừng và về giờ máy. Đã xem ảnh chụp trình duyệt. |
| [ProbeWatch e0f9ef2](https://github.com/cperales/probewatch/blob/e0f9ef229ca84c3db47eab9c61b09f046383c563/src/watchface_bin.py#L122-L180) trên Two Skies | **Không tương thích với bộ đọc này.** Đọc được độ dài khai báo 2.048, số mục 0, cuối bảng 438.364 trong khi công thức của công cụ cho 448. Không thể dùng kết quả này để tuyên bố mẫu lỗi hay hợp lệ với firmware. |
| Đối chứng dương [W0.1](WATCHFACE_REPRODUCTION.md) | Module ProbeWatch nguyên gốc kiểm tra đạt và dựng lại 246.872 byte trùng từng byte. 123.200 điểm ảnh đúng. Chỉ xác nhận cấu hình ảnh phẳng. |
| Python độc lập và profile Mi Create | Kiểm tra hash, 178 khoảng dữ liệu, 59 liên kết và đối chiếu các cặp tên/mã từ 40 mục của profile. Không chạy trình biên dịch đóng hoặc thử phần cứng. |

## Nguồn tham khảo và quyền sử dụng

- [ProbeWatch](https://github.com/cperales/probewatch/blob/e0f9ef229ca84c3db47eab9c61b09f046383c563/README.md#L161-L173) của cperales và cộng tác viên, AGPL-3.0-or-later. Dùng riêng module được khóa hash như W0.1. [Phần widget](https://github.com/cperales/probewatch/blob/e0f9ef229ca84c3db47eab9c61b09f046383c563/docs/watchface-installers.md#L122-L130) vẫn là công việc mở.
- [Mi Create d7aa9e6](https://github.com/ooflet/Mi-Create/blob/d7aa9e682d43a2454363dbaaba809125901f7b06/README.md#L59-L61) của ooflet dùng GPLv3 cho editor. Compiler của bên thứ ba không mở nguồn. [EasyFace b3255e1](https://github.com/m0tral/EasyFace/blob/b3255e12246181a6287329221f3bed51411d9ba8/README.md#L1-L41) liệt kê Active/Lite nhưng emulator mô tả S3. Không thấy giấy phép chung trong cây EasyFace hoặc xag/watch-faces. Chỉ đối chiếu tài liệu và metadata, không phân phối lại mã, mẫu, hình hoặc công cụ.
- [Gadgetbridge](https://gadgetbridge.org/gadgets/wearables/xiaomi/#redmi-watch-5-active) có đánh dấu thử nghiệm. Bản [GitHub AGPLv3](https://github.com/Freeyourgadget/Gadgetbridge/blob/a0948ee1cbc2a870f91d313f8e37df5f524465f7/LICENSE) đã chuyển phát triển sang Codeberg. [Schema tại a0948ee](https://github.com/Freeyourgadget/Gadgetbridge/blob/a0948ee1cbc2a870f91d313f8e37df5f524465f7/app/src/main/proto/xiaomi.proto#L393-L430) mô tả danh sách và quản lý mặt, tách khỏi [thẻ widget](https://github.com/Freeyourgadget/Gadgetbridge/blob/a0948ee1cbc2a870f91d313f8e37df5f524465f7/app/src/main/proto/xiaomi.proto#L232-L268). Không truy cập được bản Codeberg trong lần rà soát. Không suy rộng kết quả snapshot cũ sang bản mới nhất hoặc iOS.
- [Tài liệu cộng đồng của Tri Wahyu](https://github.com/triwahyu45/RE_Redmi-Watch-5-Active/blob/7eee280719fe747a6c7dcea90dab90f4007d2a34/docs/WATCHFACE_SPEC.md) nêu cấu trúc khác. Trường tại offset 4 và độ dài tại offset 8 không khớp mẫu. [py-moodface](https://github.com/changyy/py-moodface/blob/46e15fe8f4dae48fed709c4c4b86f6bf077ae87f/docs/reference.md#L79) cũng ghi cần compiler mới hơn cho 3651. Không trộn các mô tả để tạo gói.

## Quyết định và điều kiện W0.3

**Ưu tiên tìm cặp dự án nguồn và gói đã biên dịch có quyền sử dụng**, đúng 3651, có phần trăm pin chuyển 0–100%, tháng, năm, bằng chứng thay đổi qua thời gian hoặc sau ngủ/thức, cùng phiên bản compiler và firmware. Cần kiểm tra độc lập cách ghép từng chữ số, cờ hiển thị, phần cuối tệp và xác nhận trình đọc tương thích. Chưa đủ dữ liệu để xuất gói động V0.0.2.

**NO-GO cho nguồn WristNav từ iPhone.** [Interconnect](https://iot.mi.com/vela/quickapp/en/features/network/interconnect.html) mô tả ứng dụng Android và QuickApp. [Mi Fitness](https://www.mi.com/global/support/faq/details/KA-484713/) hỗ trợ nền album. Chưa xác minh API tạo nguồn dữ liệu tùy chỉnh tới mặt trên M2351W1, quyền hoạt động cùng Mi Fitness, hoặc cách mặt tự ẩn chỉ dẫn hết hạn khi mất kết nối. Dữ liệu sức khỏe và thời tiết không được dùng thay cho tuyến.

Chỉ xem xét tương tác thiết bị khi có cả đường triển khai và phục hồi phần mềm được hỗ trợ, kể cả khi mặt lỗi làm máy không vào được giao diện, và có phê duyệt mới. Giữ [NO-GO của W0](DYNAMIC_WATCHFACE_FEASIBILITY.md) cho cài đặt. Dừng tại W0.2.
