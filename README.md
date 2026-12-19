# WristNav OS

[![WristNav CI](https://github.com/hoangpixel/WristNav-OS/actions/workflows/ci.yml/badge.svg?branch=main)](https://github.com/hoangpixel/WristNav-OS/actions/workflows/ci.yml)
**Bản tham chiếu V0.0.6** · [WristNav iOS](https://github.com/hoangpixel/WristNav) · [Lộ trình](docs/ROADMAP.md) · [Kiểm thử CI](docs/CI_SETUP.md)

WristNav OS nghiên cứu cách hiển thị hướng rẽ, khoảng cách, tên đường, ETA và sơ đồ tuyến từ iPhone trên Redmi Watch 5 Active. Bạn có thể thử giao diện 320 × 385 bằng dữ liệu mô phỏng ngay trên máy tính. Mục tiêu trên đồng hồ là giữ nguyên HyperOS, ứng dụng gốc và kết nối Mi Fitness.

**Chưa hỗ trợ cài đặt trên đồng hồ thật.** Badge hiển thị trạng thái [WristNav CI](https://github.com/hoangpixel/WristNav-OS/actions/workflows/ci.yml) trên `main`. CI kiểm tra phần mềm trên máy tính. Khả năng chạy trên đồng hồ và phục hồi an toàn cần bằng chứng riêng.

## Bắt đầu trên máy tính

1. Mở [simulator/index.html](simulator/index.html) trong Edge hoặc Chrome sau khi tải mã nguồn. Không cần máy chủ hoặc kết nối thiết bị.
2. Chọn kịch bản dẫn đường, đổi chế độ Sáng/Tối/Tự động hoặc thử mất GPS và mất kết nối.
3. Mở [tests/simulator.html](tests/simulator.html) để xem từng kết quả kiểm thử.

Để build lõi từ thư mục gốc, dùng trình biên dịch C++17, CMake 3.16+, Ninja và Node.js 24.20.0 cho bài đối chiếu JavaScript. Windows có [hướng dẫn MSYS2 UCRT64](#kiểm-thử-cục-bộ).

```sh
cmake -S . -B build/ci0 -G Ninja -DCMAKE_BUILD_TYPE=Release -DBUILD_TESTING=ON -DWRISTNAV_BUILD_NATIVE_SIM=OFF
cmake --build build/ci0 --parallel 2
cmake -E chdir build/ci0 ctest --output-on-failure
```

Kiểm tra rằng CTest liệt kê cả `navigation_cpp` và `navigation_js_reference`. Khi thiếu Node, CMake cục bộ bỏ qua bài JavaScript. CI yêu cầu cả hai.

## Kiểm thử tự động

WristNav CI chạy khi có push vào `main` hoặc PR hướng vào `main` được mở, mở lại, đổi đích sang `main` hay cập nhật mã. Vẫn có thể chạy thủ công. Job Ubuntu kiểm tra Markdown, liên kết nội bộ, C++17, đối chiếu JavaScript và simulator trên Chrome. CI trên main yêu cầu mặt [DEMO W0.1](watchface/demo.html) đạt kiểm tra RGB565. [Widget W0.2](watchface/widgets.html) dùng pin mô phỏng và có [17 kiểm thử Edge riêng](docs/DYNAMIC_WIDGET_RESEARCH.md). [Phạm vi, lệnh kiểm thử và quy trình CI3](docs/CI_SETUP.md).

## Kiến trúc và phạm vi hỗ trợ

| Thành phần | Vai trò và mức kiểm chứng |
|---|---|
| [Navigation Core V0.0.3](navigation/navigation_core.hpp) | C++17 xử lý gói dẫn đường, trạng thái kết nối, hạn dùng và snapshot. C++ và JS đọc chung [kịch bản kiểm thử](tests/navigation/cases.tsv). |
| [Web V0.0.2.1](simulator/) | Mock Transport cấp gói tổng hợp cho state JavaScript và renderer trình duyệt. Chạy độc lập với C++. |
| [Native V0.0.3.2](native/) | Core C++ → Map Projection và Watch Renderer LVGL → SDL trên Windows. Có Standard và Map Focus. |
| [RT-Thread tham chiếu](docs/EMBEDDED_BUILD.md) | Dùng lại Core và renderer với backend mô phỏng ngoại vi. Tách biệt với bản build CI. |
| [Hello WristNav V0.0.1](docs/HELLO_WRISTNAV_VELA.md) | Ứng dụng thử nghiệm riêng trên Xiaomi Vela simulator. |

| Nền tảng | Trạng thái | Giới hạn |
|---|---|---|
| Máy tính | Có thể thử offline | Chỉ dùng dữ liệu giả lập |
| SiFli 551-HDK | Đã liên kết V0.0.5 | Chưa kiểm thử trên board |
| SF32LB523, `eh-lb523_hcpu` và `eh-lb523_dual_hcpu` | Đã liên kết V0.0.6 | BSP tham chiếu, chưa chạy trên phần cứng |
| Redmi Watch 5 Active M2351W1, HyperOS V2.2.111 | **NO-GO** | Chưa xác minh kênh nhận dữ liệu iPhone, cài đặt hoặc phục hồi phần mềm an toàn. [W0.4 tạm dừng](docs/GEN2_COMPILER_VALIDATION.md), chưa chạy Gen2 hoặc tạo gói động V0.0.3. |

## Hồ sơ build tham chiếu

### F3.4 — Ứng dụng tham chiếu RT-Thread

Ứng dụng cho **551-HDK `eh-lb551_hcpu`** liên kết Navigation Core C++17, Map Projection và Watch Renderer với LVGL **9.4.0** của SiFli SDK **v2.5.2**. Khung 320 × 385 dùng chung với simulator Windows. Ứng dụng chạy kịch bản tổng hợp bằng backend mock và dùng bộ đệm RGB565 40 dòng. [Cách build, số liệu và giới hạn F3.4](docs/EMBEDDED_BUILD.md#f34--ứng-dụng-rt-thread-tham-chiếu-v005).

**GO cho build offline trên kit tham chiếu. NO-GO cho M2351W1.** Chưa có số liệu chạy trên phần cứng. Chi phí **0 đồng**.

### F3.3 — Build tham chiếu trên ARM

Đã build ví dụ RT-Thread Hello World của SiFli SDK **v2.5.2** cho **551-HDK `eh-lb551_hcpu`** với GCC/G++ ARM **14.2.1**. Đã cross-compile Navigation Core C++17 và Map Projection thành object ARM. Lõi có **676 B** mã theo GNU size. `NavigationCore` và `Snapshot` đo được **192 B** và **164 B** trên ARM. Báo cáo ghi cách tái lập, ROM/RAM/stack của ví dụ, và giới hạn khi liên kết renderer. [Báo cáo build F3.3](docs/EMBEDDED_BUILD.md).

**GO cho kiểm thử build tham chiếu và tích hợp offline. NO-GO cho firmware M2351W1.** Cổng phần cứng còn thiếu BSP đúng board, bằng chứng custom boot và đường phục hồi stock. Chi phí F3.3 **0 đồng**. Simulator native bên dưới vẫn dùng V0.0.3.2.

## Chạy native simulator trên Windows

Native simulator dùng LVGL để dựng mặt đồng hồ 320 × 385 và SDL để mở cửa sổ Windows. Navigation Core C++17 xử lý dữ liệu dẫn đường. Watch Renderer nhận snapshot và dùng chung với bản ARM. Model mô phỏng cung cấp tuyến và giờ giả lập. [Navigation Core](navigation/navigation_core.hpp) · [Watch Renderer](native/watch_renderer.cpp) · [Lớp SDL](native/sdl_display.cpp) · [Model mô phỏng](native/model.cpp).

| Thành phần | Phiên bản và giấy phép |
|---|---|
| LVGL | **9.6.1**, bản vá ổn định của nhánh v9, giấy phép MIT. Build lấy archive theo commit cố định và kiểm tra SHA-256. [Bản phát hành](https://github.com/lvgl/lvgl/releases/tag/v9.6.1) · [Giấy phép](https://github.com/lvgl/lvgl/blob/v9.6.1/LICENCE.txt). |
| SDL | API **SDL2** qua `sdl2-compat 2.32.76` của MSYS2 UCRT64, backend **SDL 3.4.22**. Dùng giấy phép zlib. [SDL](https://www.libsdl.org/license.php) · [SDL2-compat](https://github.com/libsdl-org/sdl2-compat) · [Gói UCRT64](https://packages.msys2.org/packages/mingw-w64-ucrt-x86_64-sdl2-compat). |
| Font | **Noto Sans Regular và Bold**, SIL Open Font License 1.1. Font và giấy phép lấy từ commit cố định, kiểm tra SHA-256 và đặt cạnh executable. [Nguồn font và giấy phép](https://github.com/notofonts/noto-fonts/blob/c971829a87e7920f960e7277c3dafd9bedd3c601/LICENSE). |

F3.2 dùng upstream LVGL 9.6.1 trên Windows. F3.4 đã liên kết Watch Renderer với nhánh LVGL 9.4.0 của SDK trên target RT-Thread tham chiếu. BSP và khả năng chạy trên M2351W1 vẫn cần kiểm chứng riêng. [SiFli SDK v2.5.2](https://github.com/OpenSiFli/SiFli-SDK/releases/tag/v2.5.2).

Trong cửa sổ **MSYS2 UCRT64** đã cài ở F3.1, gói API SDL2 được cài từ kho chính thức bằng:

```bash
pacman -S --needed mingw-w64-ucrt-x86_64-SDL2
```

Chạy các lệnh sau trong PowerShell tại thư mục repo. CMake cần mạng ở lần cấu hình đầu tiên để tải LVGL và font. Executable chạy offline sau khi build. PATH chỉ được thêm tạm cho tiến trình hiện hành.

```powershell
$wristNavTools = Join-Path $env:LOCALAPPDATA 'WristNav-Toolchains\msys64\ucrt64\bin'
$wristNavOldPath = $env:Path
try {
    $env:Path = "$wristNavTools;$wristNavOldPath"
    cmake -S . -B build/native-ucrt64 -G Ninja -DCMAKE_BUILD_TYPE=Release `
      "-DCMAKE_CXX_COMPILER=$wristNavTools\g++.exe" "-DCMAKE_C_COMPILER=$wristNavTools\gcc.exe" `
      "-DCMAKE_PREFIX_PATH=$wristNavTools\.." -DWRISTNAV_BUILD_NATIVE_SIM=ON
    if ($LASTEXITCODE -ne 0) { throw 'CMake configure failed' }
    cmake --build build/native-ucrt64
    if ($LASTEXITCODE -ne 0) { throw 'CMake build failed' }
    ctest --test-dir build/native-ucrt64 --output-on-failure
    if ($LASTEXITCODE -ne 0) { throw 'CTest failed' }
    & .\build\native-ucrt64\native\wristnav_lvgl.exe
} finally {
    $env:Path = $wristNavOldPath
}
```

- Chọn một chỉ dẫn, **Tiến +5%** hoặc **Chạy tuyến** để cập nhật tiến độ. Điều khiển trạng thái hỗ trợ mất GPS, mất kết nối, tính lại tuyến, đến nơi và hết hạn. Khi chỉ dẫn còn hoạt động mà không nhận gói mới, nó tự hết hạn sau 15 giây.
- Chọn **Sáng**, **Tối** hoặc **Tự động**. Chế độ Tự động sáng từ 06:00 đến trước 18:00 theo giờ mô phỏng. **Đổi giờ ngày/đêm** chuyển giữa 12:00 và 22:00. Chạm ngoài sơ đồ, bấm nút cạnh hoặc nhấn **Space** để chuyển giữa mặt đồng hồ và mặt dẫn đường. **Thử rung** hoặc **V** bật phản hồi trực quan. **Esc** đóng cửa sổ.
- Chạm trực tiếp vào sơ đồ, bấm **Map Focus/Standard** hoặc nhấn **M** để đổi bố cục. **Standard** có sơ đồ 284 × 154 px, tên đường và tốc độ. **Map Focus** mở rộng sơ đồ lên 304 × 239 px, giữ hướng rẽ và khoảng cách phía trên, quãng đường còn lại và ETA phía dưới.
- **Heading Up** xoay sơ đồ theo tiếp tuyến của đường mô phỏng quanh vị trí hiện tại. **Dynamic Zoom** tăng dần mức phóng đại từ 0,90× khi cách ngã rẽ ít nhất 380 m lên 1,75× khi còn tối đa 60 m. Mũi tên chỉ vị trí hiện tại, phần đã đi màu xám và phần còn lại dùng xanh đậm hoặc mint theo theme. Các phép chiếu và cắt đoạn nằm trong [map_projection.cpp](native/map_projection.cpp).
- **Dừng xe** giữ nguyên vị trí, hiển thị tốc độ 0 và để trống ETA. **Đi tiếp** thoát trạng thái dừng. Đổi theme hoặc bố cục giữ nguyên tiến độ, timer và trạng thái dẫn đường. Cảnh báo ẩn sơ đồ và chỉ dẫn khi dữ liệu mất hiệu lực.
- `native_lvgl_simulator` trong CTest dùng SDL dummy để kiểm tra kích thước, thao tác con trỏ, Heading Up, Dynamic Zoom, vòng xuyến, dừng xe, reroute và hết hạn. Ảnh BMP của Standard, Map Focus và màn hình hết hạn nằm cạnh executable sau khi chạy test. Sơ đồ dùng tọa độ, hướng và tuyến tổng hợp. Simulator web mở theo hướng dẫn bên dưới.

**F3.2.1 trên Windows x64:** Build Release, 3/3 CTest và 14/14 bài simulator web qua Edge offline đạt. Khung dẫn đường, sơ đồ và hàng ETA đều nằm trong giới hạn 320 × 385 ở cả hai bố cục. Chi phí **0 đồng**.

**Số liệu tham chiếu F3.2 trên Windows x64:** Build Release và **3/3 CTest** đạt. Simulator web qua Edge offline đạt **14/14**. Tệp thực thi có **1.440.840 byte**, chưa tính DLL và font. Framebuffer cửa sổ 840 × 575 dùng **1.932.000 byte**. Trong bốn giây đầu của một lần chạy native với cửa sổ SDL mặc định và dẫn đường đang hiển thị, mức cao nhất lấy mẫu là **24.772.608 byte working set** và **12.353.536 byte bộ nhớ riêng**. Các số liệu này mô tả tiến trình desktop Windows. Chi phí F3.2 **0 đồng**.

## Mở simulator trên Windows

1. Mở thư mục `simulator` trong File Explorer rồi nhấp đúp [index.html](simulator/index.html). Dùng Edge, Chrome hoặc trình duyệt hiện đại khác. Trang chạy trực tiếp từ tệp cục bộ.
2. Chọn một trong năm chỉ dẫn. Kéo **Tiến độ tuyến**, bấm **Tiến +5%** hoặc **Chạy tuyến** để xem khoảng cách, ETA và sơ đồ thay đổi. Đoạn đã đi màu xám. Đoạn còn lại dùng xanh mint ở chế độ Tối và xanh đậm ở chế độ Sáng.
3. Chọn **Tính lại tuyến**, **Mất GPS**, **Mất kết nối**, **Đến nơi** hoặc **Chỉ dẫn hết hạn**. **Gửi ngay** cập nhật dữ liệu mô phỏng. **Gửi trễ 16 giây** thử một gói đến sau thời hạn 15 giây.
4. Chạm mặt kính hoặc bấm nút bên hông để chuyển giữa màn hình đồng hồ và dẫn đường. Các nút bên dưới đồng hồ mô phỏng cùng thao tác và có **Thử rung** để kiểm tra phản hồi trực quan.

## Chế độ Sáng, Tối và Tự động

Trong **Điều khiển mô phỏng → Giao diện đồng hồ**, chọn **Sáng** để dùng nền trắng, chữ đậm và chỉ dẫn xanh đậm, hoặc **Tối** để dùng nền tối và chỉ dẫn xanh mint. Bảng điều khiển giữ giao diện tối.

**Tự động** dùng **Giờ mô phỏng**. Chế độ Sáng có hiệu lực từ 06:00 đến trước 18:00. Nhập 12:00 hoặc 22:00 để thử nhanh ngày hoặc đêm. Giờ nhập cũng cập nhật mặt đồng hồ và ETA đang hiển thị. Đồng hồ bắt đầu từ giờ Windows mỗi lần mở trang, rồi tiếp tục chạy từ giờ đã nhập. Cơ chế tự động dùng mốc giờ, không cần cảm biến ánh sáng.

Tùy chọn Sáng, Tối hoặc Tự động được lưu bằng localStorage khi trình duyệt cho phép. Nếu bị chặn, lựa chọn có hiệu lực trong phiên hiện tại. Lần mở mới mặc định dùng Tối khi không có tùy chọn đã lưu. Việc đổi chế độ chỉ cập nhật mặt đồng hồ và canvas, giữ nguyên tiến độ, timer dẫn đường, kết nối và gói đang chờ.

Mở [trang kiểm thử HTML](tests/simulator.html) theo cách tương tự để chạy các bài kiểm thử logic ngay trong trình duyệt. Cả hai trang dùng HTML, CSS và JavaScript thuần, chạy offline và chỉ cần trình duyệt.

F2.1 đạt 14/14 bài kiểm thử logic. Trên Edge với mạng tắt, hai chế độ đều giữ khung 320 × 385, hiển thị tên đường dài trong hai dòng và giữ trạng thái khi đổi giao diện giữa lúc chạy tuyến, tính lại tuyến, mất kết nối, mất GPS hoặc hết hạn chỉ dẫn. Mức tương phản thấp nhất đo được cho chữ trên màn hình dẫn đường là khoảng 8,84:1 ở chế độ Sáng và 7,25:1 ở chế độ Tối. Kết quả đo áp dụng cho CSS trong trình duyệt. Độ đọc ngoài trời trên đồng hồ thật chưa được kiểm chứng.

## Kiến trúc simulator

| Tệp | Vai trò |
|---|---|
| [scenarios.js](simulator/scenarios.js) | Tuyến và dữ liệu chỉ dẫn tổng hợp. |
| [navigation-state.js](simulator/navigation-state.js) | Trạng thái cập nhật, thứ tự gói, hết hạn, tiến độ, khoảng cách và ETA. Logic nhận thời gian đơn điệu và dùng mét, giây, km/h để có thể chuyển sang C/C++ sau này. |
| [mock-transport.js](simulator/mock-transport.js) | Sinh số thứ tự, đóng dấu thời điểm gửi và lập lịch chuyển gói mô phỏng. |
| [watch-theme.js](simulator/watch-theme.js) | Tùy chọn giao diện và đồng hồ mô phỏng dùng cho chế độ Tự động. |
| [renderer.js](simulator/renderer.js) | Hiển thị đồng hồ, chỉ dẫn, tuyến và cảnh báo. |
| [app.js](simulator/app.js) | Điều khiển UI, phát tuyến, tính lại tuyến và phản hồi thao tác mô phỏng. |

## Lõi dẫn đường C++17

[Navigation Core](navigation/navigation_core.hpp) nhận gói đã giải mã, trạng thái kết nối và thời gian đơn điệu theo mili giây do bên gọi cung cấp. Lõi trả về snapshot do chính giá trị đó sở hữu, gồm trạng thái và thông tin dẫn đường còn hiệu lực. Mặt đồng hồ trong trình duyệt tiếp tục dùng simulator V0.0.2.1.

| Hạng mục | Quy ước F3.1 |
|---|---|
| Tiến độ và khoảng cách | Tiến độ và mốc rẽ dùng phần nghìn từ 0 đến 1000. Tổng chiều dài đầu vào theo mét, tối đa 1.000.000 m. Khoảng cách đầu ra theo milimét. Khi qua mốc rẽ, chỉ dẫn chuyển sang đi thẳng như simulator. |
| Tốc độ và ETA | Tốc độ nguyên từ 0 đến 400 km/h. ETA là thời lượng còn lại tính theo mili giây và làm tròn đến mili giây gần nhất. Khi tốc độ bằng 0, ETA để trống. |
| Tên đường | Chấp nhận UTF-8 hợp lệ dài từ 1 đến 128 byte, lưu trong mảng cố định. Lõi từ chối chuỗi lỗi và tên quá dài. Snapshot giữ bản sao tên đường. |
| TTL và thứ tự gói | Gói hết hiệu lực ở mốc 15.000 ms tính từ lúc tạo. Lõi loại gói từ tương lai, quá hạn, trùng hoặc sai thứ tự, và gói mang revision tuyến cũ. Tính lại tuyến bắt đầu với revision cao hơn. |
| Kết nối | Mất kết nối xóa chỉ dẫn hiện hành. Kết nối trở lại chờ gói mới và vẫn giữ mốc sequence/revision đã nhận. Bộ chuyển tiếp chịu trách nhiệm bỏ gói đang chờ khi ngắt kết nối, như Mock Transport của simulator. Bộ đếm của một phiên phải tăng mà không quay vòng. |
| Bộ nhớ | Mỗi đối tượng lõi có ngân sách tối đa 256 byte, mỗi snapshot tối đa 192 byte. Khai báo kiểm tra khi biên dịch áp dụng hai giới hạn này. Lõi và snapshot dùng vùng lưu trữ cố định, không dùng heap. |

Simulator JavaScript và lõi C++ nhận thời gian từ bên gọi, cùng dùng hạn 15 giây, sequence tăng dần và công thức khoảng cách theo tiến độ. C++ bổ sung kiểm tra kiểu/dữ liệu đầu vào và revision tuyến. Các tọa độ dùng vẽ sơ đồ, giao tiếp Bluetooth, timer của Mock Transport và giờ hệ thống nằm ngoài lõi. [Navigation State JavaScript](simulator/navigation-state.js) · [Mock Transport](simulator/mock-transport.js) · [Triển khai C++](navigation/navigation_core.cpp).

### Kiểm thử cục bộ

Môi trường kiểm thử Windows x64 dùng MSYS2 UCRT64 riêng tại `%LOCALAPPDATA%\WristNav-Toolchains\msys64`. Bản nền x64 ngày 16/12/2026 lấy từ kho phát hành chính thức, xác minh SHA-256 trước khi giải nén. Các gói UCRT64 đã xác minh gồm GCC/G++ **16.2.0 Rev7**, CMake **4.5.1**, Ninja **1.13.2**. Quá trình cài chạy bằng tài khoản Windows hiện tại. [MSYS2](https://www.msys2.org/) · [Bản phát hành 2026-12-16](https://github.com/msys2/msys2-installer/releases/tag/2026-12-16) · [CMake trong MSYS2](https://www.msys2.org/docs/cmake/).

Chạy từ thư mục repo trong PowerShell. Đoạn lệnh chỉ thêm UCRT64 vào đầu PATH trong tiến trình hiện tại khi build và kiểm thử, sau đó khôi phục PATH:

```powershell
$wristNavTools = Join-Path $env:LOCALAPPDATA 'WristNav-Toolchains\msys64\ucrt64\bin'
$wristNavOldPath = $env:Path
try {
    $env:Path = "$wristNavTools;$wristNavOldPath"
    cmake -S . -B build/navigation-ucrt64-release -G Ninja -DCMAKE_BUILD_TYPE=Release "-DCMAKE_CXX_COMPILER=$wristNavTools\g++.exe"
    if ($LASTEXITCODE -ne 0) { throw 'CMake configure failed' }
    cmake --build build/navigation-ucrt64-release
    if ($LASTEXITCODE -ne 0) { throw 'CMake build failed' }
    cmake -E chdir build/navigation-ucrt64-release ctest --output-on-failure --verbose
    if ($LASTEXITCODE -ne 0) { throw 'CTest failed' }
} finally {
    $env:Path = $wristNavOldPath
}
```


[Các kịch bản chung](tests/navigation/cases.tsv) được dùng bởi cả C++ và JavaScript. Chạy riêng phần tham chiếu của simulator bằng `node tests/navigation/compare-simulator.cjs`. CTest đăng ký phần JavaScript khi tìm thấy Node trên PATH. Trang simulator và [kiểm thử F2.1](tests/simulator.html) vẫn mở trực tiếp trong trình duyệt.

**Kết quả F3.1 trên Windows x64:** Build Debug và Release đều dùng `-std=c++17` và đạt 2/2 bài CTest mỗi cấu hình. C++ và JavaScript cùng đạt 36 phép kiểm tra qua 3 kịch bản chung. C++ đạt thêm 23 phép kiểm tra fixture riêng và các bài kiểm tra UTF-8, quyền sở hữu snapshot, dữ liệu không hợp lệ và biên đồng hồ. Cả hai cấu hình đo được `sizeof(NavigationCore) = 192` byte và `sizeof(Snapshot) = 164` byte, trong ngân sách 256 và 192 byte tương ứng. Edge trước đó đạt 14/14 bài simulator F2.1. Các kích thước là kết quả của toolchain Windows x64. Chi phí F3.1 **0 đồng**.

## Tài liệu

- [Phạm vi CI và cách kiểm tra cục bộ](docs/CI_SETUP.md)
- [Điều kiện triển khai](docs/FEASIBILITY.md) · [Phục hồi](docs/RECOVERY_PLAN.md)

- [Lộ trình và nghiệm thu](docs/ROADMAP.md)
- [Phần cứng](docs/HARDWARE.md)
- [Phân tích firmware](docs/FIRMWARE_ANALYSIS.md)
- [Bằng chứng và nguồn](research/EVIDENCE.md)
- [WristNav iOS](https://github.com/hoangpixel/WristNav)
