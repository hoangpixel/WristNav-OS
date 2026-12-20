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
