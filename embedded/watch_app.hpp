#pragma once

#include "demo.hpp"
#include "ports.hpp"
#include "watch_renderer.hpp"

namespace wristnav::embedded {

class WatchApp {
public:
    // The caller owns LVGL initialization and supplies an aligned RGB565 buffer.
    WatchApp(Ports ports, sim::Fonts fonts, std::uint16_t* pixels, unsigned bytes);
    ~WatchApp();
    WatchApp(const WatchApp&) = delete;
    WatchApp& operator=(const WatchApp&) = delete;

    void step();
    [[nodiscard]] const sim::WatchRenderer& renderer() const { return renderer_; }

private:
    static void flush(lv_display_t*, const lv_area_t*, std::uint8_t*);
    static void read_touch(lv_indev_t*, lv_indev_data_t*);
    static void handle_touch(void*, sim::Action);

    Ports ports_;
    Milliseconds start_;
    Milliseconds now_;
    Milliseconds next_view_;
    sim::Model model_;
    Demo demo_;
    sim::WatchRenderer renderer_;
    lv_display_t* display_;
    lv_indev_t* input_;
    bool vibrating_{};
};

}  // namespace wristnav::embedded
