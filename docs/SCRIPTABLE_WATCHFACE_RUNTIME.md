# W0.15a — Scriptable Watchface Runtime

20/12/2026 · Redmi Watch 5 Active M2351W1 · Global n65agl HyperOS V2.2.111 · profile 3651 · 320 × 385 · 0 đồng

**NO-GO cho mặt QJS hoặc Lua trên thiết bị. GO đề xuất nghiên cứu W0.15b offline sau nghiệm thu.** Hai tham chiếu mới truy vết được dẫn tới xử lý đường dẫn và lựa chọn tên trong mã giao diện. Chưa có chuỗi thực thi từ gói mặt đồng hồ tới mã người dùng. Chưa mở W0.15b hoặc W0.15c.

## Câu hỏi mới so với W0 và M2

[W0](DYNAMIC_WATCHFACE_FEASIBILITY.md) và [M2.1](QJS_RUNTIME_RESEARCH.md) đã đếm chuỗi. Lần này kiểm tra nơi mã tiêu thụ từng chuỗi, đối chiếu với dự án nguồn cùng profile và một dự án có entry Lua trên model khác. Đã kiểm lại SHA-256 hai tệp cục bộ theo [W0.12](BOOTLOOP_RECOVERY_DEEP_INVESTIGATION.md). OTA có hash `c3aa723aed0987faec8d568aa25226c35ff2c8e0370b6c9c367b824307e6358e`, image1 có hash `3b903d064de7e82b9237900d6e6760a52fb606748226b4914a787b201fd803b2`.

Chỉ đọc image1 với Python và GNU Arm objdump Thumb đã có. Địa chỉ mã và chuỗi là offset hex trong tệp. Đổi sang địa chỉ XIP bằng cách cộng 0x12026000. VERIFIED chỉ áp dụng cho phép đọc hoặc luồng tĩnh nêu rõ. OBSERVED là kết quả nguồn bên ngoài. HYPOTHESIS cần đối chứng và UNKNOWN là chưa xác định.

## Ba thư mục QJS

```text
b7174 → b717a nếu kết quả bằng 0 → 76c38 mở /dyn_list.txt
  → đọc dòng → phân loại ký tự đầu → chọn tiền tố tại 76e8c
  → cấp phát → sao chép tiền tố → nối tên → ghi log → giải phóng
```

| Ký tự đầu dòng | Vị trí con trỏ | Offset chuỗi | Giá trị |
|---|---|---|---|
| 3 | 76e8c | 41ad89 | `/dynamic_app/qjs_wf/` |
| 4 | 76e90 | 41ad9e | `/dynamic_app/qjs_app/` |
| 5 | 76e94 | 41ad73 | `/dynamic_app/qjs_aod/` |

- **VERIFIED.** 76cae đọc byte đầu. 76cd4 trừ 51 thập phân, 76cda chọn nhánh khi chỉ số unsigned nhỏ hơn 3. 76da4 kiểm tra ký tự phân cách ở vị trí kế. 76dda tính địa chỉ bảng theo PC, 76ddc lấy con trỏ với bước 4. Các số trên thuộc định dạng dòng nội bộ. Không gán chúng cho lệnh cài hoặc loại gói.
- 76df2 cấp phát theo độ dài. 76e0a và 76e10 sao chép và nối chuỗi. 76e1a lấy format log liên quan tới dọn thư mục ở 76e9c, 76e1e ghi log, 76e24 giải phóng buffer. Đoạn này không chứng minh xóa thành công, nạp script hoặc chạy entry. Đường gọi lúc khởi động có điều kiện. Không biết nội dung danh sách trên thiết bị.
- **HYPOTHESIS.** Các tên gợi ý phân loại mặt, ứng dụng và chế độ luôn hiển thị. Chưa chứng minh thư mục tồn tại trên máy người dùng, AOD được bật hay runtime được phân phối cho SKU này.

## jsApplication và luaApplication

Tìm con trỏ tuyệt đối bỏ sót cả hai nhãn. Đã kiểm tra lại bằng địa chỉ tương đối PC và bảng nhảy Thumb. Trong hàm ở 2a8cc0, 2a8d02 kiểm tra bit thấp của halfword tại đối tượng +42. Nếu qua cổng, 2a8d1c–2a8d32 lấy 8 bit sau dịch phải 4, trừ 3 và kiểm tra chỉ số trong 0…69. Đích bằng 0x2a8d36 cộng hai lần phần tử u16 little-endian tại chỉ số đó.

