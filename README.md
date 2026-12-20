# ![WristNav mark](docs/assets/wristnav.svg) WristNav OS

[![WristNav CI](https://github.com/hoangpixel/WristNav-OS/actions/workflows/ci.yml/badge.svg?branch=main)](https://github.com/hoangpixel/WristNav-OS/actions/workflows/ci.yml)
[![MIT License](https://img.shields.io/badge/License-MIT-blue.svg)](LICENSE)

[Quick start](#quick-start) · [Architecture](#architecture) · [Device support](#device-support) · [Research](#research-tracks) · [WristNav for iOS](https://github.com/hoangpixel/WristNav)

WristNav OS explores turn-by-turn navigation on a **320 × 385** watch display. The goal is to show directions from an iPhone while preserving stock HyperOS, Mi Fitness, iPhone pairing and user data.

> **Research Paused — W0.19a**
>
> Real-device deployment remains unverified on the Redmi Watch 5 Active (M2351W1, Global HyperOS V2.2.111). The simulators, navigation components, reference builds and Gen2 tools remain available. See the [roadmap](docs/ROADMAP.md) and [evidence index](research/EVIDENCE.md). New technical findings are welcome in [Issue #24](https://github.com/hoangpixel/WristNav-OS/issues/24).

The **C++17** navigation core drives the **LVGL** desktop simulator and the **RT-Thread** reference builds for **ARM Cortex-M33**. A **JavaScript** simulator provides a browser reference. The **Python Gen2 Toolkit** decodes, encodes, validates and renders watchface assets offline.

Try a simulated route, approach a turn, then interrupt the connection. The display clears the old instruction and waits for fresh data. Both desktop simulators work without a phone or watch.

| Standard · Dark | Map Focus · Light |
|:---:|:---:|
| ![Dark LVGL simulator showing a straight turn, distance, street, speed and ETA](docs/assets/native-dark.png) | ![Light LVGL simulator with an enlarged heading-up route and remaining distance](docs/assets/native-map-focus-light.png) |

*Windows captures from the native LVGL simulator v0.0.3.2. The watch viewport sits beside a desktop control panel. Routes, battery levels and GPS states are synthetic.*

## Engineering results

These results cover host tests and offline fixtures. The ARM builds are reference targets only.

| Component | Verified result | Reproduce or inspect |
|---|---|---|
| Navigation and rendering | 4/4 CTest cases passed across C++, the JavaScript reference, native LVGL and the embedded mock | [Native build](#native-simulator-on-windows) |
| Browser simulator | 14/14 navigation and display tests passed | [Browser tests](tests/simulator.js) |
| Watchface widgets | 17/17 cases passed, including midnight, leap day and battery limits | [Widget tests](watchface/test_widgets.py) |
| Gen2 image encoder | 13 images and 170,304 pixels with zero codec errors after palette normalization | [Encoder analysis](docs/GEN2_IMAGE_ENCODER.md) |
| Gen2 layout builder | 29 frames and 290,400 pixels survived a strict round trip | [Package model](docs/GEN2_PACKAGE_BUILDER.md) |
| Gen2 renderer | 115 full-frame comparisons covering 14,168,000 pixels and battery levels from 0 to 100% | [Renderer tests](docs/GEN2_OFFLINE_RENDERER.md) |

## Quick start

Clone the repository and open [simulator/index.html](simulator/index.html) from your **local checkout** in Edge or Chrome. The web simulator needs no server, npm packages or SDK.

```sh
git clone https://github.com/hoangpixel/WristNav-OS.git
cd WristNav-OS
```

The controls are in Vietnamese. Select **Chạy tuyến** to play a route, **Mất GPS** to simulate signal loss, or **Gửi trễ 16 giây** to send an expired update. Change the theme with **Sáng** (light), **Tối** (dark) or **Tự động** (simulated time). Open [tests/simulator.html](tests/simulator.html) locally to see individual test results.

<a name="chạy-native-simulator-trên-windows"></a>

## Native simulator on Windows

Use the **MSYS2 UCRT64** shell with GCC/G++, CMake, Ninja, SDL2 and Node.js on the session PATH. From the repository root, install any missing UCRT64 packages and build the desktop targets.

```bash
pacman -S --needed mingw-w64-ucrt-x86_64-{gcc,cmake,ninja,SDL2}
cmake -S . -B build/native -G Ninja -DCMAKE_BUILD_TYPE=Release \
  -DCMAKE_PREFIX_PATH="$MINGW_PREFIX" -DWRISTNAV_BUILD_NATIVE_SIM=ON
cmake --build build/native --parallel 2
ctest --test-dir build/native --output-on-failure
./build/native/native/wristnav_lvgl.exe
```

First configuration needs network access for [pinned LVGL and Noto Sans assets](native/CMakeLists.txt). Keep the fonts and license files beside the executable. The simulator runs offline after setup.

| Input | Effect |
|---|---|
| **M** or tap the route | Switch between Standard and Map Focus without restarting the route |
| **Space** or tap outside the map | Switch between the clock and navigation |
| **V** | Show visual vibration feedback |
| **Esc** | Close the simulator |

Map Focus expands the diagram from 284 × 154 to 304 × 239 pixels. Heading Up rotates it around the simulated position. Dynamic Zoom moves in as the next turn approaches. The diagram uses synthetic coordinates and has no map service dependency.

<a name="lõi-dẫn-đường-c17"></a>

## Offline watchface preview

The [V0.0.3 desktop renderer](docs/GEN2_OFFLINE_RENDERER.md) decodes original Gen2 frames at 320 × 385. The clock follows local time or a simulated date. Battery is simulated and the route illustration stays fixed. This is an offline simulator with no watch connection.

Run in PowerShell with Python 3.13 and Tk. Add `--png` to the last command for a screenshot without opening a window. Local previews stay under `build/w09/`.

```powershell
$output = python -I -B watchface/gen2_builder.py --save
$model = $output[-1]
python -I -B watchface/gen2_renderer.py $model --at "2028-02-29 09:41" --battery 72
```

## Architecture

```text
Synthetic packets + connection state + monotonic time
    │
    ├── C++17 Navigation Core ── snapshot ──┐
    │                       Map Projection ─┴─ LVGL Watch Renderer
    │                                          ├── SDL2 desktop display
    │                                          └── RT-Thread reference backend
    └── JavaScript navigation state ─────────── browser renderer
```

- **State and timing.** The [C++17 core](navigation/navigation_core.hpp) owns fixed-size state and snapshots. It validates UTF-8 street names up to 128 bytes, rejects old route revisions and out-of-order packets, and expires instructions after 15 seconds. Reconnecting requires a new packet.
- **Rendering.** [Map Projection](native/map_projection.cpp) supplies geometry to the [LVGL renderer](native/watch_renderer.cpp). The [SDL2 display](native/sdl_display.cpp) and [RT-Thread reference app](embedded/watch_app.cpp) provide separate backends. The embedded build uses partial RGB565 rendering.
- **Behavioral checks.** The [browser state model](simulator/navigation-state.js) and C++ core consume the same [navigation fixtures](tests/navigation/cases.tsv). The [mock transport](simulator/mock-transport.js) schedules delivery and delays. There is no live phone transport in these simulators.

## Device support

| Target | Verified scope | Remaining boundary |
|---|---|---|
| Browser · v0.0.2.1 | JavaScript simulator in Edge and Chrome | Synthetic input |
| Windows x64 · v0.0.3.2 | LVGL 9.6.1 and SDL2 simulator | Desktop rendering and input |
| SiFli 551-HDK · v0.0.5 | ARM build and link for `eh-lb551_hcpu` | No board runtime measurements |
| SiFli SF32LB523 · v0.0.6 | ARM build and link for `eh-lb523_hcpu` and `eh-lb523_dual_hcpu` | Reference BSPs and mock peripherals |
| Xiaomi Vela simulator | Hello WristNav v0.0.1 | Retail app support unverified |
| Redmi Watch 5 Active M2351W1 · HyperOS V2.2.111 | Device identity documented | **NO-GO** for installation, live navigation and deployment |

<a name="kiểm-thử-cục-bộ"></a>

## Local tests

Use a C++17 compiler, CMake 3.20+, Ninja, Node.js 24.20.0, Python 3.10+ and Chrome. The default build excludes native graphics and the embedded SDK.

```sh
cmake -S . -B build/host -G Ninja -DCMAKE_BUILD_TYPE=Release -DBUILD_TESTING=ON
cmake --build build/host --parallel 2
ctest --test-dir build/host --output-on-failure --no-tests=error
python3 -I tools/check_docs.py
python3 -I -B tools/check_browser.py
```

CTest should list both `navigation_cpp` and `navigation_js_reference`. Local CMake skips the JavaScript test if Node is missing. [GitHub Actions](.github/workflows/ci.yml) requires both tests, checks JavaScript syntax, Markdown and local links, then runs Chrome headlessly. On `main`, look for **PASS W0.1 RGB565** alongside the simulator results. [CI setup and acceptance criteria](docs/CI_SETUP.md)

On Windows, use PowerShell with Python and Edge to run the browser checks and the separate W0.2 widget regression suite.

```powershell
$env:BROWSER_BIN = "C:\Program Files (x86)\Microsoft\Edge\Application\msedge.exe"
python -I -B tools/check_browser.py
python -I -B watchface/test_widgets.py
```

## Research tracks

| Track | What the project established |
|---|---|
| [Embedded firmware](docs/EMBEDDED_BUILD.md) | The preserved v0.0.6 baseline links the core and renderer for ARM Cortex-M33 with RT-Thread, LVGL 9.4.0 and SiFli SDK v2.5.2. Firmware replacement is paused. |
| [Vela QuickApp](docs/HELLO_WRISTNAV_VELA.md) | An interactive direction card runs in the Vela simulator. [Stock app feasibility](docs/STOCK_MINI_APP_FEASIBILITY.md) records the model-specific limits. |
| [Stock HyperOS integration](docs/MODIFIED_STOCK_HYPEROS_FEASIBILITY.md) | [QJS](docs/QJS_RUNTIME_RESEARCH.md), [RPK installation](docs/RPK_INSTALL_HANDLER_RESEARCH.md) and [runtime registration](docs/RPK_RUNTIME_REGISTRATION_RESEARCH.md) were studied offline. No supported iPhone-to-watch data channel has been verified. |
| [Dynamic watchface](docs/DYNAMIC_WATCHFACE_FEASIBILITY.md) | Open the [static W0.1 demo](watchface/demo.html) or [W0.2 widget preview](watchface/widgets.html) locally. Battery and directions are illustrative. [Package analysis](docs/DYNAMIC_WATCHFACE_PACKAGE.md) and [Gen2 validation](docs/GEN2_COMPILER_VALIDATION.md) document why compilation and installation remain on hold. |
| Gen2 toolkit | The offline [decoder](docs/GEN2_ASSET_DECODER.md), [encoder](docs/GEN2_IMAGE_ENCODER.md), [validator](docs/GEN2_PACKAGE_VALIDATOR.md), [layout builder](docs/GEN2_PACKAGE_BUILDER.md) and [renderer](docs/GEN2_OFFLINE_RENDERER.md) remain available for research. |
| [Album watchfaces](docs/MIFITNESS_ALBUM_WATCHFACE.md) | [Offline update tests](docs/ALBUM_WATCHFACE_DYNAMIC_UPDATE.md) explore image refresh and stale instructions. Live updates on the watch remain unverified. |
| Stock navigation | [Scriptable watchfaces](docs/SCRIPTABLE_WATCHFACE_RUNTIME.md) and [native navigation](docs/NATIVE_NAVIGATION_DISCOVERY.md) have no verified integration path for WristNav on this model. |
| [Gen2 data sources · W0.19a](docs/GEN2_DYNAMIC_DATA_SOURCE.md) | Static analysis found selection among existing images. A supported custom iPhone data source and live image replacement remain unverified. W0.19b–d are frozen. |

**Deployment remains NO-GO.** [Recovery](docs/WATCHFACE_RECOVERY_INVESTIGATION.md) and [Mi Fitness coexistence](docs/PROBEWATCH_MIFITNESS_COEXISTENCE.md) require further evidence and separate approval before any device trial. Notification navigation remains a fallback only.

See the [roadmap and reopening criteria](docs/ROADMAP.md), [evidence index](research/EVIDENCE.md), [hardware notes](docs/HARDWARE.md) and [recovery plan](docs/RECOVERY_PLAN.md) in Vietnamese.

## Credits and licensing

- [ProbeWatch](https://github.com/cperales/probewatch) by cperales and contributors informed the [flat watchface comparison](docs/WATCHFACE_REPRODUCTION.md).
- [Mi Create](https://github.com/ooflet/Mi-Create), [EasyFace](https://github.com/m0tral/EasyFace), [Two Skies](https://github.com/xag/watch-faces), [Tech HUD VI](https://github.com/khahdihdz/redmi-watch-5-active-tech-hud-vi) and [NothingRus V2](https://github.com/drhack999/redmi-watch-5-active-ai) provided reference material for [widget research](docs/DYNAMIC_WIDGET_RESEARCH.md). The third-party compiler and sample packages are excluded from this repository.
- Desktop builds use [LVGL](https://github.com/lvgl/lvgl) (MIT), [SDL](https://github.com/libsdl-org/SDL) (zlib) and [Noto Sans](https://github.com/notofonts/noto-fonts) (SIL Open Font License 1.1). The reference port targets [OpenSiFli](https://github.com/OpenSiFli/SiFli-SDK) and [RT-Thread](https://github.com/RT-Thread/rt-thread).

Original WristNav OS code and documentation are licensed under the [MIT License](LICENSE). This grant covers only material for which the project has the rights to grant that license; third-party material retains its original terms.

- Noto Sans font assets (including generated font data) remain subject to SIL OFL 1.1. Preserve their copyright and license notices when redistributing them. LVGL, SDL, the SiFli SDK, RT-Thread and Vela tooling/templates remain subject to their respective upstream terms.
- ProbeWatch is AGPL-3.0-or-later and Mi Create's editor is GPLv3; referring to their research or running an independent comparison does not relicense their code. The proprietary Gen2 compiler, Xiaomi firmware, and third-party watchface samples are not licensed by this project or included for distribution.
- The MIT license does not grant rights to third-party names, trademarks, firmware, or tools. The device deployment and recovery restrictions documented above remain unchanged.
