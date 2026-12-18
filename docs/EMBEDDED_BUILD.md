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