| Giá trị sau dịch và lấy byte | Chỉ số bảng | Nhánh ADR | Chuỗi | Offset |
|---:|---:|---|---|---|
| 55 | 52 | 2a8e94 | jsApplication | 2a916c |
| 56 | 53 | 2a8e98 | luaApplication | 2a915c |
| 71 | 68 | 2a8eac | amap | 2a911c |
| 72 | 69 | 2a8eb0 | navigation | 2a9110 |

**VERIFIED.** Tính lại đích ADR bằng PC của lệnh cộng 4, căn xuống bội 4 rồi cộng immediate. Cả bốn đường đưa chuỗi vào r1 và hội tụ tại 2a8eb2, truyền đối tượng trong r0 tới 1625e0. Hàm này chuyển tiếp ra ngoài image1. Sau đó có đường duyệt các mục con từ 2a8f1c. Chưa xác định ý nghĩa chính xác của hàm đích hay callback sau đó.

Các giá trị thuộc một trường trong RAM, chưa ánh xạ về trường BIN. Việc cùng bảng có tên ứng dụng và điều hướng phù hợp giả thuyết nhãn hoặc đích tương tác. Không có căn cứ coi đây là bộ thông dịch, API bản đồ, nguồn vị trí hoặc quyền nhận dữ liệu từ iPhone.

## Đối chứng nguồn Lua

