#include "watch_renderer.hpp"
#include "lvgl_view.hpp"
#include "map_projection.hpp"

#include <cstdio>

namespace wristnav::sim {
using namespace ui;
namespace {
constexpr unsigned mint = 0x86f3ce;
constexpr unsigned white = 0xedf5f2;
constexpr unsigned muted = 0xa3b4af;
struct Palette {
    unsigned background, text, subdued, accent, map, roads, traveled, warning;
};
constexpr Palette dark{0x080e10, 0xf2f8f6, 0xa6b9b2, mint, 0x142326, 0x2f4143, 0x899a95, 0xffd495};
constexpr Palette day{0xffffff, 0x101412, 0x33453c, 0x07553d, 0xf0f6f3, 0xbecec6, 0x65746c, 0x753903};

constexpr const char* maneuvers[] = {
    u8"Rẽ trái", u8"Rẽ phải", u8"Đi thẳng", u8"Quay đầu", u8"Vào vòng xuyến"
};
constexpr lv_point_precise_t arrows[5][6] = {
    {{54,74},{54,42},{47,34},{22,34},{22,34},{22,34}},
    {{25,74},{25,42},{32,34},{58,34},{58,34},{58,34}},
    {{40,75},{40,57},{40,41},{40,18},{40,18},{40,18}},
    {{25,74},{25,37},{37,24},{55,24},{64,37},{64,63}},
    {{40,76},{22,59},{21,42},{30,27},{48,26},{62,41}}
};
constexpr lv_point_precise_t tips[5][3] = {
    {{36,21},{22,34},{36,47}}, {{44,21},{58,34},{44,47}},
    {{26,32},{40,18},{54,32}}, {{51,51},{64,64},{75,51}},
    {{62,26},{62,43},{46,42}}
};
constexpr lv_point_precise_t position_arrow[] = {{4,14},{10,3},{16,14},{10,11},{4,14}};

void visible(lv_obj_t* obj, bool show) {
    ui::hidden(obj, !show);
}

lv_obj_t* line(lv_obj_t* parent, int x, int y, int width, unsigned color) {
    auto* obj = lv_line_create(parent);
    lv_obj_set_pos(obj, x, y);
    lv_obj_set_style_line_width(obj, width, 0);
    lv_obj_set_style_line_rounded(obj, true, 0);
    lv_obj_set_style_line_color(obj, lv_color_hex(color), 0);
    return obj;
}
void distance_text(char* buffer, std::uint32_t mm) {
    if (mm >= 1000000) {
        const auto tenths = (mm + 50000) / 100000;
        std::snprintf(buffer, 24, "%u,%u km", tenths / 10, tenths % 10);
    } else {
        std::snprintf(buffer, 24, "%u m", (mm + 500) / 1000);
    }
}

const char* status_message(Status status) {
    switch (status) {
        case Status::waiting: return u8"Đang chờ chỉ dẫn";
        case Status::offline: return u8"Mất kết nối";
        case Status::gps: return u8"Mất tín hiệu GPS";
        case Status::rerouting: return u8"Đang tính lại tuyến";
        case Status::arrived: return u8"Đã đến nơi";
        case Status::expired: return u8"Chỉ dẫn hết hạn";
        case Status::navigation: return "";
    }
    return "";
}
}  // namespace


void WatchRenderer::create(lv_obj_t* parent, int x, int y, Fonts fonts, OnAction callback, void* context) {
    fonts_ = fonts;
    callback_ = callback;
    context_ = context;
    watch_ = panel(parent, x, y, kWatchWidth, kWatchHeight, dark.background, 36);
    lv_obj_set_style_clip_corner(watch_, true, 0);
    status_time_ = label(watch_, fonts_.small, "", 20, 12, 75, muted);
    battery_ = label(watch_, fonts_.small, u8"Pin 78%", 248, 12, 56, muted);

    guidance_ = panel(watch_, 0, 36, 320, 349, dark.background);
    lv_obj_set_style_bg_opa(guidance_, LV_OPA_TRANSP, 0);
    maneuver_ = label(guidance_, fonts_.body, "", 119, 19, 184, mint);
    distance_ = label(guidance_, fonts_.large, "", 114, 42, 195, white);
    arrow_ = line(guidance_, 19, 5, 7, mint);
    arrow_tip_ = line(guidance_, 19, 5, 7, mint);
    street_ = label(guidance_, fonts_.body, "", 18, 98, 284, white);
    lv_obj_set_height(street_, 2 * lv_font_get_line_height(fonts_.body) + 2);
    lv_obj_set_style_text_line_space(street_, 2, 0);
    lv_label_set_long_mode(street_, LV_LABEL_LONG_MODE_DOTS);
    map_ = panel(guidance_, 18, 129, 284, 153, dark.map, 12);
    lv_obj_set_style_clip_corner(map_, true, 0);
    for (auto*& road : roads_) road = line(map_, 0, 0, 1, dark.roads);
    for (auto*& segment : route_lines_) segment = line(map_, 0, 0, 4, dark.accent);
    map_label_ = label(map_, fonts_.small, "", 8, 5, 160, muted);
    marker_ = panel(map_, 0, 0, 22, 22, dark.background, LV_RADIUS_CIRCLE);
    lv_obj_set_style_border_width(marker_, 1, 0);
    position_arrow_ = line(marker_, 0, 1, 2, dark.accent);
    lv_line_set_points(position_arrow_, position_arrow, 5);
    ui::clickable(map_, true);
    lv_obj_add_event_cb(map_, dispatch, LV_EVENT_CLICKED, this);
    speed_label_ = label(guidance_, fonts_.small, u8"Tốc độ", 17, 278, 95, muted, true);
    remaining_label_ = label(guidance_, fonts_.small, u8"Còn lại", 113, 278, 94, muted, true);
    eta_label_ = label(guidance_, fonts_.small, "ETA", 208, 278, 95, muted, true);
    speed_ = label(guidance_, fonts_.body, "", 17, 298, 95, white, true);
    remaining_ = label(guidance_, fonts_.body, "", 113, 298, 94, white, true);
    eta_ = label(guidance_, fonts_.body, "", 208, 298, 95, white, true);

    clock_ = panel(watch_, 0, 36, 320, 349, dark.background);
    lv_obj_set_style_bg_opa(clock_, LV_OPA_TRANSP, 0);
    clock_mark_ = label(clock_, fonts_.title, "W", 0, 62, 320, mint, true);
    clock_time_ = label(clock_, fonts_.large, "", 0, 106, 320, white, true);
    clock_hint_ = label(clock_, fonts_.body, u8"Chạm để mở dẫn đường", 0, 176, 320, muted, true);
    message_ = label(watch_, fonts_.title, "", 16, 151, 288, mint, true);
    message_hint_ = label(watch_, fonts_.small, "", 22, 218, 276, muted, true);
    ui::clickable(watch_, true);
    lv_obj_add_event_cb(watch_, dispatch, LV_EVENT_CLICKED, this);
}

void WatchRenderer::dispatch(lv_event_t* event) {
    auto* view = static_cast<WatchRenderer*>(lv_event_get_user_data(event));
    auto* target = lv_event_get_target(event);
    view->callback_(view->context_, target == view->map_ ? Action::map_touch : Action::touch);
}

lv_obj_t* WatchRenderer::button(Action action) const {
    if (action == Action::map_touch) return map_;
    if (action == Action::touch) return watch_;
    return nullptr;
}

void WatchRenderer::apply_theme(bool light) {
    if (light_ == light) return;
    light_ = light;
    const auto theme = light ? day : dark;
    paint(watch_, theme.background);
    paint(map_, theme.map);
    paint(marker_, theme.background);
    for (auto* element : {street_, distance_, speed_, remaining_, eta_, clock_time_}) tint(element, theme.text);
    for (auto* element : {battery_, status_time_, speed_label_, remaining_label_, eta_label_, clock_hint_, message_hint_})
        tint(element, theme.subdued);
    for (auto* element : {maneuver_, clock_mark_}) tint(element, theme.accent);
    tint(map_label_, theme.subdued);
    for (auto* element : {arrow_, arrow_tip_, position_arrow_})
        lv_obj_set_style_line_color(element, lv_color_hex(theme.accent), 0);
    lv_obj_set_style_border_color(marker_, lv_color_hex(theme.accent), 0);
    for (auto* road : roads_) lv_obj_set_style_line_color(road, lv_color_hex(theme.roads), 0);
}

void WatchRenderer::apply_layout(Layout layout) {
    if (layout_ == layout) return;
    layout_ = layout;
    const bool focus = layout == Layout::map_focus;
    lv_obj_set_pos(maneuver_, focus ? 62 : 110, focus ? 0 : 5);
    lv_obj_set_pos(distance_, focus ? 62 : 106, focus ? 17 : 20);
    lv_obj_set_style_text_font(distance_, focus ? fonts_.title : fonts_.large, 0);
    lv_obj_set_pos(arrow_, focus ? 9 : 15, focus ? -4 : -7);
    lv_obj_set_pos(arrow_tip_, focus ? 9 : 15, focus ? -4 : -7);
    lv_obj_set_y(street_, 77);
    visible(street_, !focus);
    map_width_ = focus ? 304 : 284;
    map_height_ = focus ? 239 : 154;
    lv_obj_set_pos(map_, focus ? 8 : 18, focus ? 55 : 127);
    lv_obj_set_size(map_, map_width_, map_height_);
    for (std::size_t i = 0; i < roads_.size(); ++i) {
        const auto band = static_cast<lv_value_precise_t>((i + 1) * map_height_ / 4);
        grid_points_[i] = {{{0, band}, {static_cast<lv_value_precise_t>(map_width_ - 1), band}}};
        lv_line_set_points(roads_[i], grid_points_[i].data(), 2);
    }
    visible(speed_label_, !focus);
    visible(speed_, !focus);
    for (auto* obj : {speed_label_, remaining_label_, eta_label_})
        lv_obj_set_y(obj, focus ? 300 : 288);
    for (auto* obj : {speed_, remaining_, eta_}) lv_obj_set_y(obj, focus ? 320 : 307);
    for (auto* obj : {remaining_label_, remaining_}) {
        lv_obj_set_x(obj, focus ? 18 : 113);
        lv_obj_set_width(obj, focus ? 142 : 94);
    }
    for (auto* obj : {eta_label_, eta_}) {
        lv_obj_set_x(obj, focus ? 160 : 208);
        lv_obj_set_width(obj, focus ? 142 : 95);
    }
}

void WatchRenderer::draw_route(const Route& route, const Guidance& guidance) {
    const auto frame = project_route(route, guidance.progress_permille, guidance.turn_distance_mm,
                                     map_width_, map_height_);
    const auto palette = light_.value_or(false) ? day : dark;
    for (std::size_t i = 0; i < route_lines_.size(); ++i) {
        auto* object = route_lines_[i];
        visible(object, i < frame.segment_count);
        if (i >= frame.segment_count) continue;
        const auto& segment = frame.segments[i];
        const auto convert = [](Point p) -> lv_point_precise_t {
            return {static_cast<lv_value_precise_t>(p.x), static_cast<lv_value_precise_t>(p.y)};
        };
        route_points_[i] = {{convert(segment.from), convert(segment.to)}};
        lv_line_set_points(object, route_points_[i].data(), 2);
        lv_obj_set_style_line_color(object, lv_color_hex(segment.traveled ? palette.traveled : palette.accent), 0);
    }
    lv_obj_set_pos(marker_, frame.marker.x - 11, frame.marker.y - 11);
    char scale[40];
    const auto tenths = static_cast<unsigned>(frame.zoom * 10 + 0.5);
    std::snprintf(scale, sizeof scale, u8"Heading Up · %u.%u×", tenths / 10, tenths % 10);
    text(map_label_, scale);
}

void WatchRenderer::render(const View& view) {
    apply_layout(view.layout);
    apply_theme(view.light);
    const auto palette = view.light ? day : dark;
    char clock_value[16];
    char buffer[64];
    date_text(clock_value, view.minute);
    text(status_time_, clock_value);
    text(clock_time_, clock_value);
    const bool active = view.navigation.guidance.has_value();
    visible(clock_, view.clock);
    visible(guidance_, !view.clock && active);
    visible(message_, !view.clock && !active);
    visible(message_hint_, !view.clock && !active);
    if (!active) {
        text(street_, "");
        text(distance_, "");
        text(message_, status_message(view.navigation.status));
        text(message_hint_, view.navigation.status == Status::arrived
            ? u8"Hành trình mô phỏng đã hoàn tất."
            : u8"Đang chờ chỉ dẫn còn hiệu lực.");
        tint(message_, view.navigation.status == Status::arrived ? palette.accent : palette.warning);
        return;
    }
    const auto& guidance = *view.navigation.guidance;
    const auto index = static_cast<unsigned>(guidance.maneuver);
    text(maneuver_, maneuvers[index]);
    text(street_, guidance.street().data());
    distance_text(buffer, guidance.turn_distance_mm);
    text(distance_, buffer);
    std::snprintf(buffer, sizeof buffer, "%u km/h", static_cast<unsigned>(guidance.speed_kmh));
    text(speed_, buffer);
    distance_text(buffer, guidance.remaining_mm);
    text(remaining_, buffer);
    if (guidance.eta_ms) date_text(clock_value, view.minute + *guidance.eta_ms / 60000);
    text(eta_, guidance.eta_ms ? clock_value : "—");
    const auto scale = view.layout == Layout::map_focus ? 66 : 100;
    const auto resize = [scale](lv_point_precise_t point) -> lv_point_precise_t {
        return {static_cast<lv_value_precise_t>(point.x * scale / 100),
                static_cast<lv_value_precise_t>(point.y * scale / 100)};
    };
    for (std::size_t i = 0; i < arrow_points_.size(); ++i) arrow_points_[i] = resize(arrows[index][i]);
    for (std::size_t i = 0; i < tip_points_.size(); ++i) tip_points_[i] = resize(tips[index][i]);
    lv_line_set_points(arrow_, arrow_points_.data(), static_cast<uint32_t>(arrow_points_.size()));
    lv_line_set_points(arrow_tip_, tip_points_.data(), static_cast<uint32_t>(tip_points_.size()));
    draw_route(view.route, guidance);
}

}  // namespace wristnav::sim
