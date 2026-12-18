#include "map_projection.hpp"

#include <algorithm>
#include <cmath>

namespace wristnav::sim {
namespace {

struct Coordinate { double x; double y; };

Coordinate at(const Route& route, const std::array<double, std::tuple_size_v<Route>>& lengths,
              double distance) {
    for (std::size_t i = 1; i < route.size(); ++i) {
        if (distance > lengths[i] || lengths[i] == lengths[i - 1]) continue;
        const auto fraction = (distance - lengths[i - 1]) / (lengths[i] - lengths[i - 1]);
        return {route[i - 1].x + (route[i].x - route[i - 1].x) * fraction,
                route[i - 1].y + (route[i].y - route[i - 1].y) * fraction};
    }
    return {static_cast<double>(route.back().x), static_cast<double>(route.back().y)};
}

// Clip each segment before handing it to LVGL. This keeps line coordinates and
// object bounds local even when the rotated map extends far beyond the watch.
bool clip(Coordinate from, Coordinate to, int width, int height, MapSegment& segment) {
    const double delta_x = to.x - from.x;
    const double delta_y = to.y - from.y;
    double start = 0;
    double end = 1;
    const auto edge = [&](double direction, double distance) {
        if (direction == 0) return distance >= 0;
        const auto ratio = distance / direction;
        if (direction < 0) start = std::max(start, ratio);
        else end = std::min(end, ratio);
        return start <= end;
    };
    if (!edge(-delta_x, from.x) || !edge(delta_x, width - 1 - from.x) ||
        !edge(-delta_y, from.y) || !edge(delta_y, height - 1 - from.y)) return false;
    const auto point = [&](double fraction) -> Point {
        return {std::clamp(static_cast<int>(std::lround(from.x + delta_x * fraction)), 0, width - 1),
                std::clamp(static_cast<int>(std::lround(from.y + delta_y * fraction)), 0, height - 1)};
    };
    segment.from = point(start);
    segment.to = point(end);
    return segment.from.x != segment.to.x || segment.from.y != segment.to.y;
}

}  // namespace

MapFrame project_route(const Route& route, unsigned progress_permille,
                       std::uint32_t turn_distance_mm, int width, int height) {
    MapFrame frame;
    if (width < 1 || height < 1) return frame;
    frame.marker = {width / 2, height * 3 / 5};
    const double proximity = 1 - std::clamp((static_cast<double>(turn_distance_mm) - 60000) / 320000, 0.0, 1.0);
    frame.zoom = 0.9 + 0.85 * proximity * proximity * (3 - 2 * proximity);

    std::array<double, std::tuple_size_v<Route>> lengths{};
    for (std::size_t i = 1; i < route.size(); ++i) {
        lengths[i] = lengths[i - 1] + std::hypot(route[i].x - route[i - 1].x, route[i].y - route[i - 1].y);
    }
    if (lengths.back() == 0) return frame;
    const double progress = lengths.back() * std::min(progress_permille, 1000u) / 1000;
    const auto center = at(route, lengths, progress);
    const auto before = at(route, lengths, std::max(0.0, progress - 4));
    const auto after = at(route, lengths, std::min(lengths.back(), progress + 8));
    const auto heading_length = std::hypot(after.x - before.x, after.y - before.y);
    const auto hx = heading_length > 0 ? (after.x - before.x) / heading_length : 0;
    const auto hy = heading_length > 0 ? (after.y - before.y) / heading_length : -1;
    const double scale = frame.zoom * std::min(width / 284.0, height / 142.0);
    const auto project = [&](Coordinate p) -> Coordinate {
        const double x = p.x - center.x;
        const double y = p.y - center.y;
        return {frame.marker.x + scale * (-hy * x + hx * y),
                frame.marker.y - scale * (hx * x + hy * y)};
    };
    const auto append = [&](Coordinate from, Coordinate to, bool traveled) {
        MapSegment segment{};
        if (clip(project(from), project(to), width, height, segment)) {
            segment.traveled = traveled;
            frame.segments[frame.segment_count++] = segment;
        }
    };
    for (std::size_t i = 1; i < route.size(); ++i) {
        const Coordinate from{static_cast<double>(route[i - 1].x), static_cast<double>(route[i - 1].y)};
        const Coordinate to{static_cast<double>(route[i].x), static_cast<double>(route[i].y)};
        if (lengths[i - 1] < progress && progress < lengths[i]) {
            append(from, center, true);
            append(center, to, false);
        } else {
            append(from, to, lengths[i] <= progress);
        }
    }
    return frame;
}

}  // namespace wristnav::sim
