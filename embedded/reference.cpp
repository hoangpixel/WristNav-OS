#include "watch_app.hpp"

#include <rtthread.h>

extern "C" {
extern const lv_font_t wristnav_small, wristnav_body, wristnav_title, wristnav_large;
}

namespace wristnav::embedded {
namespace {
constexpr unsigned rows = WRISTNAV_BUFFER_ROWS;
static_assert(rows > 0 && rows <= sim::kWatchHeight);
static_assert(sizeof(rt_tick_t) <= sizeof(std::uint32_t));
alignas(32) std::uint16_t pixels[sim::kWatchWidth * rows];

struct ReferenceBoard {
    rt_tick_t last_tick = rt_tick_get();
    std::uint64_t ticks{};
    volatile std::uint32_t rendered_pixels{};
    volatile bool vibrating{};
};

Milliseconds monotonic_ms(void* context) {
    auto& board = *static_cast<ReferenceBoard*>(context);
    const auto current = rt_tick_get();
    board.ticks += static_cast<rt_tick_t>(current - board.last_tick);
    board.last_tick = current;
    return board.ticks * 1000 / RT_TICK_PER_SECOND;
}

void discard_pixels(void* context, PixelRegion area, const std::uint8_t*) {
    auto& board = *static_cast<ReferenceBoard*>(context);
    board.rendered_pixels = board.rendered_pixels + area.width * area.height;
}

TouchSample released_touch(void*) { return {}; }
bool no_button(void*) { return false; }
void mock_vibration(void* context, bool active) {
    static_cast<ReferenceBoard*>(context)->vibrating = active;
}
}  // namespace
}  // namespace wristnav::embedded

int main() {
    using namespace wristnav::embedded;
    ReferenceBoard board;
    const Ports ports{&board, discard_pixels, released_touch, no_button, mock_vibration, monotonic_ms};
    if (!lv_is_initialized()) lv_init();
    WatchApp app(ports, {&wristnav_small, &wristnav_body, &wristnav_title, &wristnav_large},
                 pixels, sizeof pixels);
    for (;;) {
        app.step();
        rt_thread_mdelay(10);
    }
}
