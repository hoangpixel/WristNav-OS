#ifndef WRISTNAV_SIM_MODEL_HPP
#define WRISTNAV_SIM_MODEL_HPP

#include "navigation_core.hpp"

#include <array>
#include <optional>

namespace wristnav::sim {

enum class Theme { light, dark, automatic };
enum class Layout { standard, map_focus };
enum class Action {
    left, right, straight, uturn, roundabout,
    navigate, gps, offline, reroute, arrive, expire,
    light, dark, automatic, change_hour,
    advance, playback, reset, touch, physical, vibrate, toggle_layout, map_touch, stationary,
    count
};

struct Point { int x; int y; };
using Route = std::array<Point, 7>;

struct View {
    Snapshot navigation;
    const Route& route;
    Theme theme;
    Layout layout;
    bool light;
    bool clock;
    bool playing;
    bool vibrating;
    bool stationary;
    unsigned minute;
    unsigned progress;
};

class Model {
public:
    Model(Milliseconds start, unsigned minute);
    void command(Action action, Milliseconds now);
    void advance_time(Milliseconds now);
    [[nodiscard]] View view(Milliseconds now) const;

private:
    void send(Status status, Milliseconds now);
    void change_route(std::size_t index, Milliseconds now);
    void move(unsigned step, Milliseconds now);
    [[nodiscard]] unsigned clock_minute(Milliseconds now) const;

    NavigationCore core_;
    Milliseconds clock_start_;
    unsigned minute_;
    Milliseconds next_progress_{};
    Milliseconds vibration_until_{};
    std::optional<Milliseconds> reroute_at_;
    Milliseconds ttl_offset_{};
    std::uint32_t sequence_{};
    std::uint32_t revision_{1};
    std::uint16_t progress_{320};
    std::size_t route_{};
    Status status_{Status::navigation};
    Theme theme_{Theme::dark};
    Layout layout_{Layout::standard};
    bool stationary_{};
    bool clock_{};
    bool playing_{};
};

}  // namespace wristnav::sim
#endif
