#ifndef WRISTNAV_SIM_MAP_PROJECTION_HPP
#define WRISTNAV_SIM_MAP_PROJECTION_HPP

#include "model.hpp"

namespace wristnav::sim {

struct MapSegment {
    Point from{};
    Point to{};
    bool traveled{};
};

struct MapFrame {
    std::array<MapSegment, std::tuple_size_v<Route>> segments{};
    std::size_t segment_count{};
    Point marker{};
    double zoom{};
};

// Route coordinates are synthetic screen-plane units. The projected heading is
// derived from a short interval along the route and stays fixed at rest.
[[nodiscard]] MapFrame project_route(const Route& route, unsigned progress_permille,
                                     std::uint32_t turn_distance_mm, int width, int height);

}  // namespace wristnav::sim
#endif
