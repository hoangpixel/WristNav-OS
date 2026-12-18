# F4.2 — Triển khai và phục hồi M2351W1

**18/12/2026 · Xiaomi HyperOS V2.2.111 · Chi phí 0 đồng.** Giữ **NO-GO** cho triển khai firmware trên đồng hồ. Baseline V0.0.6 là commit `556ffb812efeb02801ac19fa14577edda4b2ca75`, đã vào `main` qua PR #7. Trước khi merge, cả hai build 523 HCPU đạt, binary lần lượt 563.192 B và 563.464 B, CTest 4/4 và web offline 14/14. F4.2 chỉ cập nhật tài liệu.

## Chứng nhận, PCB và hồ sơ service

| Nguồn | Xác nhận được | Giới hạn |
|---|---|---|
| RRA Hàn Quốc và Xiaomi Hàn Quốc | `R-R-xmi-M2351W1`, Xiaomi Communications, ngày 29/05/2024 theo RRA. | Bản ghi đã đọc không cung cấp PCB, BOM hoặc revision. [RRA](https://www.rra.go.kr/ko/license/A_b_popup_keyno.do?key_no=R-R-xmi-M2351W1) · [Xiaomi KR](https://www.mi.com/kr/product/redmi-watch-5-active/specs/) |
| Giteki Nhật Bản | Bản chỉ mục đối chiếu dữ liệu MIC ghi `018-240102`, **M2351W1**, Xiaomi Communications, ngày **30/05/2024**, một bản ghi radio và ba liên kết tài liệu. Hướng dẫn tiếng Nhật cũng in mã chứng nhận. | Trang chi tiết của bản sao trả HTTP 403 trong lần thử. Chưa kiểm tra được ba tài liệu, vì vậy chưa biết chúng có ảnh PCB hay revision. Chỉ mục là nguồn thứ cấp. [Trang tra cứu MIC](https://www.tele.soumu.go.jp/giteki/SearchServlet?pageID=js01) · [Chỉ mục ngày chứng nhận](https://fccid.io/giteki/year/2024/page/176) · [Bản sao hướng dẫn có mã Giteki](https://device.report/m/f9f70941b9a6c503bf2c5d69fd73b1d1cc3db7d4ef58aedf5fd040cd450cfcef) |
| EU và Đài Loan | EU DoC ghi LTAM608 và phiên bản phần mềm vô tuyến V2.1.41. Xiaomi Đài Loan liên kết M2351W1 với NCC `CCAK24LP1140T2`. | LTAM608 là trường hardware của chứng nhận. Chưa nối được với silkscreen PCB hoặc BOM của máy chạy V2.2.111. V2.1.41 là trường phần mềm vô tuyến trong hồ sơ. [EU DoC](https://i02.appmifile.com/502_operatorx_operatorx_xm/29/08/2026/2fcc090840966c72db4fc1b0b1b1e0df.pdf) · [Xiaomi TW](https://www.mi.com/tw/product/redmi-watch-5-active/specs/) |
| Ảnh và teardown độc lập | Ảnh macro Byterialab có marking đọc được SF32LB523L, phù hợp tên họ 523 Xiaomi công bố. Video độc lập tiếng Trung mô tả Watch 5 Active trên nền 52x. Video Trofim Viorel ghi nhận teardown đúng tên sản phẩm. | Chỉ ảnh Byterialab cung cấp marking đã đối chiếu trong hồ sơ này. Phần văn của bài ghi 551 và hai video chưa cung cấp revision, vùng hoặc firmware có thể nối với máy đích. Bài 52audio về **Watch 5** thuộc sản phẩm khác. [Xiaomi](https://www.mi.com/my/support/faq/details/KA-728115/) · [Ảnh macro](https://blog.byterialab.com/wp-content/uploads/2026/02/dassembed.jpeg) · [Bilibili](https://www.bilibili.com/video/BV1TATQzZEuM/) · [Trofim Viorel](https://www.youtube.com/watch?v=0VnaQEJNLOY) · [52audio](https://www.52audio.com/archives/242777.html) |

Không tìm thấy tài liệu service công khai có sơ đồ PCB, cổng cứu hộ và mapping revision của đúng máy trong các hồ sơ tra được. Xiaomi công bố hướng dẫn sử dụng và chuyển hậu mãi khi đồng hồ vẫn không lên nguồn. [Hướng dẫn Xiaomi](https://www.mi.com/es/support/user-guide-pdf/redmi-watch-5-active/) · [FAQ không lên nguồn](https://www.mi.com/global/support/faq/details/KA-484834/).

## BootROM, công cụ và bằng chứng chạy firmware

- **SiFli 52x.** Tài liệu thiết kế SF32LB523UB6 mô tả NOR ngoài dùng làm nguồn boot và UART phục vụ phát triển. SiFli tài liệu hóa ROM boot, chức năng xác thực ảnh, SFTool cho UART/NOR và UsartServer cho Debug IP nối tiếp trên các nền được hỗ trợ. Tài liệu bảo mật 52x mô tả chính sách có thể được cấu hình qua eFuse. Cần xác nhận từ nhà sản xuất về chế độ vòng đời, giao diện service được đưa ra trên PCB, quyền truy cập và định dạng image đúng revision trước khi coi bất kỳ đường nào là khả dụng trên retail. Phạm vi SWD trên kit không xác nhận SWD hoạt động trên đồng hồ. [Thiết kế 52x](https://wiki.sifli.com/en/hardware/SF32LB520-3-5-7-HW-Application.html) · [Bootloader](https://docs.sifli.com/projects/sdk/latest/en/sf32lb52x/bootloader.html) · [Bảo mật 52x](https://docs.sifli.com/projects/sdk/latest/en/sf32lb52x/middleware/security.html) · [SFTool GUI](https://docs.sifli.com/projects/sftool/zh_CN/get-started/) · [UsartServer](https://docs.sifli.com/projects/sdk/latest/en/sf32lb52x/tools/UsartServer/UsartServer_UM.html).
- **Target SF32LB523 chính xác.** SiFli liệt kê `eh-lb523` cho ví dụ phát video LVGL. V0.0.6 đã link hai BSP. Nguồn đã rà chưa cung cấp hồ sơ boot custom độc lập nhận dạng đủ chip 523, revision board, image và log boot có thể nối với M2351W1. [Ví dụ trên 523-HDK](https://docs.sifli.com/projects/sdk/latest/en/sf32lb52x/example/multimedia/lvgl/lvgl_v8_media/README.html) · [Build V0.0.6](EMBEDDED_BUILD.md#f41--port-tham-chiếu-sf32lb523-v006).
- **Thiết bị khác cùng họ.** WristFlow có ảnh chạy trên board 52-ULP do tác giả cung cấp. Pebble Time 2 có quy trình custom firmware chính thức và một báo cáo sideload trên máy vật lý từ cộng đồng. Đó là các nền và căn cứ ủy quyền khác. Helios nêu mục tiêu devboard 52, thiếu liên hệ với PCB Xiaomi. [WristFlow](https://github.com/e-n-ye/wristflow) · [PebbleOS](https://developer.repebble.com/pebbleos/) · [Báo cáo sideload](https://forum.repebble.com/t/firmware-sideloading-on-pt2-and-slots/1165) · [Helios](https://github.com/fbiego/helios-sf32).
- **M2351W1.** WatchU OS HEAD vẫn ở `7eee280`, không thấy tag hoặc bản phát hành. Hồ sơ F0 kiểm tra luồng gửi watchface và thiết kế dựa trên 2.2.110. ProbeWatch HEAD vẫn ở `c798cd0` và có bằng chứng kênh OTA trên 2.2.111. Byterialab ghi nhận đọc hai NOR và khởi động với nội dung gốc. Chưa tìm thấy log/video nhận dạng exact model, revision, firmware nền và custom image thực sự khởi động hay phép phục hồi stock từ trạng thái không boot. [WatchU Releases](https://github.com/triwahyu45/RE_Redmi-Watch-5-Active/releases) · [Phân tích F0](FIRMWARE_ANALYSIS.md) · [ProbeWatch](https://cperales.github.io/probewatch/firmware-flashing/) · [Byterialab](https://blog.byterialab.com/reversing-the-xiaomi-redmi-watch-through-crafted-watchfaces/#0x02-hardware).

## Đối chiếu offline metadata OTA 2.2.111

Đối chiếu các trường metadata công khai, không lấy bản firmware, chạy bộ trích xuất hay kiểm tra chữ ký độc lập. XM Firmware Updater liệt kê bản **Global `n65agl`**, ngày **28/10/2026**, kích thước làm tròn **3 MB**. MD5 công bố khớp với MD5 ProbeWatch ghi nhận là `3b86d2fa0b2572e42bd09b4bfd2da6eb`. Đây là nhận dạng bản tải, chưa xác định vùng trên máy người dùng hoặc quyền nạp. [Danh mục gói](https://xmfirmwareupdater.com/wearables/redmi-watch-5-active/n65agl/2.2.111/) · [Phân tích tĩnh ProbeWatch](https://cperales.github.io/probewatch/firmware/#the-package-is-two-images).

| Thành phần theo nguồn | Dung lượng | Phạm vi có thể kết luận |
|---|---:|---|
| Header | 168 B | Metadata container OTA |
| `image0` | 190.232 B | Executable ánh xạ SRAM, có cụm DFU/RT-Thread theo ProbeWatch |
| `image1` | 3.261.639 B dạng lưu, 5.578.752 B sau giải nén | Payload nén có executable và dấu vết Bluetooth theo nguồn. Việc gán vai trò hai lõi dựa trên phân tích tĩnh, chưa có manifest Xiaomi phân giải phạm vi từng lõi và partition |
| Tổng container | **3.452.039 B** | Cộng đúng ba phần ở dạng lưu. Kích thước giải nén của image1 trùng con số backup app/tài nguyên Byterialab báo cáo trên mẫu không rõ firmware. Khớp độ dài chưa chứng minh đồng nhất byte hoặc layout |

Còn thiếu manifest có quyền xác thực nối từng payload với revision và partition, phạm vi boot chain/flash table, vùng rescue hoặc backup, dữ liệu hiệu chuẩn và cấu hình riêng, các miền bảo vệ hoặc trạng thái chỉ có trên thiết bị. Metadata OTA không cho biết các vùng đó được tái tạo hay giữ lại khi cứu máy. SiFli mô tả chức năng bảo mật ở cấp silicon, còn hiệu lực trên máy 2.2.111 cần xác nhận từ Xiaomi. [Nguồn về xác thực OTA](https://cperales.github.io/probewatch/firmware/#update-verification) · [Backup theo báo cáo Byterialab](https://blog.byterialab.com/reversing-the-xiaomi-redmi-watch-through-crafted-watchfaces/#0x03-external-flash-analysis).

## Phép kiểm tra tiếp theo

**Ưu tiên đối chiếu bằng văn bản với Xiaomi và OpenSiFli.** Chi phí dự kiến **0 đồng**, không cần kit hay dụng cụ. Sau khi người dùng duyệt, gửi bản nháp và đối chiếu phản hồi theo ba câu hỏi quyết định.

| Điều kiện | GO / NO-GO |
|---|---|
| Nhận dạng | GO rà soát thiết kế khi có revision hoặc BOM, package và vùng được xác nhận từ nguồn đủ thẩm quyền. Thiếu bất kỳ mục nào thì giữ NO-GO phần cứng. |
| Triển khai | GO trình duyệt một thử nghiệm riêng khi nhà sản xuất xác nhận đường được hỗ trợ nhận custom image đúng PCB/vùng, cùng yêu cầu xác thực và BSP. Công cụ chung hoặc clip khởi động trên board khác chưa đạt tiêu chí. |
| Phục hồi | GO trình duyệt chỉ khi có stock image được hỗ trợ, miền dữ liệu cần giữ đã biết và có bằng chứng quay lại stock từ trạng thái không boot trên cấu hình tương ứng. Giữ NO-GO nếu chỉ có OTA đang hoạt động, factory reset, hoặc phương án thay cả board. |

Nếu phản hồi không cung cấp BSP, đường triển khai hợp lệ hoặc bằng chứng cứu hộ, **tạm dừng nhánh triển khai M2351W1**. Chỉ mở lại khi có bằng chứng mới đủ thay đổi một cổng. Việc lặp lại build simulator không giải quyết ba điều kiện này. [Bản nháp chưa gửi](VENDOR_QUESTIONS.md).
