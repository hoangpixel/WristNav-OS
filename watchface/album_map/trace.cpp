// Offline generator only. The projection and guidance come from production modules.
#include "map_projection.hpp"

#include <iostream>
#include <stdexcept>

using namespace wristnav;
using namespace wristnav::sim;

void check(bool condition) {
    if (!condition) throw std::runtime_error("guidance check failed");
}

int main() {
    const Route first{{{0, 0}, {0, -110}, {110, -110}, {110, -220},
                       {220, -220}, {220, -330}, {330, -330}}};
    const Route second{{{110, -220}, {110, -275}, {55, -275}, {55, -330},
                        {0, -330}, {0, -385}, {-55, -385}}};
    NavigationCore core;
    Packet p;
    p.speed_kmh = 36;
    p.street = "Demo";
    std::cout << "[";
    for (unsigned t = 0; t < 120; ++t) {
        const bool changed = t >= 60;
        const unsigned step = changed ? 10 : 20;
        const unsigned elapsed = changed ? t - 60 : t;
        const unsigned leg = elapsed / step;
        p.generated_at_ms = t * 1000;
        p.sequence = t + 1;
        p.route_revision = changed ? 2 : 1;
        p.total_meters = 60 * step;
        p.progress_permille = elapsed * 1000 / (6 * step);
        p.turn_at_permille = (leg + 1) * 1000 / 6;
        p.maneuver = leg == 5 ? Maneuver::straight :
            ((leg % 2 == 0) != changed ? Maneuver::right : Maneuver::left);
        check(core.receive(p, p.generated_at_ms) == ReceiveResult::accepted);
        const auto snap = core.snapshot(p.generated_at_ms);
        check(snap.guidance.has_value());
        const auto& g = *snap.guidance;
        const auto map = project_route(changed ? second : first, g.progress_permille,
                                       g.turn_distance_mm, 320, 226);
        check(map.segment_count > 0);
        const char* turn = g.maneuver == Maneuver::left ? "left" :
                           g.maneuver == Maneuver::right ? "right" : "straight";
        if (t) std::cout << ',';
        std::cout << "{\"route\":" << p.route_revision << ",\"leg\":" << leg
                  << ",\"turn\":\"" << turn << "\",\"meters\":"
                  << (g.turn_distance_mm + 500) / 1000 << ",\"eta\":"
                  << (g.eta_ms.value() + 500) / 1000 << ",\"marker\":["
                  << map.marker.x << ',' << map.marker.y << "],\"lines\":[";
        for (std::size_t i = 0; i < map.segment_count; ++i) {
            const auto& s = map.segments[i];
            if (i) std::cout << ',';
            std::cout << '[' << s.from.x << ',' << s.from.y << ',' << s.to.x << ','
                      << s.to.y << ',' << s.traveled << ']';
        }
        std::cout << "]}";
    }
    std::cout << "]";

    const auto now = p.generated_at_ms;
    check(core.receive(p, now) == ReceiveResult::outOfOrder);
    ++p.sequence;
    p.route_revision = 1;
    check(core.receive(p, now) == ReceiveResult::oldRoute);
    p.route_revision = 2;
    check(core.snapshot(now + kGuidanceTtlMs - 1).guidance.has_value());
    const auto expired = core.snapshot(now + kGuidanceTtlMs);
    check(expired.status == Status::expired && !expired.guidance);
    check(core.receive(p, now + kGuidanceTtlMs) == ReceiveResult::expired);
    p.status = Status::gps;
    check(core.receive(p, now) == ReceiveResult::accepted);
    check(core.snapshot(now).status == Status::gps && !core.snapshot(now).guidance);
    core.set_connected(false);
    check(core.snapshot(now).status == Status::offline && !core.snapshot(now).guidance);
    core.set_connected(true);
    check(!core.snapshot(now).guidance);
}
