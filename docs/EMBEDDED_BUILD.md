# F3.3 — Embedded Firmware Build Feasibility

**V0.0.4 · 18/12/2026 · Windows x64 · Chi phí 0 đồng**

**GO cho build tham chiếu 551-HDK và đánh giá các thành phần C++ trên ARM. NO-GO cho image triển khai trên Redmi Watch 5 Active M2351W1 / 2.2.111.** Nghiệm thu F3.3 gồm build thành công ví dụ upstream, kiểm tra ABI và kích thước object ARM, ghi chi phí tài nguyên và các điều kiện còn thiếu trước khi tích hợp phần cứng.

## SDK, toolchain và mục tiêu

- SiFli SDK **v2.5.2**, commit `c1c8333150fdf12307fb554be04503fd702d63ff`. Submodule SiFli-Bluetooth ở `9dac34e`, SiliconSchema ở `304658c`. Môi trường `default` được cài theo lock của SDK với uv **0.14.0**, Python **3.13.18**, SCons **4.10.1** và Conan **2.27.0**. SDK cài GCC/G++ **14.2.1** (`Arm GNU Toolchain 14.2.Rel1, Build arm-14.52`) từ archive Windows x64 của OpenSiFli đã pin SHA-256 trong manifest. SDK, công cụ, Python và cache nằm dưới `%LOCALAPPDATA%\WristNav-Toolchains`. PATH được export trong phiên làm việc. [SiFli SDK v2.5.2](https://github.com/OpenSiFli/SiFli-SDK/releases/tag/v2.5.2) · [Manifest công cụ](https://github.com/OpenSiFli/SiFli-SDK/blob/v2.5.2/tools/tools.json) · [Lock môi trường](https://github.com/OpenSiFli/SiFli-SDK/tree/v2.5.2/tools/locks/default) · [uv](https://github.com/astral-sh/uv/releases/tag/0.14.0).
- **551-HDK `EH-SS6600A8` / `eh-lb551_hcpu`** là mục tiêu tham chiếu của BSP SiFli. SF32LB55x có cấu hình nhiều lõi. Build này dùng HCPU và ARMv8-M Mainline/Thumb với DSP, FPv5-SP-D16, hard-float. BSP có cấu hình pin, bộ nhớ và ngoại vi riêng. Hồ sơ đồng hồ mới có báo cáo mẫu SF32LB551 từ bên thứ ba, còn biến thể chip, revision và layout bộ nhớ của M2351W1 2.2.111 chưa được xác nhận. [Danh sách board](https://docs.sifli.com/projects/sdk/v2.5.2/sf32lb52x/supported_boards/index.html) · [BSP eh-lb551](https://github.com/OpenSiFli/SiFli-SDK/tree/v2.5.2/customer/boards/eh-lb551) · [Datasheet SiFli](https://downloads.sifli.com/silicon/DS0001-SF32LB55x-Datasheet%20V1p6.pdf#page=8) · [Arm Cortex-M33 TRM](https://support.arm.com/documentation/100230/0100/Introduction/About-the-processor).
- Ví dụ **RT-Thread Hello World** dùng RT-Thread **3.1.3** theo header của SDK. Khi tích hợp, thread UI cần có stack riêng và dùng tick đơn điệu qua adapter. BSP cung cấp các đường khởi tạo phần cứng của kit. [Ví dụ upstream](https://github.com/OpenSiFli/SiFli-SDK/blob/v2.5.2/example/get-started/hello_world/rtt/README_EN.md) · [RT-Thread trong SDK](https://github.com/OpenSiFli/SiFli-SDK/blob/v2.5.2/rtos/rtthread/include/rtdef.h) · [Quản lý thread và stack](https://rt-thread.github.io/rt-thread/page_thread_management.html).

## Build và số đo ARM

Đã chạy `scons --board=eh-lb551_hcpu -j8` tại `example/get-started/hello_world/rtt/project` của bản SDK nguyên gốc. SCons trả mã 0 và tạo ELF, map và các đầu ra build của SDK. Linker phát cảnh báo về stub syscall của newlib-nano và entry mặc định của mục phụ `ftab`. Kiểm tra dừng ở đầu ra build, chưa có kết quả khởi động hoặc log nối tiếp từ kit.

| Hạng mục | Giá trị đo | Phạm vi |
|---|---:|---|
| Hello World Flash/ROM | **315.189 B** mục ROM theo báo cáo SDK | ROM layout của kit. `main.bin` **290.324 B** và `ftab.bin` **11.288 B** là kích thước hai tệp riêng. |
| Hello World mã và hằng | **185.912 B** mã `.text`, **109.429 B** `.rodata` | Phân loại theo SDK. GNU `size` dạng Berkeley nhóm section theo quy ước khác và báo `text=287620, data=2700, bss=27752`. |
| Hello World RAM | **29.840 B** vùng RAM, **6.588 B** vùng RET_RAM | Theo SDK. ELF có `.data` **2.604 B**, `.bss` **11.876 B**, vùng `.heap` **3.072 B** và `.stack` **8.192 B** đã giữ chỗ trong RAM. |
| Hello World stack thread | Main **2.048 B**, timer **1.024 B** | Cấu hình RT-Thread, đừng cộng trực tiếp vào tổng ở trên. Mức sử dụng khi chạy chưa đo. |
| Navigation Core C++17 | **676 B** `text`, **0 B** `data` và `bss` của object | GCC `-Os`, freestanding, cùng kiến trúc và ABI với HCPU. Kích thước Flash sau liên kết còn phụ thuộc helper phép chia 64 bit và hàm bộ nhớ. |
| `NavigationCore` / `Snapshot` | **192 B / 164 B** | Kích thước kiểu từ symbol của object đo riêng, nằm trong giới hạn **256 B / 192 B**. Một instance tĩnh sẽ tiêu thụ RAM theo kích thước của instance. |
| Stack Navigation Core | `set_connected` **8 B**, `receive` **24 B**, `snapshot` **24 B** | Stack frame riêng theo GCC `-fstack-usage`. Chưa tính caller, helper hay ngắt. |
| Map Projection | **2.222 B** `text`, **0 B** `data` và `bss`. Frame `project_route` **296 B** | Object ARM với chế độ thư viện chuẩn mặc định. Thử freestanding cho thấy GCC 14 không cung cấp `<cmath>` ở cấu hình đó. Object còn tham chiếu `hypot`, `lround` và helper số thực double. Tổng stack, Flash khi liên kết và thời gian vẽ chưa đo. |

## Ranh giới tái sử dụng

| Thành phần | Quyết định |
|---|---|
| Navigation Core | **GO cho lớp logic C++17**. API nhận thời gian đơn điệu từ bên gọi, dùng bộ nhớ cố định. Cần thử liên kết vào tiến trình RT-Thread với ABI, runtime và policy thread của mục tiêu. |
| Map Projection | **GO cho thử nghiệm liên kết và đo chi phí**. Phép chiếu có thể tái sử dụng riêng khỏi SDL. Cần so chi phí thư viện toán và double trên HCPU với giới hạn frame/stack. |
| LVGL Renderer | **GO ở mức thiết kế**. Có thể giữ view, bố cục 320 × 385, palette và đường tuyến. Cần tách vùng watch khỏi bảng điều khiển desktop, chốt API của nhánh LVGL trong SDK, font tiếng Việt, bộ đệm và lịch vẽ. Không có kết quả build renderer ARM ở phase này. [Ghi chú LVGL của SiFli](https://github.com/OpenSiFli/SiFli-SDK/releases/tag/v2.5.2) · [Ví dụ LVGL v9 của SiFli](https://docs.sifli.com/projects/sdk/latest/en/sf32lb52x/example/multimedia/lvgl/lvgl_v9_examples/README.html). |
| SDL/Windows và phần cứng | Backend SDL, đọc sự kiện, tải TTF từ thư mục executable và đồng hồ desktop vẫn trong simulator. Adapter mục tiêu cần cung cấp flush màn hình, input, rung, tick, queue dữ liệu và font phù hợp. Một framebuffer RGB565 320 × 385 cần **246.400 B** theo tính toán. Một buffer 40 dòng cần **25.600 B**. Đây là dự toán thiết kế, chưa đo trên kit. |

Trong mã hiện có, `navigation/` và `native/map_projection.cpp` có thể đi vào target ARM độc lập. `native/renderer.cpp` nhận font và callback từ bên ngoài, dùng LVGL và vẫn dựng cả khung điều khiển desktop. `native/main.cpp` và `native/sdl_display.cpp` giữ SDL, đồng hồ, I/O font và ảnh kiểm thử. Phép thử ARM chỉ lấy hai translation unit logic và projection, nên dựng được mà không liên kết SDL, LVGL hay driver. Việc tách watch view thành target LVGL dùng chung thuộc lần tích hợp offline kế tiếp.

## Blocker M2351W1

Cần xác minh đúng revision bo mạch, mã chip/package và vùng máy; pinmux, driver LCD/đèn nền, trình tự cấp nguồn và bus; bộ điều khiển cảm ứng, IRQ và tọa độ; mã flash, phân vùng ứng dụng/dữ liệu, hiệu chuẩn, LCPU/radio và cơ chế ghép nối; nguồn, IC sạc, giới hạn pin/nhiệt, rung và chế độ ngủ/thức. Cổng triển khai còn cần đường nạp được hỗ trợ, bằng chứng boot đúng cấu hình và khôi phục stock. [Hồ sơ phần cứng](HARDWARE.md) · [Cổng phục hồi](RECOVERY_PLAN.md).

## Tái lập phép thử offline

Trong PowerShell, sau khi tải và cài toolchain bằng [hướng dẫn SiFli](https://docs.sifli.com/projects/sdk/v2.5.2/sf32lb52x/quickstart/get-started.html), export SDK trong phiên hiện tại. Ví dụ dùng các đường dẫn đã cài ở F3.3:

```powershell
$root = Join-Path $env:LOCALAPPDATA 'WristNav-Toolchains'
$sdk = Join-Path $root 'sifli-sdk-v2.5.2'
$env:SIFLI_SDK_TOOLS_PATH = Join-Path $root 'sifli-sdk-tools-v2.5.2'
$env:UV_CACHE_DIR = Join-Path $root 'sifli-uv-cache'
$env:UV_PYTHON_INSTALL_DIR = Join-Path $root 'sifli-python'
$env:UV_OFFLINE = '1'
$env:Path = "$(Join-Path $root 'sifli-uv-0.14.0');$env:Path"
& (Join-Path $sdk 'export.ps1')
Push-Location (Join-Path $sdk 'example/get-started/hello_world/rtt/project')
try {
    scons --board=eh-lb551_hcpu -j8
    if ($LASTEXITCODE) { throw 'SiFli build failed' }
} finally {
    Pop-Location
}
$arm = (Get-Command arm-none-eabi-g++.exe).Source
.\tools\build-arm-probe.ps1 -ArmBin (Split-Path $arm)
```

Script probe tạo object và báo cáo stack trong `build/f33-arm`. Không có bước chạy mã ARM.

## F3.4 — Ứng dụng RT-Thread tham chiếu V0.0.5

**GO cho build tích hợp offline trên `eh-lb551_hcpu`. NO-GO cho thử phần cứng trong phase này và cho firmware M2351W1. Chi phí 0 đồng.** Tiêu chí nghiệm thu gồm ELF liên kết đủ Core, phép chiếu, Watch Renderer và LVGL, có số liệu map, và kiểm thử mock cùng các simulator.

### Thành phần và backend

- Build bằng SiFli SDK **v2.5.2** và ARM GCC/G++ **14.2.1** giữ từ F3.3. Header `external/lvgl_v9/lv_version.h` của tag xác định bản SiFli **9.4.0**. Windows giữ LVGL **9.6.1**. Watch Renderer dùng API v9 chung. Hàm bật/tắt cờ đối tượng dùng API theo phiên bản. Project SCons và cấu hình Kconfig nằm trong repo WristNav OS. Checkout upstream giữ nguyên. [Phiên bản LVGL tại tag v2.5.2](https://github.com/OpenSiFli/SiFli-SDK/blob/v2.5.2/external/lvgl_v9/lv_version.h) · [Giấy phép LVGL](https://github.com/OpenSiFli/SiFli-SDK/blob/v2.5.2/external/lvgl_v9/LICENCE.txt).
- `native/watch_renderer.cpp` dựng khung 320 × 385 dùng chung, gồm Sáng/Tối/Tự động, Standard, Map Focus, Heading Up và Dynamic Zoom. `native/renderer.cpp` dựng khung và bảng điều khiển desktop. Backend SDL và I/O font Windows vẫn thuộc simulator native.
- `embedded/watch_app.cpp` dùng Navigation Core và Map Projection qua model tổng hợp. `Ports` cung cấp flush RGB565 đồng bộ theo vùng và stride, mẫu cảm ứng, cạnh nút, trạng thái rung và thời gian đơn điệu. `reference.cpp` mở rộng bộ đếm tick RT-Thread qua điểm quay vòng. Flush chỉ đếm pixel, cảm ứng ở trạng thái thả, nút không phát sinh sự kiện và rung lưu cờ logic. Kịch bản định thời chạy mất GPS, mất kết nối và phục hồi, tính lại tuyến, đến nơi, chờ quá TTL, rồi lặp lại. Cùng lớp ứng dụng chạy kiểm thử với port mock có phát sinh cảm ứng, nút và rung trên Windows.
- Font bitmap tạo offline từ Noto Sans Regular/Bold đã kiểm tra SHA-256. Ba cỡ 13/17/23 px chứa chữ tiếng Việt dựng sẵn và dấu kết hợp cần thiết. Cỡ 43 px dành riêng cho giờ và khoảng cách. Dùng 2 bpp, không dùng TTF parser hoặc hệ thống tệp lúc chạy. Kiểm thử host dùng chính bitmap đã đưa vào ARM và kiểm tra U+1EA0–U+1EF9 cùng các ký tự và dấu tiếng Việt mở rộng. Đầu vào demo dùng chữ dựng sẵn. Chưa đánh giá chất lượng xếp dấu cho văn bản NFD trên màn hình vật lý. [Noto Sans và SIL OFL 1.1](https://github.com/notofonts/noto-fonts/blob/c971829a87e7920f960e7277c3dafd9bedd3c601/LICENSE) · [Trình tạo bitmap LVGL 1.5.3](https://github.com/lvgl/lv_font_conv/tree/899ea1128d2e82bb015a319c8a7d18a82359ab3a).

### Bộ đệm RGB565

Mỗi dòng đủ chiều rộng cần 640 B, chưa tính yêu cầu địa chỉ hoặc stride riêng của driver trong tương lai. Số lượt flush cho một lần vẽ lại toàn màn là ước lượng theo dải đủ chiều rộng. LVGL cũng có thể cập nhật vùng nhỏ hơn. [API display trong SDK v2.5.2](https://github.com/OpenSiFli/SiFli-SDK/blob/v2.5.2/external/lvgl_v9/src/display/lv_display.h).

| Phương án | Bộ đệm pixel ước lượng | Dải cho toàn màn | Điều kiện |
|---|---:|---:|---|
| 1 × 20 dòng | 12.800 B | 20 | Ít RAM hơn, tăng số lần flush. |
| **1 × 40 dòng** | **25.600 B** | **10** | Cấu hình mặc định. Phù hợp hợp đồng flush đồng bộ của mock. |
| 1 × 80 dòng | 51.200 B | 5 | Giảm số lần flush khi vẽ toàn màn. |
| 2 × 40 dòng | 51.200 B | 10 | Chỉ có lợi về chồng lấp vẽ và truyền khi backend báo hoàn thành bất đồng bộ. |
| 1 × 385 dòng | 246.400 B | 1 | Chi phí RAM của một framebuffer đầy đủ. |

### ELF và tài nguyên đã đo

SCons trả mã 0. ELF ARM EABI5 hard-float có đầy đủ symbol của ứng dụng, C++17 Core, phép chiếu và LVGL. Linker phát cảnh báo một segment LOAD có quyền RWX theo linker script SDK. GCC cảnh báo khả năng dereference null trong `lv_obj_swap` upstream. Cấu hình SiFli vẫn liên kết EPIC của kit. Thử tắt driver EPIC khiến liên kết thiếu `drv_gpu_*` và `drv_epic_*` vì cấu hình LVGL upstream bật EPIC, nên cấu hình cuối giữ driver BSP này. [Cấu hình LVGL của SiFli](https://github.com/OpenSiFli/SiFli-SDK/blob/v2.5.2/middleware/lvgl/lv_conf_sifli.h).

| Hạng mục | Giá trị đo lúc build |
|---|---:|
| ROM và ROM_EX theo SDK | **559.674 / 983.040 B** ROM và **9.072 / 16.512 B** ROM_EX. ROM gồm **380.200 B** mã và **160.794 B** hằng theo phân loại SDK. |
| RAM và RET_RAM theo SDK | **92.368 / 1.031.040 B** RAM và **5.356 / 65.536 B** RET_RAM. Trong ELF, `.data` **2.684 B**, `.bss` **77.396 B**, và heap linker **3.072 B**. |
| Bộ đệm và pool | **25.600 B** partial RGB565, **40.960 B** pool LVGL cố định. Cả hai nằm trong `.bss`. Chọn `LCD_FB_USING_NONE` loại **247.296 B** framebuffer SDK mặc định khỏi PSRAM trong phép so sánh map. Hai section PSRAM của cấu hình cuối có kích thước **0 B**. |
| Stack | ELF dành **8.192 B** cho vùng startup. RT-Thread cấu hình **8.192 B** cho main và **1.024 B** cho timer. GCC báo frame riêng của `main` **888 B**, `WatchApp::step` **240 B**, `WatchRenderer::render` **112 B**, `draw_route` **280 B** và `project_route` **296 B**. |
| Core, phép chiếu và renderer | Linker giữ **684 B** từ Core, **2.216 B** từ phép chiếu và **4.211 B** từ Watch Renderer trong section `.text` của ELF, gồm mã và hằng do linker gộp. |
| Font | **36.925 B** đóng góp vào `.text` của ELF cho bốn bitmap. Cỡ 13/17/23/43 px lần lượt **6.668 / 10.896 / 16.926 / 2.435 B**. |
| Thư viện toán | **1.632 B** từ `libm.a` trong `.text`, gồm `hypot`, `lround` và các hàm khác. **3.624 B** từ `libgcc.a` gồm helper double phần mềm và helper dùng chung khác. Tổng archive phản ánh toàn ứng dụng. |
| Tệp cục bộ | `main.bin` **538.736 B**, `main.elf` có debug **6.069.304 B**. GNU size dạng Berkeley báo **535.952 B text**, **2.780 B data**, **90.200 B bss** theo cách nhóm riêng của GNU. |

CTest Windows đạt **4/4**, gồm ứng dụng nhúng với backend mock và bitmap ARM. Edge offline đạt **14/14** bài web. Đây là số đo build và kết quả chạy host. Chưa đo stack cao nhất khi chạy, heap sử dụng thực tế, thời gian vẽ, băng thông flush, điện năng hoặc hành vi khởi động trên kit. Các khoảng trống về BSP, ngoại vi và phục hồi của M2351W1 giữ quyết định NO-GO.

### Tái lập F3.4

Dùng môi trường đã export theo phần F3.3 và chạy từ gốc repository. Bản build native chuẩn tải hai tệp Noto Sans theo SHA-256 đã pin. Chuẩn bị trình chuyển đổi từ npm chính thức một lần, trong thư mục build cục bộ. Build tiếp theo chỉ đọc SDK, font và converter đã có.

```powershell
npm.cmd install --prefix build/f34-font-tools --ignore-scripts --no-audit --no-fund --save-exact lv_font_conv@1.5.3
.\tools\build-reference-firmware.ps1 `
  -Board eh-lb551_hcpu `
  -RegularFont build/native-ucrt64/native/assets/NotoSans-Regular.ttf `
  -BoldFont build/native-ucrt64/native/assets/NotoSans-Bold.ttf `
  -FontConverter build/f34-font-tools/node_modules/.bin/lv_font_conv.cmd
```

ELF, linker map, stack report và binary cục bộ ở `build/f34-rows-40/build_eh-lb551_hcpu`. Project không thêm bootloader, flash table hoặc bước nạp. `-BufferRows` tạo thư mục build riêng cho mỗi số dòng. Để chạy kiểm thử Windows với bitmap đã tạo, thêm `-DWRISTNAV_REFERENCE_FONTS_DIR=<đường-dẫn-tuyệt-đối-đến-build/f34-rows-40/fonts>` khi cấu hình CMake trong UCRT64 rồi build và chạy CTest theo README.

Dùng `arm-none-eabi-size -A main.elf` để xem các section, `arm-none-eabi-readelf -h -l main.elf` để kiểm tra ELF và segment, và `arm-none-eabi-nm -S -C main.elf` để kiểm tra symbol. `main.map` chỉ ra đầu vào đã giữ lại của từng object hoặc archive. Các tệp `.su` chứa kích thước frame riêng do GCC báo.

## F4.1 — Port tham chiếu SF32LB523 V0.0.6

**SiFli SDK v2.5.2 `c1c8333` · Arm GNU Toolchain 14.2.Rel1, GCC/G++ 14.2.1 · Windows x64 · chi phí 0 đồng.** Hai target đều chọn HCPU của họ **SF32LB52x**. Navigation Core C++17, Map Projection, Watch Renderer, bộ kịch bản, giao diện native và simulator web giữ nguyên mã từ F3.4. Ứng dụng dùng RT-Thread 3.1.3, nhánh SiFli LVGL 9.4.0 và port mock cho display, touch, nút và rung. Tick vẫn đến từ RT-Thread. [SiFli SDK v2.5.2](https://github.com/OpenSiFli/SiFli-SDK/releases/tag/v2.5.2) · [Header LVGL tại tag](https://github.com/OpenSiFli/SiFli-SDK/blob/v2.5.2/external/lvgl_v9/lv_version.h).

| Target | Cấu hình bộ nhớ BSP |
|---|---|
| **`eh-lb523_hcpu`** | `ptab.yaml` v3 chọn **SF32LB523UB6**, NOR trên **MPI2**, PSRAM **4 MiB**. Vùng ứng dụng HCPU tại **`0x12020000`**, dài **3 MiB**. DFU staging và filesystem ở cùng NOR. Vùng khai báo cuối kết thúc dưới 8 MiB tính từ đầu NOR. Đây là phạm vi partition của BSP. |
| **`eh-lb523_dual_hcpu`** | SiFli ghi **hai NOR 16 MiB** trên **MPI2**. BSP dùng `ptab.json` với PSRAM **4 MiB**. Vùng HCPU tại **`0x12020000`**, dài **3 MiB**. DFU staging và filesystem được đặt ở nửa sau không gian NOR ghép. Các vùng này có thể khác mặc dù HCPU có cùng địa chỉ liên kết. |
| **`eh-lb551_hcpu`** V0.0.5 | BSP 55x chọn U4O5, vùng HCPU tại **`0x10020000`**, dài **960 KiB**. Linker khai báo RAM, RET_RAM và PSRAM theo layout 55x. |

Nguồn BSP. [523 ptab v3](https://github.com/OpenSiFli/SiFli-SDK/blob/v2.5.2/customer/boards/eh-lb523/ptab.yaml) · [523 dual, sơ lược board](https://github.com/OpenSiFli/SiFli-SDK/blob/v2.5.2/customer/boards/eh-lb523_dual/doc/index.md) · [523 dual ptab](https://github.com/OpenSiFli/SiFli-SDK/blob/v2.5.2/customer/boards/eh-lb523_dual/ptab.json) · [551 ptab](https://github.com/OpenSiFli/SiFli-SDK/blob/v2.5.2/customer/boards/eh-lb551/ptab.json).

### Kết quả build và tài nguyên

Cả hai ví dụ Hello World RT-Thread upstream trả mã 0 và tạo ELF HCPU. `eh-lb523_hcpu` có **342.387 B ROM / 56.652 B RAM** theo SDK, binary ứng dụng **315.952 B**. `eh-lb523_dual_hcpu` có **342.510 B ROM / 60.432 B RAM**, binary **316.264 B**. Hai phép thử build chạy ngay trong checkout SDK nguyên gốc. Các dự án WristNav cũng trả mã 0 và liên kết đủ Navigation Core, Map Projection, Watch Renderer, RT-Thread, LVGL và font bitmap.

| Hạng mục, tính theo B | V0.0.5 `eh-lb551_hcpu` | V0.0.6 `eh-lb523_hcpu` | V0.0.6 `eh-lb523_dual_hcpu` |
|---|---:|---:|---:|
| ROM đã dùng / vùng ROM theo SDK | 559.674 / 983.040 | **585.577 / 3.145.728** | **585.849 / 3.145.728** |
| RAM đã dùng / vùng RAM theo SDK | 92.368 / 1.031.040 | **117.128 / 523.264** | **120.252 / 523.264** |
| RET_RAM riêng đã dùng / dung lượng vùng | 5.356 / 65.536 | Gộp vào RAM của linker | Gộp vào RAM của linker |
| Section `.retm_data` / `.retm_bss` | 0 / 516 | 24.288 / 16 | 27.304 / 20 |
| Section `.rom_ex` | 9.072 | 0 | 0 |
| PSRAM tĩnh / vùng PSRAM linker | 0 / 4.194.304 | 0 / 4.194.304 | 0 / 4.194.304 |
| Section `.data` / `.bss` | 2.684 / 77.396 | 2.940 / 77.596 | 2.948 / 77.692 |
| Section `.stack` / `.heap` của linker | 8.192 / 3.072 | 8.192 / 3.072 | 8.192 / 3.072 |
| Binary ứng dụng | 538.736 | **563.192** | **563.464** |
| ELF có debug | 6.069.304 | 6.485.228 | 6.502.028 |

- `eh-lb523_hcpu` dùng thêm **25.903 B ROM** và **24.760 B RAM** theo phân loại vùng của SDK so với 551. Hai linker chia vùng retention khác nhau. Trên hai target 523, `.retm_data` và `.retm_bss` có địa chỉ chạy trong RAM, không có vùng linker `RET_RAM` riêng. `.retm_data` có ảnh khởi tạo trong ROM. Dual dùng thêm **3.124 B RAM** so với 523 đơn. Chênh **3.016 B** ở `.retm_data` chiếm phần lớn mức tăng.
- **Heap và stack.** Stack cấu hình luồng main **8.192 B**, timer **1.024 B**. Vùng startup là section `.stack` trong bảng. GCC báo frame riêng giống 551, gồm `main` 888 B, `WatchApp::step` 240 B, `WatchRenderer::render` 112 B, `draw_route` 280 B và `project_route` 296 B. Theo symbol `__bss_end` và cấu hình heap của BSP, khoảng địa chỉ cấp cho heap RT-Thread trước metadata và cấp phát lúc chạy là **406.116 B** trên 523 và **402.980 B** trên 523 dual. Khoảng này nằm trong RAM HCPU và tách với section linker `.heap` 3.072 B. [Khai báo heap BSP](https://github.com/OpenSiFli/SiFli-SDK/blob/v2.5.2/customer/boards/eh-lb52xu/bsp_board.h).
- **Buffer.** Cả ba build dùng **25.600 B** RGB565 partial 40 dòng và **40.960 B** pool LVGL tĩnh trong `.bss`. Không cần giảm buffer để link. Nếu cần tối ưu sau khi đo runtime, cấu hình 20 dòng tiết kiệm **12.800 B** pixel buffer theo tính toán, với nhiều lượt flush hơn khi vẽ lại toàn màn.
- **ABI và thư viện.** Cả hai ELF là ARM EABI5, Thumb, Armv8-M Mainline, hard-float FPv5-SP-D16. SDK thêm `cdecp1` vào `-march` của 52x. Object Core dùng `-std=c++17`, enum ngắn và `wchar_t` 2 B, giống 551. Thuộc tính ELF sau liên kết ghi `wchar_t` 4 B từ các đầu vào đã gộp. Giao diện ứng dụng dùng UTF-8 và không truyền kiểu wide-char qua thư viện. `nm -u` không liệt kê symbol chưa giải quyết. Linker giữ **684 B** từ Core, **2.216 B** từ Map Projection, **4.211 B** từ renderer và **36.925 B** từ bốn font, bằng bản 551. Hai bộ nguồn font sinh có cùng SHA-256. `libm.a` đóng góp **1.632 B**, gồm `hypot` và `lround`. `libgcc.a` đóng góp **3.464 B** trên cả hai target, so với **3.624 B** trên 551. Đây là tổng đóng góp archive của toàn ứng dụng.
- **Cảnh báo build.** GCC cảnh báo khả năng dereference null trong `lv_obj_swap` upstream. Linker báo segment LOAD có quyền RWX. Các cảnh báo không chặn liên kết. Ví dụ upstream có thêm cảnh báo linker ở các thành phần phụ do SDK sinh. Checkout SDK vẫn sạch đối với tệp được Git theo dõi.

**Kiểm thử chạy trên host:** CTest **4/4** với bitmap của 523, gồm renderer mock, kiểm tra glyph tiếng Việt và vùng flush. Edge offline **14/14**. **Chưa chạy ARM trên kit hoặc đồng hồ.** Heap và stack cao nhất, tốc độ vẽ, thời gian khởi động, hành vi EPIC, PSRAM và ngoại vi vẫn chưa được đo khi chạy. `eh-lb523_hcpu` là target mặc định để theo dõi port do cấu hình NOR đơn và RAM tĩnh thấp hơn. Target dual giữ vai trò so sánh layout và chi phí bộ nhớ.

**GO cho port và kiểm thử build offline 523. NO-GO cho triển khai M2351W1.** Vẫn thiếu revision và package chính xác của thiết bị, BSP Xiaomi, layout retail, driver ngoại vi, đường triển khai được hỗ trợ và bằng chứng phục hồi stock. [Nhận dạng thiết bị](HARDWARE.md#f41--xác-minh-nhãn-thiết-bị-và-port-tham-chiếu) · [Cổng phục hồi](RECOVERY_PLAN.md#f40--điều-kiện-xác-thực-sao-lưu-và-phục-hồi).

### Tái lập trên Windows

Sau khi export môi trường SDK như F3.3, chạy ví dụ chính thức trong checkout SDK hiện có. Ví dụ upstream tạo các tệp phụ của SDK cục bộ, gồm đầu ra bootloader và flash table. Chỉ chạy các lệnh build. [Ví dụ Hello World RT-Thread](https://github.com/OpenSiFli/SiFli-SDK/blob/v2.5.2/example/get-started/hello_world/rtt/README_EN.md).

```powershell
Push-Location (Join-Path $env:SIFLI_SDK 'example/get-started/hello_world/rtt/project')
try {
    foreach ($board in 'eh-lb523_hcpu', 'eh-lb523_dual_hcpu') {
        scons "--board=$board" -j8
        if ($LASTEXITCODE) { throw "Hello World build failed for $board" }
    }
} finally { Pop-Location }
```

Từ thư mục gốc WristNav OS, dùng các tệp Noto Sans và `lv_font_conv` 1.5.3 đã chuẩn bị ở F3.4. Lệnh chọn target đơn làm mặc định, tách thư mục đầu ra theo target và số dòng buffer. Bản ứng dụng chỉ liên kết HCPU và giữ lớp mock.

```powershell
foreach ($board in 'eh-lb523_hcpu', 'eh-lb523_dual_hcpu') {
    .\tools\build-reference-firmware.ps1 -Board $board `
      -RegularFont build/native-ucrt64/native/assets/NotoSans-Regular.ttf `
      -BoldFont build/native-ucrt64/native/assets/NotoSans-Bold.ttf `
      -FontConverter build/f34-font-tools/node_modules/.bin/lv_font_conv.cmd
}
```

Đầu ra nằm dưới `build/f41-<target>-rows-40/build_<target>`. Binary ở `output/main.bin` cho `eh-lb523_hcpu` và `main.bin` cho `eh-lb523_dual_hcpu`. Dùng `arm-none-eabi-size -A main.elf`, `arm-none-eabi-readelf -h -A main.elf` và `arm-none-eabi-nm -S -C main.elf` cùng `main.map` và các tệp `.su` để đối chiếu. Để chạy host test với bitmap từ F4.1, cấu hình CMake với `WRISTNAV_REFERENCE_FONTS_DIR` trỏ tới đường dẫn tuyệt đối của `build/f41-eh-lb523_hcpu-rows-40/fonts` rồi build và chạy CTest theo README.
