#ifndef WRISTNAV_SIM_RENDERER_HPP
#define WRISTNAV_SIM_RENDERER_HPP

#include "model.hpp"
#include <lvgl.h>

namespace wristnav::sim {

inline constexpr int kDesktopWidth = 840;
inline constexpr int kDesktopHeight = 575;
inline constexpr int kWatchWidth = 320;
inline constexpr int kWatchHeight = 385;

struct Fonts {
    const lv_font_t* small;
    const lv_font_t* body;
    const lv_font_t* title;
    const lv_font_t* large;
};

class Renderer {
public:
    using OnAction = void (*)(void*, Action);

    Renderer(lv_obj_t* root, Fonts fonts, OnAction callback, void* context);
    void render(const View& view);
    [[nodiscard]] lv_obj_t* button(Action action) const;
    [[nodiscard]] lv_obj_t* watch() const { return watch_; }
    [[nodiscard]] lv_obj_t* street() const { return street_; }
    [[nodiscard]] lv_obj_t* map() const { return map_; }
    [[nodiscard]] lv_obj_t* distance() const { return distance_; }
    [[nodiscard]] lv_obj_t* eta() const { return eta_; }
    [[nodiscard]] lv_obj_t* warning() const { return message_; }
    [[nodiscard]] lv_obj_t* clock_face() const { return clock_; }

private:
    struct Binding { Renderer* owner{}; Action action{}; lv_obj_t* label{}; };
    static void dispatch(lv_event_t* event);
    void add_button(lv_obj_t* parent, Action action, const char* text, int x, int y, int width);
    void bind(lv_obj_t* object, Action action, lv_obj_t* label = nullptr);
    void draw_route(const Route& route, const Guidance& guidance);
    void apply_layout(Layout layout);
    void apply_theme(bool light);

    Fonts fonts_;
    OnAction callback_;
    void* context_;
    std::array<Binding, static_cast<std::size_t>(Action::count)> bindings_{};
    std::array<lv_obj_t*, static_cast<std::size_t>(Action::count)> buttons_{};
    lv_obj_t* case_{};
    lv_obj_t* watch_{};
    lv_obj_t* clock_{};
    lv_obj_t* guidance_{};
    lv_obj_t* status_time_{};
    lv_obj_t* battery_{};
    lv_obj_t* clock_time_{};
    lv_obj_t* clock_mark_{};
    lv_obj_t* clock_hint_{};
    lv_obj_t* message_{};
    lv_obj_t* message_hint_{};
    lv_obj_t* maneuver_{};
    lv_obj_t* distance_{};
    lv_obj_t* street_{};
    lv_obj_t* speed_{};
    lv_obj_t* remaining_{};
    lv_obj_t* eta_{};
    lv_obj_t* speed_label_{};
    lv_obj_t* remaining_label_{};
    lv_obj_t* eta_label_{};
    lv_obj_t* map_{};
    lv_obj_t* arrow_{};
    lv_obj_t* arrow_tip_{};
    lv_obj_t* marker_{};
    lv_obj_t* position_arrow_{};
    lv_obj_t* map_label_{};
    std::array<lv_obj_t*, std::tuple_size_v<Route>> route_lines_{};
    std::array<lv_obj_t*, 3> roads_{};
    lv_obj_t* clock_control_{};
    lv_obj_t* playback_label_{};
    lv_obj_t* progress_bar_{};
    lv_obj_t* progress_label_{};
    lv_obj_t* feedback_{};
    std::array<std::array<lv_point_precise_t, 2>, std::tuple_size_v<Route>> route_points_{};
    std::array<std::array<lv_point_precise_t, 2>, 3> grid_points_{};
    std::array<lv_point_precise_t, 6> arrow_points_{};
    std::array<lv_point_precise_t, 3> tip_points_{};
    std::optional<bool> light_;
    std::optional<Layout> layout_;
    int map_width_{};
    int map_height_{};
};

}  // namespace wristnav::sim
#endif
