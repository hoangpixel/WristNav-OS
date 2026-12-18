#pragma once

#include "navigation_core.hpp"

namespace wristnav::embedded {

struct TouchSample {
    int x{};
    int y{};
    bool pressed{};
};

struct PixelRegion {
    int x;
    int y;
    int width;
    int height;
    unsigned stride_bytes;
};

// Flush must consume the pixels before returning. An asynchronous backend
// would need to signal LVGL on completion before its buffer can be reused.
struct Ports {
    void* context;
    void (*flush_rgb565)(void*, PixelRegion, const std::uint8_t*);
    TouchSample (*touch)(void*);
    bool (*take_button_press)(void*);
    void (*vibrate)(void*, bool);
    Milliseconds (*now_ms)(void*);
};

}  // namespace wristnav::embedded
