# W0.4 — Xác minh Gen2 và tài nguyên Tech HUD VI

19/12/2026 · Redmi Watch 5 Active M2351W1 · Global V2.2.111 · profile 3651 · Windows · 0 đồng

**Dừng trước biên dịch.** Xác định được chính xác tệp MiWatchCompiler 4.22.0.0. Chưa xác minh quyền sử dụng bản đóng gói lại dưới dạng công cụ dòng lệnh độc lập. Không chạy compiler, trình cài đặt, script upstream, emulator hay ADB. Không có binary mới để so sánh hoặc cài đặt. [W0.3](DYNAMIC_WATCHFACE_PACKAGE.md) tại aa5ec3e vẫn là mốc đối chiếu.

## 1. Nguồn và quyền sử dụng

| Đối chiếu | Kết quả kiểm tra tĩnh |
|---|---|
| [Tech HUD VI v1.1.5](https://github.com/khahdihdz/redmi-watch-5-active-tech-hud-vi/blob/45dd5e4a7bd95eee07433abdd465ddc877d4a5d3/docs/compiler-pin.json) | Chỉ định Mi Create tại 586a917dec69626447254adc965daabb97fb30dc, đường dẫn src/compiler/compile.exe. [BUILD-INFO của release](https://github.com/khahdihdz/redmi-watch-5-active-tech-hud-vi/releases/tag/v1.1.5) ghi cùng định danh. |
| [Commit Mi Create](https://github.com/ooflet/Mi-Create/commit/586a917dec69626447254adc965daabb97fb30dc) | Tác giả ghi cập nhật v4.22. Git blob tính lại từ dữ liệu thô là 3c015d01143f5c4b3d0ab207baf20684027ebf89, cũng có tại [d7aa9e6](https://github.com/ooflet/Mi-Create/tree/d7aa9e682d43a2454363dbaaba809125901f7b06/src/compiler). |
| [EasyFace Gen2 v4.22](https://github.com/m0tral/EasyFace/releases/tag/v4.22) | EasyFace_Gen2_CompilerV422.zip dài 15.920.060 byte, SHA-256 `cb75cd2afebd1a992b04e55f4e562cb6d8c753e166494f9f5125656f8730db1d` khớp digest GitHub. Đọc Compiler.exe trong ZIP bằng thư viện chuẩn, không giải nén ra đĩa. |
| Cả hai bản thực thi | Cùng 12.999.680 byte và SHA-256 `bf0f7230f4fd08ed45d9a9fd1b8359a679b04b87998825a259e0ef49ba239f30`, trùng Tech HUD. PE32, tài nguyên phiên bản trong .rsrc ghi m0tral, MiWatchCompiler, Compiler.exe, FileVersion và ProductVersion 4.22.0.0. Bảng chứng thư PE có địa chỉ và độ dài bằng 0. Hash chứng minh đồng nhất nội dung, chưa xác thực danh tính nhà phát hành bằng chữ ký. |

Để tái kiểm tra, đọc đúng hai nguồn chốt ở trên dưới dạng byte, so SHA-256 của ZIP trước, rồi của thành viên Compiler.exe và bản raw Mi Create. Đọc VS_VERSION_INFO trong vùng .rsrc của PE ngoài cùng. Tìm chuỗi đầu tiên trên cả tệp sẽ nhầm với phiên bản thư viện nhúng 7.1.0.0. Không dùng bản mới nhất thay v4.22.

[Mi Create tại đúng commit](https://github.com/ooflet/Mi-Create/blob/586a917dec69626447254adc965daabb97fb30dc/README.md#licensing) phân biệt GPLv3 của editor và compiler đóng của bên thứ ba. [EasyFace](https://github.com/m0tral/EasyFace/blob/b3255e12246181a6287329221f3bed51411d9ba8/README.md) hướng dẫn dùng trong editor cho Active/Lite. ZIP có sáu tệp, không thấy giấy phép riêng. Chưa tìm thấy điều khoản áp dụng cho việc chạy bản này độc lập trong WristNav. Đây là giới hạn bằng chứng, chưa kết luận tác giả cấm sử dụng. MIT của Tech HUD và [NothingRus V2](https://github.com/drhack999/redmi-watch-5-active-ai/tree/c77b4582fd1cee59d9542996f49c92d930e40f49/watchface) không xác lập quyền đó. NothingRus không chốt cùng hash. [ProbeWatch](https://github.com/cperales/probewatch/blob/e0f9ef229ca84c3db47eab9c61b09f046383c563/docs/watchface-installers.md) chỉ dùng làm đối chiếu phạm vi ảnh phẳng.

Không thấy WindowsSandbox.exe ở System32. Có Docker CLI, chưa xác minh khả năng cách ly ứng dụng Windows. Nếu quyền được xác nhận, cần môi trường Windows tạm thời không có mạng, Bluetooth, USB, ADB, thông tin đăng nhập hoặc quyền ghi vào repo. Chỉ đưa vào bản nguồn sạch, nhận lại kết quả để so với release. Không cài đặt môi trường trong W0.4.

## 2. Kết quả trên tài nguyên hợp lệ

Chỉ đọc ZIP nguồn và BIN đã phát hành của [Tech HUD VI v1.1.5](https://github.com/khahdihdz/redmi-watch-5-active-tech-hud-vi/releases/tag/v1.1.5), commit 45dd5e4. Xác nhận SHA-256 ZIP `d190d4f7850264ad213dcc5bf0c44b140a70246da363c3fdb5e7d803a40d2f84` và BIN `6499c8028245a4c6f0a5b2f352fabb14f639667a4587af0c587d67e94bfe135b`. Không lấy gói từng gây lỗi.

- Chạy lại hàm compare trong [bộ kiểm tra W0.3](../watchface/check_pairs.py) với XML, BIN và ảnh của Tech HUD. Đạt 31 khoảng liên tục, 13 vị trí, 12 liên kết, 52 PNG đối chiếu kích thước. Tổng 80.460 byte. Không chạy lại NothingRus.
- Kiểm tra bổ sung bằng Python trong bộ nhớ. Với mỗi PNG tham chiếu, ảnh nền thiết kế và preview trong src/watchface/images, kiểm tra chữ ký, CRC từng chunk, IEND, giải nén IDAT và đảo bộ lọc PNG từng dòng. Cả 54 ảnh là RGBA 8 bit không xen kẽ. Đếm các bộ bốn byte duy nhất sau giải mã.
- Ảnh assets/backgrounds/background.png có 2.114 màu. Bản images/background.png có 64 màu, 28.077 byte, SHA-256 `1e5e5fe7c29b70e3a60106d4880529dbf6af078b7d33f387e41160a0aa5b8271`. Preview của dự án có 82 màu, 22.669 byte. Cả ba đều 320 × 385. Không dùng ảnh minh họa lớn trong design làm đối chứng.
- Năm danh sách nhóm 3 có 7, 11, 11, 11, 11 ảnh. Với từng danh sách, đọc N tại +1 và N số u32 little-endian từ +12. Tổng lần lượt 10.184, 5.696, 5.640, 18.956, 7.856 byte, khớp số tại +8. Cộng 12 + 4N khớp kích thước từng mục. Chưa kiểm tra pixel trong từng khung của BIN.

### Phần cuối tệp chưa giải thích ở W0.3

| Khối quan sát | Offset | Độ dài | Kích thước tại +4 | Màu khớp PNG |
|---|---:|---:|---|---:|
| Nền nhóm 2 | 1.224 | 17.972 | 320 × 385 | 64/64 |
| Sau bảng và dữ liệu, ứng viên preview | 67.792 | 12.668 | 320 × 385 | 82/82 |

Offset tính từ đầu BIN. Đối chiếu hai khối theo cùng phép đo. Bốn byte đầu đều là `28 0c 00 00`. Số u32 little-endian tại +8 cộng 12 bằng độ dài khối. Tại +24 đều có `43 08 20 00`. Đọc số màu u16 big-endian tại +32 rồi so tập bộ bốn byte từ +36 sau khi đổi chỗ kênh đỏ và xanh lam với tập RGBA của từng PNG. Khớp trọn vẹn cả hai tập. Đây là bằng chứng mới cho giả thuyết preview, chưa xác minh thứ tự pixel, bộ giải nén trên đồng hồ hay toàn bộ ý nghĩa header. [Tài liệu codec tham khảo](https://github.com/small2cats/xiaomi-watchface-toolkit/blob/305ef1dee1a98cd84f2471b4b378aff318636d15/docs/FORMAT_SPEC.md) mô tả thiết bị và giới hạn kích thước khác. Không áp dụng giới hạn đó cho 3651.

## 3. Báo cáo reboot và giới hạn suy luận

Theo [nhật ký tác giả](https://github.com/khahdihdz/redmi-watch-5-active-tech-hud-vi/blob/45dd5e4a7bd95eee07433abdd465ddc877d4a5d3/docs/device-test.md) và [quy trình tạo ảnh](https://github.com/khahdihdz/redmi-watch-5-active-tech-hud-vi/blob/45dd5e4a7bd95eee07433abdd465ddc877d4a5d3/scripts/generate_assets.py) ở upstream, các kết quả dưới đây thuộc về cộng đồng.

| Cấu hình | Kết quả được báo cáo |
|---|---|
| diag-A / control, nền và preview cũ, vị trí mới | Chạy |
| diag-G, nền lượng tử lại 64 màu với dithering, preview cũ | Chạy |
| diag-H, cùng nền đó, preview tổng hợp mới | Chạy |
| 1.1.3, 1.1.4 và các đối chứng dùng nền không dithering được nêu trong nhật ký | Reboot khi chọn mặt |

Các đối chứng làm tăng khả năng vấn đề liên quan cách biểu diễn ảnh nền. Chưa tách riêng được ảnh hưởng của lượng tử hóa, dithering và dòng nén. [Mi Create #140](https://github.com/ooflet/Mi-Create/issues/140#issuecomment-6240001974) còn ghi nhận một thử nghiệm thay đồng thời cách mã hóa preview và chia ảnh cao thành dải trên mặt chỉ có nền. Không thể suy ra một thay đổi riêng lẻ đủ bảo đảm an toàn. Không thử lại các cấu hình đó. [Hồ sơ thiết bị](https://github.com/khahdihdz/redmi-watch-5-active-tech-hud-vi/blob/45dd5e4a7bd95eee07433abdd465ddc877d4a5d3/tests/device_verification.json) vẫn chưa xác nhận BIN release v1.1.5 và chưa ghi firmware. Không đánh đồng diag-H với đúng hash release.

## 4. Phục hồi qua phần mềm

- Nếu giao diện hoặc Mi Fitness còn hoạt động, [Xiaomi mô tả](https://www.mi.com/global/support/faq/details/KA-484706/) cách quản lý và xóa mặt cục bộ, mặt mặc định được giữ lại. Chưa xác nhận Mi Fitness liệt kê hoặc xóa được mặt cài ngoài. Đây là khả năng quản lý khi máy còn đáp ứng.
- [FAQ đúng dòng máy](https://www.mi.com/uk/support/faq/details/KA-483511/) nêu chức năng khởi động lại cưỡng bức. Chưa có bằng chứng thao tác này bỏ chọn mặt lỗi hoặc mở được chế độ an toàn trước khi render. Nếu lặp reboot và mất kết nối, chưa có đường phục hồi được xác minh đáp ứng ràng buộc. Reset có nguy cơ mất cấu hình và ghép nối, không được chọn. Không thử trên thiết bị.

## 5. Nháp bổ sung cho tác giả, chưa gửi

[Issue #1](https://github.com/khahdihdz/redmi-watch-5-active-tech-hud-vi/issues/1) đã hỏi các câu chung về WristNav. Tại lúc kiểm tra chưa có bình luận trả lời. Chỉ dùng nháp sau nếu người dùng duyệt.

> Chào bác, mình đã đối chiếu SHA-256 và thấy bản compiler trong Tech HUD VI trùng Compiler.exe của EasyFace v4.22. Bác có tài liệu hoặc xác nhận từ m0tral cho phép chạy riêng bằng dòng lệnh để biên dịch cá nhân offline không?
>
> Bác có thể cho biết model, vùng và phiên bản HyperOS khi thử diag-H, và liệu bản chạy được có cùng SHA-256 với BIN v1.1.5 bắt đầu bằng 6499c802 không? Nếu khác, bác có lưu hash và các bước xử lý sau biên dịch không?
>
> Trong những lần reboot đã xảy ra, máy tự quay về mặt mặc định hay vẫn chọn mặt cũ? Mi Fitness còn kết nối và cho gỡ mặt mà không mất ghép nối không? Mình chỉ xin thông tin đã ghi nhận, bác không cần thử lại hoặc cung cấp định danh máy. Cảm ơn bác!

## 6. Quyết định nghiệm thu

| Hạng mục | Quyết định | Điều kiện mở lại |
|---|---|---|
| Định danh compiler và đối chiếu tài nguyên tĩnh | GO, đã hoàn tất | Chỉ áp dụng cho các hash nêu trên |
| Chạy compiler và so bản tự build | NO-GO, chưa chạy | Có điều khoản hoặc xác nhận đúng phạm vi, môi trường cách ly đã kiểm chứng. Sau đó tái build mẫu trước và so hash, từng vùng dữ liệu và ảnh giải mã |
| WristNav V0.0.3 | NO-GO, chưa tạo | Giải thích khác biệt tái build và kiểm tra ảnh độc lập. Chỉ cần giờ, phút, thứ, ngày, tháng và pin bằng đồ họa gốc. Giây và năm không phải điều kiện |
| Thử trên đồng hồ | NO-GO | Cần đường triển khai và phục hồi qua phần mềm giữ nguyên Mi Fitness trên đúng firmware, cùng phê duyệt mới |

Ưu tiên chờ thông tin về quyền sử dụng và phục hồi. Dừng tại W0.4.
