#include "renderer.hpp"
#include "map_projection.hpp"

#include <cmath>
#include <cstdio>

namespace wristnav::sim {
namespace {
constexpr unsigned mint = 0x86f3ce;
constexpr unsigned ink = 0x101719;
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

lv_obj_t* panel(lv_obj_t* parent, int x, int y, int w, int h, unsigned color, int radius = 0) {
    auto* obj = lv_obj_create(parent);
    lv_obj_remove_style_all(obj);
    lv_obj_set_scrollable(obj, false);
    lv_obj_set_clickable(obj, false);
    lv_obj_set_pos(obj, x, y);
    lv_obj_set_size(obj, w, h);
    lv_obj_set_style_radius(obj, radius, 0);
    lv_obj_set_style_bg_color(obj, lv_color_hex(color), 0);
    lv_obj_set_style_bg_opa(obj, LV_OPA_COVER, 0);
    return obj;
}

void paint(lv_obj_t* obj, unsigned color) {
    if (lv_obj_get_style_bg_color(obj, LV_PART_MAIN).red != lv_color_hex(color).red
        || lv_obj_get_style_bg_color(obj, LV_PART_MAIN).green != lv_color_hex(color).green
        || lv_obj_get_style_bg_color(obj, LV_PART_MAIN).blue != lv_color_hex(color).blue) {
        lv_obj_set_style_bg_color(obj, lv_color_hex(color), 0);
    }
}

void tint(lv_obj_t* obj, unsigned color) {
    lv_obj_set_style_text_color(obj, lv_color_hex(color), 0);
}

void text(lv_obj_t* obj, const char* value) {
    if (std::string_view(lv_label_get_text(obj)) != value) lv_label_set_text(obj, value);
}

lv_obj_t* label(lv_obj_t* parent, const lv_font_t* font, const char* value,
                int x, int y, int w, unsigned color, bool center = false) {
    auto* obj = lv_label_create(parent);
    lv_obj_set_style_text_font(obj, font, 0);
    tint(obj, color);
    lv_obj_set_pos(obj, x, y);
    lv_obj_set_width(obj, w);
    lv_obj_set_style_text_align(obj, center ? LV_TEXT_ALIGN_CENTER : LV_TEXT_ALIGN_LEFT, 0);
    lv_label_set_text(obj, value);
    return obj;
}

void visible(lv_obj_t* obj, bool show) {
    lv_obj_set_hidden(obj, !show);
}

lv_obj_t* line(lv_obj_t* parent, int x, int y, int width, unsigned color) {
    auto* obj = lv_line_create(parent);
    lv_obj_set_pos(obj, x, y);
    lv_obj_set_style_line_width(obj, width, 0);
    lv_obj_set_style_line_rounded(obj, true, 0);
    lv_obj_set_style_line_color(obj, lv_color_hex(color), 0);
    return obj;
}

void date_text(char* buffer, unsigned minute) {
    std::snprintf(buffer, 16, "%02u:%02u", (minute / 60) % 24, minute % 60);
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

Renderer::Renderer(lv_obj_t* root, Fonts fonts, OnAction callback, void* context)
    : fonts_(fonts), callback_(callback), context_(context) {
    lv_obj_remove_style_all(root);
    lv_obj_set_style_bg_color(root, lv_color_hex(0x0b1012), 0);
    lv_obj_set_style_bg_opa(root, LV_OPA_COVER, 0);
    lv_obj_set_scrollable(root, false);
    auto* brand = panel(root, 18, 13, 32, 30, mint, 9);
    label(brand, fonts_.title, "W", 0, 2, 32, ink, true);
    label(root, fonts_.title, "WristNav OS", 62, 9, 420, white);
    label(root, fonts_.small, u8"V0.0.3.2  ·  Mô phỏng cục bộ", 611, 19, 210, mint);

    auto* stage = panel(root, 14, 54, 420, 481, 0x142422, 16);
    label(stage, fonts_.body, "Redmi Watch 5 Active", 17, 10, 385, white);
    label(stage, fonts_.small, u8"M2351W1  ·  320 × 385 px", 17, 32, 385, muted);
    panel(stage, 95, 53, 230, 421, 0x242d2e, 35);
    case_ = panel(stage, 35, 53, 350, 415, 0x333f3f, 50);
    lv_obj_set_style_border_width(case_, 2, 0);
    lv_obj_set_style_border_color(case_, lv_color_hex(0x5a6767), 0);
    // The watch is independent of the shell border and its content coordinates.
    watch_ = panel(stage, 50, 68, kWatchWidth, kWatchHeight, dark.background, 36);
    lv_obj_set_style_clip_corner(watch_, true, 0);
    panel(stage, 385, 142, 9, 64, 0x7b8f89, 4);
    // A wider transparent target makes the side button practical on a touch display.
    auto* physical_hit = panel(stage, 373, 132, 38, 84, 0x7b8f89);
    lv_obj_set_style_bg_opa(physical_hit, LV_OPA_TRANSP, 0);
    bind(physical_hit, Action::physical);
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
    bind(map_, Action::map_touch);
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
    bind(watch_, Action::touch);

    auto* controls = panel(root, 447, 54, 379, 481, ink, 16);
    label(controls, fonts_.title, u8"Điều khiển mô phỏng", 14, 10, 351, white);
    label(controls, fonts_.small, u8"Giao diện đồng hồ", 14, 46, 349, muted);
    add_button(controls, Action::light, u8"Sáng", 14, 65, 109);
    add_button(controls, Action::dark, u8"Tối", 133, 65, 110);
    add_button(controls, Action::automatic, u8"Tự động", 253, 65, 110);
    add_button(controls, Action::change_hour, u8"Đổi giờ ngày/đêm", 14, 104, 153);
    clock_control_ = label(controls, fonts_.small, "", 181, 111, 182, muted);

    label(controls, fonts_.small, u8"Chỉ dẫn tiếp theo", 14, 148, 349, muted);
    add_button(controls, Action::left, u8"Rẽ trái", 14, 167, 66);
    add_button(controls, Action::right, u8"Rẽ phải", 85, 167, 66);
    add_button(controls, Action::straight, u8"Đi thẳng", 156, 167, 66);
    add_button(controls, Action::uturn, u8"Quay đầu", 227, 167, 66);
    add_button(controls, Action::roundabout, u8"Vòng xoay", 298, 167, 65);

    label(controls, fonts_.small, u8"Trạng thái dẫn đường", 14, 208, 349, muted);
    add_button(controls, Action::navigate, u8"Dẫn đường", 14, 228, 109);
    add_button(controls, Action::gps, u8"Mất GPS", 133, 228, 110);
    add_button(controls, Action::offline, u8"Mất kết nối", 253, 228, 110);
    add_button(controls, Action::reroute, u8"Tính lại tuyến", 14, 265, 109);
    add_button(controls, Action::arrive, u8"Đến nơi", 133, 265, 110);
    add_button(controls, Action::expire, u8"Hết hạn", 253, 265, 110);

    progress_label_ = label(controls, fonts_.small, "", 14, 310, 349, muted);
    progress_bar_ = lv_bar_create(controls);
    lv_obj_set_pos(progress_bar_, 14, 334);
    lv_obj_set_size(progress_bar_, 349, 8);
    lv_obj_set_style_bg_color(progress_bar_, lv_color_hex(0x354342), LV_PART_MAIN);
    lv_obj_set_style_bg_color(progress_bar_, lv_color_hex(mint), LV_PART_INDICATOR);
    add_button(controls, Action::playback, u8"Chạy tuyến", 14, 354, 109);
    playback_label_ = bindings_[static_cast<unsigned>(Action::playback)].label;
    add_button(controls, Action::advance, u8"Tiến +5%", 133, 354, 110);
    add_button(controls, Action::reset, u8"Đặt lại", 253, 354, 110);
    add_button(controls, Action::toggle_layout, "Map Focus", 14, 402, 109);
    add_button(controls, Action::stationary, u8"Dừng xe", 133, 402, 110);
    add_button(controls, Action::vibrate, u8"Thử rung", 253, 402, 110);
    label(controls, fonts_.small, u8"Chạm sơ đồ: đổi bố cục · Chạm ngoài sơ đồ: đổi mặt", 14, 439, 349, muted);
    feedback_ = label(controls, fonts_.small, "", 14, 460, 347, mint);
    label(root, fonts_.small, u8"F3.2.1  ·  Sơ đồ tuyến mô phỏng", 16, 548, 808, muted);
}

void Renderer::dispatch(lv_event_t* event) {
    auto& binding = *static_cast<Binding*>(lv_event_get_user_data(event));
    binding.owner->callback_(binding.owner->context_, binding.action);
}

void Renderer::bind(lv_obj_t* object, Action action, lv_obj_t* caption) {
    const auto index = static_cast<std::size_t>(action);
    bindings_[index] = {this, action, caption};
    buttons_[index] = object;
    lv_obj_set_clickable(object, true);
    lv_obj_add_event_cb(object, dispatch, LV_EVENT_CLICKED, &bindings_[index]);
}

void Renderer::add_button(lv_obj_t* parent, Action action, const char* value, int x, int y, int width) {
    auto* obj = panel(parent, x, y, width, 31, 0x1b292b, 7);
    auto* caption = label(obj, fonts_.small, value, 0, 0, width, white, true);
    lv_obj_center(caption);
    lv_obj_set_clickable(caption, false);
    bind(obj, action, caption);
}

lv_obj_t* Renderer::button(Action action) const {
    return buttons_[static_cast<std::size_t>(action)];
}

void Renderer::apply_theme(bool light) {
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

void Renderer::apply_layout(Layout layout) {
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

void Renderer::draw_route(const Route& route, const Guidance& guidance) {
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
    std::snprintf(scale, sizeof scale, u8"Heading Up · %.1f×", frame.zoom);
    text(map_label_, scale);
}

void Renderer::render(const View& view) {
    apply_layout(view.layout);
    apply_theme(view.light);
    const auto palette = view.light ? day : dark;
    for (const auto action : {Action::light, Action::dark, Action::automatic}) {
        const auto selected = action == (view.theme == Theme::light ? Action::light
                                       : view.theme == Theme::dark ? Action::dark : Action::automatic);
        paint(button(action), selected ? 0x24483c : 0x1b292b);
    }
    const auto casing = view.vibrating ? mint : 0x5a6767;
    lv_obj_set_style_border_color(case_, lv_color_hex(casing), 0);
    text(feedback_, view.vibrating ? u8"Đang rung mô phỏng" : "");
    text(playback_label_, view.playing ? u8"Tạm dừng" : u8"Chạy tuyến");
    text(bindings_[static_cast<std::size_t>(Action::toggle_layout)].label,
         view.layout == Layout::map_focus ? "Standard" : "Map Focus");
    text(bindings_[static_cast<std::size_t>(Action::stationary)].label,
         view.stationary ? u8"Đi tiếp" : u8"Dừng xe");
    paint(button(Action::stationary), view.stationary ? 0x24483c : 0x1b292b);
    lv_bar_set_value(progress_bar_, static_cast<int32_t>(view.progress / 10), LV_ANIM_OFF);

    char clock_value[16];
    char buffer[64];
    date_text(clock_value, view.minute);
    text(status_time_, clock_value);
    text(clock_time_, clock_value);
    std::snprintf(buffer, sizeof buffer, u8"Giờ mô phỏng %s", clock_value);
    text(clock_control_, buffer);
    std::snprintf(buffer, sizeof buffer, u8"Tiến độ tuyến  ·  %u%%", view.progress / 10);
    text(progress_label_, buffer);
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
    const auto scale = view.layout == Layout::map_focus ? 0.66 : 1.0;
    const auto resize = [scale](lv_point_precise_t point) -> lv_point_precise_t {
        return {static_cast<lv_value_precise_t>(point.x * scale),
                static_cast<lv_value_precise_t>(point.y * scale)};
    };
    for (std::size_t i = 0; i < arrow_points_.size(); ++i) arrow_points_[i] = resize(arrows[index][i]);
    for (std::size_t i = 0; i < tip_points_.size(); ++i) tip_points_[i] = resize(tips[index][i]);
    lv_line_set_points(arrow_, arrow_points_.data(), static_cast<uint32_t>(arrow_points_.size()));
    lv_line_set_points(arrow_tip_, tip_points_.data(), static_cast<uint32_t>(tip_points_.size()));
    draw_route(view.route, guidance);
}

}  // namespace wristnav::sim