Kiểm tra [m0tral/MiWatchLuaWatchfaces tại 5af6e14](https://github.com/m0tral/MiWatchLuaWatchfaces/tree/5af6e14ea92830a394c88dc04f76ceef697a6ded) qua cây Git đệ quy đầy đủ và nội dung dự án. GitHub không báo giấy phép cho repo khi kiểm tra. Chỉ tham khảo, không sao chép mã hay ảnh, không chạy công cụ.

| Mẫu | Kết quả đọc mã nguồn | Phạm vi |
|---|---|---|
| [DOTs](https://github.com/m0tral/MiWatchLuaWatchfaces/blob/5af6e14ea92830a394c88dc04f76ceef697a6ded/_NonLuaModels/RedmiWatch5_Active/DOTs/DOTs.fprj) | DeviceType 3651, nền 320 × 385, 13 widget. Có nguồn thứ 2012 và danh sách ảnh. | Đúng profile, chưa có thực nghiệm xác nhận firmware. |
| [Dash](https://github.com/m0tral/MiWatchLuaWatchfaces/blob/5af6e14ea92830a394c88dc04f76ceef697a6ded/_NonLuaModels/RedmiWatch5_Active/Dash/wf_dash.fprj) | DeviceType 3651, 26 widget, trường Value_Src và bitmap chữ số. | Cùng giới hạn. |
| [Diffusion, Redmi Watch 4](https://github.com/m0tral/MiWatchLuaWatchfaces/blob/5af6e14ea92830a394c88dc04f76ceef697a6ded/RedmiWatch4/Diffusion/Diffusion.fprj) | DeviceType 365, 390 × 450, container Shape 34 mang tên app_main.lua. [app/main.lua](https://github.com/m0tral/MiWatchLuaWatchfaces/blob/5af6e14ea92830a394c88dc04f76ceef697a6ded/RedmiWatch4/Diffusion/app/main.lua) dùng LVGL, dataman theo dõi giờ, phút, pin và callback đổi trạng thái màn hình. | Ví dụ về cấu trúc dự án script trên thiết bị khác. Chưa xác nhận loader nhị phân hoặc timer tương đương trên Active. |

[README upstream](https://github.com/m0tral/MiWatchLuaWatchfaces/blob/5af6e14ea92830a394c88dc04f76ceef697a6ded/README.md) xếp Redmi Watch 5 Active dưới nhóm NON LUA. Nhánh thư mục tương ứng có 231 tệp gồm hai FPRJ và 229 PNG. Hai FPRJ chỉ dùng Shape 30, 31, 32. Không thấy entry Lua hay JS trong hai dự án. Đây là đối chứng âm có phạm vi hẹp. Không dùng cách phân nhóm của tác giả để khẳng định firmware tuyệt đối không hỗ trợ Lua. Không suy từ Watch 5, Watch S3 hoặc Mi Band.

## Ranh giới ứng dụng và mặt đồng hồ

- [ProbeWatch dynamic app](https://github.com/cperales/probewatch/blob/e0f9ef229ca84c3db47eab9c61b09f046383c563/docs/dynamic-app.md) diễn giải các thư mục và mô tả RPK. [Báo cáo installer](https://github.com/cperales/probewatch/blob/e0f9ef229ca84c3db47eab9c61b09f046383c563/docs/watchface-installers.md) nêu các slot trong APK và cài mặt thường. Đối chiếu [issue 20](https://github.com/cperales/probewatch/issues/20) và [issue 21](https://github.com/cperales/probewatch/issues/21) chưa thấy chứng cứ mặt thực thi script trên M2351W1 Global 2.2.111. Phản hồi status 1 đã phân tích ở [M2.2](RPK_INSTALL_HANDLER_RESEARCH.md) và [M2.3](RPK_RUNTIME_REGISTRATION_RESEARCH.md) thuộc đường ứng dụng.
- [Xiaomi Vela](https://iot.mi.com/vela/quickapp/en/guide/framework/manifest.html) có manifest, định tuyến trang và [vòng đời app, trang](https://iot.mi.com/vela/quickapp/en/guide/framework/script/lifecycle.html). [M0](STOCK_MINI_APP_FEASIBILITY.md) và [M1](HELLO_WRISTNAV_VELA.md) giới hạn kết quả Hello WristNav ở simulator Vela. [openvela QuickApp](https://github.com/open-vela/frameworks_runtimes_quickapp/blob/58af216ec93b13f572aacb3e41b8e39a130056bf/README_en.md) mô tả loader RPK, QuickJS, LVGL và vòng đời ứng dụng. Chưa có liên kết build hoặc ABI tới loader watchface của M2351W1.
- [W0.13](STOCK_WATCHFACE_COMPATIBILITY.md) cho thấy cách firmware đọc descriptor mặt thường. [W0.14a](MIFITNESS_ALBUM_WATCHFACE.md) và [W0.14c](ALBUM_WATCHFACE_DYNAMIC_UPDATE.md) chỉ xác nhận chọn ảnh thủ công và mô phỏng. Không có bằng chứng về entry script trong các luồng này.

## Ma trận kết luận cho M2351W1 Global 2.2.111

| Cần cho WristNav | Trạng thái QJS và Lua | Bằng chứng còn thiếu |
|---|---|---|
| Định dạng, loader, entry | UNKNOWN cho cả hai | Mẫu đúng model có nguồn hợp lệ và chuỗi chọn mặt → nạp → chạy entry |
| Đồ họa và tương tác | UNKNOWN | Binding vẽ, tài nguyên và sự kiện có thể gọi từ script trên mặt đang chọn |
| Timer và vòng đời | UNKNOWN | Callback định kỳ, ẩn/hiện, ngủ/thức, giải phóng và hạn dữ liệu khi nguồn ngừng gửi |
| Nguồn dữ liệu | Widget khai báo OBSERVED, nguồn script UNKNOWN | API đăng ký dữ liệu bên ngoài, cập nhật khi đang chạy và hủy đăng ký |
| Thực nghiệm mặt lập trình được | Chưa tìm được mẫu đủ bằng chứng | Phiên bản, profile và quan sát thực thi logic riêng, tách khỏi thay số theo widget |
| An toàn và phục hồi | NO-GO | Giữ tài khoản, Mi Fitness, bond iPhone, dữ liệu sức khỏe, thông báo và cuộc gọi qua lỗi và reboot |

**Quyết định.** Tạm dừng nhánh triển khai runtime. Đề xuất W0.15b sau duyệt vì kênh thông báo chính thức vẫn đáng đánh giá độc lập. Ưu tiên kiểm tra tài liệu về thay thế, xóa và hết hạn thông báo trên iPhone và đồng hồ. Không coi việc nhận thông báo là bằng chứng có đầu vào cho script.

W0.15c chưa mở. Chỉ xem xét khi có bằng chứng mới đủ để mô hình hóa giao diện tương thích và kiểm tra hết hạn tại nơi hiển thị. Không dựng lại simulator từ giả định. Giữ W0.14b tạm hoãn và W1.0 NO-GO. Không kết nối thiết bị, lấy khóa, xuất gói, sửa firmware hoặc thay đổi WristNav iOS.

## Bổ sung W0.15a — EasyFace, mẫu NON LUA và Mi Fitness iOS

### Ba phạm vi hỗ trợ khác nhau

| Nguồn khóa commit, kiểm tra 20/12/2026 | Điều đối chiếu được | Giới hạn |
|---|---|---|
| [EasyFace b3255e1](https://github.com/m0tral/EasyFace/blob/b3255e12246181a6287329221f3bed51411d9ba8/README.md) | Tác giả liệt kê Redmi Watch 5 Active/Lite trong phạm vi công cụ thiết kế. Hướng dẫn cài mặt tùy chỉnh dùng Mi Fitness mod cho Android. | Danh sách model không xác nhận engine Lua, QJS, khả năng cài bằng Mi Fitness iOS hoặc hỗ trợ chính thức từ Xiaomi. |
| [MiWatchLuaWatchfaces 5af6e14](https://github.com/m0tral/MiWatchLuaWatchfaces/tree/5af6e14ea92830a394c88dc04f76ceef697a6ded/_NonLuaModels/RedmiWatch5_Active) | Có nguồn riêng cho Active trong nhóm NON LUA. Đã tách khỏi thư mục Lite khi đếm. | Thiếu cặp BIN xác minh cho DOTs và Dash và kết quả trên Global V2.2.111. |
| [MiWatchEmulator f637d22](https://github.com/m0tral/MiWatchEmulator/blob/f637d22a07727e59ffe96aa919b1a9193d23db95/README.md) | Tài liệu nêu kích thước cho Redmi Watch 4, Redmi Watch 5 và Xiaomi Watch S3. EasyFace mô tả nền giả lập S3. | Không thấy profile Active 3651 được công bố. Đường cài vào emulator Windows không chứng minh đường cài lên đồng hồ qua iPhone. |

Cả ba repo cùng tác giả, không tính là ba xác nhận độc lập. GitHub không trả về giấy phép xác định cho cả ba ở thời điểm kiểm tra. Chỉ đọc tài liệu, cây tệp và nội dung văn bản. Không tải hoặc chạy bộ cài, compiler, emulator, không đưa mã hoặc ảnh upstream vào Git.

### Kiểm kê FPRJ và đối chiếu Gen2

Phân tích hai XML bằng ElementTree trong RAM. Đếm từng Widget theo Shape, tách BitmapList theo dấu gạch đứng, bỏ tiền tố chỉ mục và đối chiếu tên với cây images/ đúng dự án. Mỗi lượt dùng ảnh được tính riêng, kể cả ảnh lặp và Bitmap của Screen. Loại bản preview trùng tên trong output/ khi đối chiếu. Không kiểm tra pixel PNG hoặc suy ra số descriptor nhị phân từ số tên.

| Chỉ số | DOTs | Dash |
|---|---:|---:|
| Shape 30 / 31 / 32 | 1 / 1 / 11 | 8 / 6 / 12 |
| Tổng widget | 13 | 26 |
| Lượt tham chiếu PNG / tên duy nhất | 132 / 51 | 224 / 122 |
| Tên không tìm thấy trong images/ | 0 | 0 |
| Danh sách ảnh khác nhau theo thứ tự tên | 7 | 8 |
| Widget có Alignment bằng 1 | 4 | 8 |

Đã chạy lại [validator](../watchface/gen2_validator.py) trên hai cặp khóa hash [W0.7](GEN2_PACKAGE_VALIDATOR.md), dùng ZIP nguồn Tech HUD VI và FPRJ NothingRus V2. Cả hai đạt directory, descriptors, placements và giữ WARNING toàn gói. [check_pairs.py](../watchface/check_pairs.py) đối chiếu được nhóm 0 cho vị trí, nhóm 2 cho ảnh đơn, nhóm 7 liên kết với danh sách nhóm 3. Mối tương ứng Shape 30 với ảnh đơn, 31 với chỉ mục và 32 với chữ số chỉ là dự kiến khi áp sang hai FPRJ mới.

- **DOTs.** Tuần có Index_Src 2012 và bảy chỉ mục 0…6. Giờ, phút và pin dùng Value_Src 811, 1011, 841 tương tự NothingRus. Trường có tên widget_Second dùng 1811. Tên trường và thứ tự ảnh chưa xác nhận tần suất cập nhật hay ngày đầu tuần. widget_tempF khai báo 40009031 và Digits bằng 22. Không rút gọn mã nguồn hoặc diễn giải giá trị 22 thành số ô chắc chắn.
- **Dash.** widget_25 và widget_DistKm của NothingRus đều dùng Index_Src 821, cùng đủ 61 giá trị từ 0 tới 30000 bước 500. Dash còn dùng 821 cho một danh sách năm ngưỡng và một trường số. Vì vậy không xác định đơn vị, số ảnh hoặc ngữ nghĩa chỉ từ mã nguồn. 1001911 và 1911 chưa có ánh xạ tương ứng trong tập mã đã kiểm tra. Không mở rộng ngoại lệ 1000911 của W0.3 cho các mã mới.
- **Giới hạn công cụ.** Alignment bằng 1 nằm ngoài bốn cặp Alignment/Blanking mà check_pairs đã xác nhận. Phép kiểm tra hình chữ nhật nguồn hiện tại cho Dash image_01 trả X + Width = 3 + 318 = 321, vượt biên 320 một pixel. Chưa biết cách compiler hoặc firmware xử lý. Không kết luận mẫu gây lỗi. Không thay quy tắc validator. Chưa có BIN để kiểm tra offset, nén, padding, số khung thực, cắt ảnh hay tính tương thích.

### Mặt khai báo, Lua và giả thuyết QuickJS

| Lớp | Gen2 thông thường | Lua Diffusion trên Redmi Watch 4 | QJS trên M2351W1 |
|---|---|---|---|
| Tổ chức nguồn | Widget, ảnh đơn, danh sách và nguồn hệ thống | Container Shape 34, tên app_main.lua và tệp app/main.lua | Có tên thư mục, chưa có mẫu hoặc manifest mặt |
| Thực thi | Firmware xử lý mô tả tài nguyên trong tập đã kiểm tra | Mã Lua tạo giao diện LVGL, đăng ký dữ liệu và callback màn hình | Chưa xác minh loader, entry, API vẽ hoặc lịch gọi |
| Dữ liệu | Mã và bảng chỉ mục cố định | Các đăng ký dataman trong mẫu | Chưa thấy nguồn ngoài được hỗ trợ hoặc TTL nhận từ iPhone |

Hai mẫu NON LUA không loại trừ khả năng tồn tại engine khác. Ngược lại, phân loại thư mục QJS và nhãn jsApplication không xác nhận VM được gọi khi chọn mặt. Không thấy dự án QJS hoạt động đúng model trong ba repo. Chưa xác minh QuickJS có thể thay Lua. Điều kiện mở lại là mẫu có xuất xứ và quyền sử dụng, kèm bằng chứng loader nhận đúng định dạng, thực thi entry sau khi chọn mặt và gọi lại khi hiển thị trên M2351W1 V2.2.111. Không suy ra từ RPK hoặc trình giả lập S3.

### Cài đặt chính thức trên iPhone

[Xiaomi xác nhận hỗ trợ iOS](https://www.mi.com/uk/support/faq/details/KA-484658/) cho dòng Active. [Danh mục và đồng bộ](https://www.mi.com/global/support/faq/details/KA-484706/) cùng [Album chọn ảnh](https://www.mi.com/global/support/faq/details/KA-484713/) là hai phương án chính thức không có yêu cầu Android mod trong hướng dẫn. Phạm vi tài liệu theo model. Chưa xác nhận danh mục cụ thể của tài khoản iPhone người dùng trên Global V2.2.111.

Chưa tìm được giao diện chính thức nhập FPRJ, BIN Gen2 hoặc mặt script tùy ý từ Files, Share Sheet hay ứng dụng iOS khác. [xag](https://github.com/xag/watch-faces/blob/main/redmi-watch-5-active/README.md) cũng mô tả giới hạn danh mục đối với mặt cộng đồng. Chưa xác minh kênh công bố WristNav vào danh mục Xiaomi cho Active. Ảnh Album chỉ mang đồ họa tĩnh. Không coi đây là cách nhập widget, mã hoặc dữ liệu dẫn đường.

**Giữ quyết định W0.15a.** NO-GO cho cài tùy chỉnh và thử nghiệm thật. GO đề xuất W0.15b offline sau nghiệm thu. W0.15c chưa mở. Chi phí bổ sung 0 đồng.
