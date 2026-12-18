#include "watch_app.hpp"

#include <cstdio>
#include <cstdlib>
#include <string_view>
#include <utility>

#ifdef WRISTNAV_TEST_BITMAP_FONTS
extern "C" {
extern const lv_font_t wristnav_small, wristnav_body, wristnav_title, wristnav_large;
}
#endif

namespace {
using namespace wristnav;
using namespace wristnav::embedded;

constexpr unsigned rows = 40;
alignas(32) std::uint16_t pixels[sim::kWatchWidth * rows];

void require(bool condition, const char* message) {
    if (!condition) {
        std::fprintf(stderr, "%s\n", message);
        std::exit(1);
    }
}

struct Mock {
    Milliseconds now{};
    TouchSample touch{};
    bool button{};
    bool vibrating{};
    unsigned flushes{};

    static void flush(void* context, PixelRegion area, const std::uint8_t* data) {
        require(area.width > 0 && area.height > 0 && area.x >= 0 && area.y >= 0 &&
                area.x + area.width <= sim::kWatchWidth && area.y + area.height <= sim::kWatchHeight,
                "Invalid flush region");
        require(area.stride_bytes >= 2u * area.width &&
                area.stride_bytes * area.height <= sizeof pixels, "Partial buffer overflow");
        require(data != nullptr, "Missing RGB565 pixels");
        ++static_cast<Mock*>(context)->flushes;
    }
};

bool visible(lv_obj_t* object) {
    return lv_obj_is_visible(object);
}

void warning(const sim::WatchRenderer& renderer, std::string_view message) {
    require(visible(renderer.warning()) && message == lv_label_get_text(renderer.warning()),
            "Incorrect status message");
    require(!visible(renderer.map()) && !visible(renderer.distance()), "Stale guidance visible");
}

#ifdef WRISTNAV_TEST_BITMAP_FONTS
void verify_font(const lv_font_t* font) {
    const auto has = [font](std::uint32_t codepoint) {
        lv_font_glyph_dsc_t glyph{};
        return lv_font_get_glyph_dsc(font, &glyph, codepoint, 0) && !glyph.is_placeholder;
    };
    for (std::uint32_t c = 0x1ea0; c <= 0x1ef9; ++c) require(has(c), "Vietnamese glyph missing");
    for (std::uint32_t c : {0x102, 0x103, 0x110, 0x111, 0x128, 0x129, 0x168, 0x169,
                           0x1a0, 0x1a1, 0x1af, 0x1b0, 0x300, 0x301, 0x302, 0x303,
                           0x306, 0x309, 0x31b, 0x323}) {
        require(has(c), "Vietnamese letter or mark missing");
    }
}
#endif

void verify_reference(sim::Fonts fonts) {
    Mock mock;
    const Ports ports{&mock, Mock::flush,
                      [](void* p) { return static_cast<Mock*>(p)->touch; },
                      [](void* p) { return std::exchange(static_cast<Mock*>(p)->button, false); },
                      [](void* p, bool active) { static_cast<Mock*>(p)->vibrating = active; },
                      [](void* p) { return static_cast<Mock*>(p)->now; }};
    WatchApp app(ports, fonts, pixels, sizeof pixels);
    auto step = [&](Milliseconds now) {
        mock.now = now;
        app.step();
    };
    const auto& renderer = app.renderer();
    step(0);
    step(100);
    require(mock.flushes >= 10, "Full refresh should use several partial flushes");
    require(lv_obj_get_width(renderer.watch()) == 320 && lv_obj_get_height(renderer.watch()) == 385,
            "Wrong watch size");
    require(std::string_view(lv_label_get_text(renderer.street())).find(u8"Đường Nguyễn") == 0,
            "Vietnamese street text missing");
    auto watch_color = [&] { return lv_color_to_u32(lv_obj_get_style_bg_color(renderer.watch(), LV_PART_MAIN)); };
    const auto light = watch_color();
    step(1400);
    step(1800);
    require(watch_color() != light, "Auto theme did not follow simulated nighttime");
    step(2400);
    require(lv_obj_get_height(renderer.map()) == 239, "Map Focus was not shown");
    step(3000);
    require(watch_color() == light, "Auto theme did not follow simulated daytime");
    step(3800);
    require(watch_color() != light && lv_obj_get_height(renderer.map()) == 239,
            "Dark theme did not preserve Map Focus");
    step(5000);
    warning(renderer, u8"Mất tín hiệu GPS");
    step(7000);
    require(visible(renderer.distance()), "Guidance did not recover after GPS loss");
    step(8300);
    warning(renderer, u8"Mất kết nối");
    step(10300);
    step(11600);
    warning(renderer, u8"Đang tính lại tuyến");
    step(13800);
    require(visible(renderer.map()), "Reroute did not restore map");
    step(15000);
    require(watch_color() == light, "Light theme did not restore daytime palette");
    step(16200);
    warning(renderer, u8"Đã đến nơi");
    require(mock.vibrating, "Arrival did not trigger vibration");
    step(18500);
    require(!mock.vibrating && visible(renderer.distance()), "Guidance did not resume after arrival");
    step(33500);
    warning(renderer, u8"Chỉ dẫn hết hạn");

    mock.button = true;
    step(33700);
    require(visible(renderer.clock_face()), "Button did not open watch face");
    mock.touch = {160, 110, true};
    step(33800);
    mock.touch.pressed = false;
    step(33900);
    step(34000);
    warning(renderer, u8"Chỉ dẫn hết hạn");
    step(39000);
    require(visible(renderer.map()), "Roundabout did not restore map");
    step(43000);
    require(lv_obj_get_height(renderer.map()) == 154, "Demo repeat did not restore Standard");
}
}  // namespace

int main() {
    lv_init();
#ifdef WRISTNAV_TEST_BITMAP_FONTS
    for (const auto* font : {&wristnav_small, &wristnav_body, &wristnav_title}) verify_font(font);
    verify_reference({&wristnav_small, &wristnav_body, &wristnav_title, &wristnav_large});
#else
    verify_reference({LV_FONT_DEFAULT, LV_FONT_DEFAULT, LV_FONT_DEFAULT, LV_FONT_DEFAULT});
#endif
    lv_deinit();
}
