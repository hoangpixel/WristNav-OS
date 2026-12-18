#ifndef WRISTNAV_SIM_RENDERER_HPP
#define WRISTNAV_SIM_RENDERER_HPP

#include "watch_renderer.hpp"

namespace wristnav::sim {

inline constexpr int kDesktopWidth = 840;
inline constexpr int kDesktopHeight = 575;
class Renderer {
public:
    using OnAction = void (*)(void*, Action);

    Renderer(lv_obj_t* root, Fonts fonts, OnAction callback, void* context);
    void render(const View& view);
    [[nodiscard]] lv_obj_t* button(Action action) const;
    [[nodiscard]] lv_obj_t* watch() const { return watch_view_.watch(); }
    [[nodiscard]] lv_obj_t* street() const { return watch_view_.street(); }
    [[nodiscard]] lv_obj_t* map() const { return watch_view_.map(); }
    [[nodiscard]] lv_obj_t* distance() const { return watch_view_.distance(); }
    [[nodiscard]] lv_obj_t* eta() const { return watch_view_.eta(); }
    [[nodiscard]] lv_obj_t* warning() const { return watch_view_.warning(); }
    [[nodiscard]] lv_obj_t* clock_face() const { return watch_view_.clock_face(); }

private:
    struct Binding { Renderer* owner{}; Action action{}; lv_obj_t* label{}; };
    static void dispatch(lv_event_t* event);
    void add_button(lv_obj_t* parent, Action action, const char* text, int x, int y, int width);
    void bind(lv_obj_t* object, Action action, lv_obj_t* label = nullptr);
    Fonts fonts_;
    OnAction callback_;
    void* context_;
    std::array<Binding, static_cast<std::size_t>(Action::count)> bindings_{};
    std::array<lv_obj_t*, static_cast<std::size_t>(Action::count)> buttons_{};
    lv_obj_t* case_{};
    WatchRenderer watch_view_;
    lv_obj_t* clock_control_{};
    lv_obj_t* playback_label_{};
    lv_obj_t* progress_bar_{};
    lv_obj_t* progress_label_{};
    lv_obj_t* feedback_{};
};

}  // namespace wristnav::sim
#endif
