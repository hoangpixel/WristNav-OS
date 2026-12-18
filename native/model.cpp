#include "model.hpp"

#include <algorithm>
#include <stdexcept>

namespace wristnav::sim {
namespace {
struct Scenario {
    Maneuver maneuver;
    std::string_view street;
    unsigned length;
    std::uint16_t turn;
    std::uint16_t speed;
    Route route;
};

constexpr Scenario scenarios[] = {
    {Maneuver::left, u8"Đường Nguyễn Huệ", 720, 650, 24,
      {{{24,91},{64,69},{108,69},{142,47},{142,27},{218,27},{254,12}}}},
    {Maneuver::right, u8"Đường Đồng Khởi", 950, 590, 28,
      {{{25,91},{95,91},{122,66},{122,44},{187,44},{223,20},{255,20}}}},
    {Maneuver::straight, u8"Đường Nguyễn Thị Minh Khai – hướng Công viên Văn hóa Tao Đàn và Đại lộ Nguyễn Văn Linh",
      1450, 780, 32, {{{24,85},{65,77},{100,68},{139,60},{179,50},{216,40},{254,27}}}},
    {Maneuver::uturn, u8"Đại lộ Võ Văn Kiệt", 1200, 460, 22,
      {{{24,89},{210,89},{235,76},{232,58},{208,45},{104,45},{72,19}}}},
    {Maneuver::roundabout, u8"Vòng xoay Công trường Dân Chủ", 1100, 660, 18,
      {{{27,89},{102,89},{118,64},{123,34},{158,25},{177,63},{254,63}}}},
    {Maneuver::right, u8"Đường Lê Thánh Tôn", 1380, 520, 25,
      {{{26,90},{77,90},{107,68},{143,68},{166,43},{221,43},{253,24}}}}
};
constexpr std::size_t alternate_route = 5;
}  // namespace

Model::Model(Milliseconds start, unsigned minute) : clock_start_(start), minute_(minute % 1440) {
    send(Status::navigation, start);
}

void Model::send(Status status, Milliseconds now) {
    status_ = status;
    const auto& current = scenarios[route_];
    const auto result = core_.receive({now + ttl_offset_, ++sequence_, revision_, status,
                                     current.maneuver, current.length, progress_, current.turn,
                                     stationary_ ? std::uint16_t{0} : current.speed, current.street}, now + ttl_offset_);
    if (result != ReceiveResult::accepted) throw std::logic_error("Invalid native simulator packet");
}

void Model::change_route(std::size_t index, Milliseconds now) {
    reroute_at_.reset();
    core_.set_connected(true);
    ++revision_;
    route_ = index;
    progress_ = 0;
    playing_ = false;
    clock_ = false;
    send(Status::navigation, now);
}

void Model::move(unsigned step, Milliseconds now) {
    const auto previous = progress_;
    progress_ = static_cast<std::uint16_t>(std::min<unsigned>(1000, progress_ + step));
    if (progress_ == 1000) {
        command(Action::arrive, now);
    } else if (status_ == Status::navigation) {
        const auto turn = scenarios[route_].turn;
        if (previous < turn && progress_ >= turn) vibration_until_ = now + 800;
        send(Status::navigation, now);
    }
}

unsigned Model::clock_minute(Milliseconds now) const {
    return static_cast<unsigned>((minute_ + (now - clock_start_) / 60000) % 1440);
}

void Model::command(Action action, Milliseconds now) {
    switch (action) {
        case Action::light: theme_ = Theme::light; return;
        case Action::dark: theme_ = Theme::dark; return;
        case Action::automatic: theme_ = Theme::automatic; return;
        case Action::change_hour: {
            const auto minute = clock_minute(now);
            minute_ = minute >= 6 * 60 && minute < 18 * 60 ? 22 * 60 : 12 * 60;
            clock_start_ = now;
            return;
        }
        case Action::map_touch:
            if (clock_ || !core_.snapshot(now + ttl_offset_).guidance) return;
            [[fallthrough]];
        case Action::toggle_layout:
            layout_ = layout_ == Layout::standard ? Layout::map_focus : Layout::standard;
            return;
        case Action::stationary:
            stationary_ = !stationary_;
            if (stationary_) playing_ = false;
            if (core_.snapshot(now + ttl_offset_).guidance) send(Status::navigation, now);
            return;
        case Action::touch:
        case Action::physical:
            clock_ = !clock_;
            return;
        case Action::vibrate: vibration_until_ = now + 800; return;
        case Action::left: case Action::right: case Action::straight:
        case Action::uturn: case Action::roundabout:
            change_route(static_cast<unsigned>(action), now);
            return;
        case Action::advance:
            if (!stationary_ && status_ == Status::navigation && core_.snapshot(now + ttl_offset_).guidance)
                move(50, now);
            return;
        case Action::playback: {
            if (stationary_) return;
            const bool start = !playing_;
            if (start) {
                command(Action::navigate, now);
                next_progress_ = now + 950;
            }
            playing_ = start;
            return;
        }
        case Action::reset: change_route(route_, now); return;
        case Action::count: return;
        default: break;
    }

    playing_ = false;
    clock_ = false;
    reroute_at_.reset();
    if (action == Action::offline) {
        status_ = Status::offline;
        core_.set_connected(false);
        return;
    }
    core_.set_connected(true);
    switch (action) {
        case Action::reroute:
            ++revision_;
            send(Status::rerouting, now);
            reroute_at_ = now + 2200;
            break;
        case Action::gps: send(Status::gps, now); break;
        case Action::arrive:
            progress_ = 1000;
            vibration_until_ = now + 800;
            send(Status::arrived, now);
            break;
        case Action::expire:
            if (progress_ >= 1000) progress_ = 0;
            send(Status::navigation, now);
            ttl_offset_ += kGuidanceTtlMs;
            break;
        case Action::navigate:
            if (progress_ >= 1000) progress_ = 0;
            send(Status::navigation, now);
            break;
        default: break;
    }
}

void Model::advance_time(Milliseconds now) {
    if (reroute_at_ && now >= *reroute_at_) {
        reroute_at_.reset();
        route_ = alternate_route;
        progress_ = 0;
        send(Status::navigation, now);
    }
    if (playing_ && now >= next_progress_) {
        const auto steps = std::min<Milliseconds>(50, 1 + (now - next_progress_) / 950);
        next_progress_ += steps * 950;
        move(static_cast<unsigned>(steps) * 20, now);
    }
}

View Model::view(Milliseconds now) const {
    const auto minute = clock_minute(now);
    const bool light = theme_ == Theme::light
        || (theme_ == Theme::automatic && minute >= 6 * 60 && minute < 18 * 60);
    return {core_.snapshot(now + ttl_offset_), scenarios[route_].route, theme_, layout_, light,
            clock_, playing_, now < vibration_until_, stationary_, minute, progress_};
}

}  // namespace wristnav::sim
