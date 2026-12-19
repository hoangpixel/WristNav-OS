# M1 — Hello WristNav V0.0.1

Hello WristNav là ứng dụng Watch của Xiaomi Vela. Màn hình dọc 320 × 385 có mũi tên, khoảng cách và tên đường. Nút **Đổi chỉ dẫn mẫu** xoay vòng qua rẽ trái ở Nguyễn Huệ, rẽ phải ở Lê Lợi và đi thẳng trên Điện Biên Phủ. Dữ liệu nằm trong bộ nhớ của trang và bắt đầu lại ở Nguyễn Huệ khi khởi chạy phiên mới. Ngân sách thực tế **0 đồng**.

## Môi trường Windows và cách chạy

- AIoT-IDE Windows **1.7.0**, cài trong `%LOCALAPPDATA%\WristNav-Toolchains\AIoT-IDE`. Installer từ Xiaomi có SHA-256 trùng giá trị hãng công bố, `0f65d0982dd7bb42c29111f1263f3d1aed73b26995136d235368f5a3b10cbbd1`. PowerShell báo Authenticode `NotSigned`. [AIoT-IDE](https://iot.mi.com/vela/quickapp/en/guide/start/use-ide.html)
- Tạo khung Watch bằng `create-aiot@2.0.5`, template chính thức `vela-demo`, rồi thay trang mẫu và tài nguyên bằng Hello WristNav. Build thực tế dùng `aiot-toolkit@2.0.5`, Node.js **24.20.0**, npm **11.19.0** trên Windows x64. [Tạo dự án](https://iot.mi.com/vela/quickapp/en/tools/project/creat-project.html) · [AIoT-toolkit](https://iot.mi.com/vela/quickapp/en/tools/toolkit/start.html)

Tại thư mục gốc repo, chạy bằng PowerShell:

```powershell
Set-Location mini-app
npm.cmd ci
npm.cmd run build
```

Gói debug được tạo tại `mini-app/dist/com.hoangpixel.wristnav.hello.debug.0.0.1.rpk`. Để chạy thử, mở thư mục `mini-app` trong AIoT-IDE. Trong **Device Management**, cài image `vela-watch-4.0` và tạo thiết bị **Watch**, **Custom**, hình chữ nhật, rộng **320** và cao **385**. Dùng **Run** hoặc **Debug** và chọn đúng thiết bị ảo. Các ảnh MiWear ổn định được tài liệu liệt kê cho kích thước 466 × 466. [Quản lý emulator](https://iot.mi.com/vela/quickapp/en/tools/emulator/create-emulator.html) · [Kích thước tùy chỉnh](https://iot.mi.com/vela/quickapp/en/tools/debug/multi-screens.html)

Khi nghiệm thu, xác nhận màn hình ban đầu hiển thị trái / 120 m / Nguyễn Huệ. Chạm nút ba lần và đối chiếu phải / 350 m / Lê Lợi, thẳng / 800 m / Điện Biên Phủ, rồi quay về mẫu đầu. Thoát hẳn phiên ứng dụng và mở lại để xác nhận mẫu đầu. Kiểm tra dấu tiếng Việt, cạnh màn hình và nút trong khung 320 × 385.

## Kết quả kiểm thử

| Kiểm tra | Kết quả thực tế ngày 19/12/2026 |
|---|---|
| Build debug | `npm.cmd run build` thành công. RPK thu được nặng **14.377 byte**. |
| Khởi chạy | Emulator Windows từ Xiaomi, gói binary **0.1.0**, chạy ảnh `vela-watch-4.0` (ID `vela-pre-4.0`, bản **20250225**). Khung vật lý ảo đo từ ảnh chụp đúng **320 × 385 px**. Toolkit cài và khởi chạy RPK trên thiết bị ảo. |
| Chạm và hiển thị | Ba lần chạm nút qua đầu vào emulator cho đủ ba bộ mũi tên, khoảng cách và tên đường. Ảnh sau vòng lặp giống ảnh ban đầu. Cả ba tên tiếng Việt và chữ trên nút hiển thị đủ dấu, gọn trong khung. |
| Thoát và mở lại | Gọi `closeApp()` của toolkit trên ảnh dev, thao tác này khởi động lại emulator. Tiến trình cũ đã thoát, toolkit mở ứng dụng trong tiến trình mới và hiển thị lại Nguyễn Huệ / 120 m. Phím Escape không đóng ứng dụng trên ảnh dev này. |

![Hello WristNav mở trên emulator Vela, ảnh gốc 320 × 385](hello-wristnav-vela-320x385.png)

Lần khởi tạo SDK qua CLI báo lỗi giải nén ZIP. Để hoàn tất bài thử, tôi giải nén riêng archive `vela-pre-4.0` tải từ Xiaomi và khởi chạy bằng trình quản lý emulator của toolkit. Tất cả thao tác chạy gói diễn ra trên emulator Windows.

**GO cho nghiệm thu trong Xiaomi Vela simulator.** Draft PR M1 lấy nhánh M0 làm base để phần diff tập trung vào ứng dụng và tài liệu M1 trong khi PR #8 và #9 vẫn ở dạng draft. Baseline firmware độc lập V0.0.6 là `556ffb8`.

## RPK và bằng chứng QJS

| Hạng mục | Vela RPK build tại M1 | QJS trên M2351W1 V2.2.111 |
|---|---|---|
| Nhận dạng và điểm vào | `manifest.json` và `manifest-watch.json` khai báo gói Watch. `router.entry` trỏ đến `pages/index`. RPK có `app.js`, `pages/index/index.js` và ba PNG. | `user_app_list` có các trường được báo cáo `id`, `name`, `icon`, `entry`. M0 xếp đây là dấu vết tĩnh về danh mục launcher. |
| Định dạng và cài đặt | RPK debug đọc được dưới dạng ZIP và chứa `META-INF/CERT`. Toolchain đóng gói cho Vela. | Chưa có đặc tả công khai cho gói, schema, hợp đồng entry, cài/gỡ hoặc chữ ký của ứng dụng bên thứ ba trên phiên bản này. |
| Khả năng tương thích | Bằng chứng build và kiểm tra cấu trúc gói. | Chưa có bằng chứng firmware đích hỗ trợ RPK hoặc có ánh xạ tương đương giữa hai manifest. |

[Manifest Xiaomi Vela](https://iot.mi.com/vela/quickapp/en/guide/framework/manifest.html) · [Báo cáo M0](STOCK_MINI_APP_FEASIBILITY.md) · [ProbeWatch #20](https://github.com/cperales/probewatch/issues/20) · [ProbeWatch #21](https://github.com/cperales/probewatch/issues/21)

**NO-GO trên thiết bị thật.** Cần Xiaomi xác nhận đúng model, firmware, thị trường và kênh cài/gỡ được hỗ trợ, sau đó trình duyệt bài thử riêng. [Bản nháp câu hỏi cho Xiaomi, chưa gửi](VENDOR_QUESTIONS.md#xiaomi-vela--ứng-dụng-bên-thứ-ba-trên-redmi-watch-5-active)
