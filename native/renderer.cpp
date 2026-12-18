#include "renderer.hpp"
#include "lvgl_view.hpp"

namespace wristnav::sim {
using namespace ui;
namespace {
constexpr unsigned mint = 0x86f3ce;
constexpr unsigned ink = 0x101719;
constexpr unsigned white = 0xedf5f2;
constexpr unsigned muted = 0xa3b4af;
}  // namespace

Renderer::Renderer(lv_obj_t* root, Fonts fonts, OnAction callback, void* context)
    : fonts_(fonts), callback_(callback), context_(context) {
    lv_obj_remove_style_all(root);
    lv_obj_set_style_bg_color(root, lv_color_hex(0x0b1012), 0);
    lv_obj_set_style_bg_opa(root, LV_OPA_COVER, 0);
    ui::scrollable(root, false);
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
    watch_view_.create(stage, 50, 68, fonts_, callback_, context_);
    panel(stage, 385, 142, 9, 64, 0x7b8f89, 4);
    // A wider transparent target makes the side button practical on a touch display.
    auto* physical_hit = panel(stage, 373, 132, 38, 84, 0x7b8f89);
    lv_obj_set_style_bg_opa(physical_hit, LV_OPA_TRANSP, 0);
    bind(physical_hit, Action::physical);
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
    ui::clickable(object, true);
    lv_obj_add_event_cb(object, dispatch, LV_EVENT_CLICKED, &bindings_[index]);
}

void Renderer::add_button(lv_obj_t* parent, Action action, const char* value, int x, int y, int width) {
    auto* obj = panel(parent, x, y, width, 31, 0x1b292b, 7);
    auto* caption = label(obj, fonts_.small, value, 0, 0, width, white, true);
    lv_obj_center(caption);
    ui::clickable(caption, false);
    bind(obj, action, caption);
}

lv_obj_t* Renderer::button(Action action) const {
    if (auto* view_button = watch_view_.button(action)) return view_button;
    return buttons_[static_cast<std::size_t>(action)];
}

void Renderer::render(const View& view) {
    watch_view_.render(view);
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
    std::snprintf(buffer, sizeof buffer, u8"Giờ mô phỏng %s", clock_value);
    text(clock_control_, buffer);
    std::snprintf(buffer, sizeof buffer, u8"Tiến độ tuyến  ·  %u%%", view.progress / 10);
    text(progress_label_, buffer);
}

}  // namespace wristnav::sim
