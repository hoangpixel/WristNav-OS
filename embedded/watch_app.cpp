#include "watch_app.hpp"

namespace wristnav::embedded {

WatchApp::WatchApp(Ports ports, sim::Fonts fonts, std::uint16_t* pixels, unsigned bytes)
    : ports_(ports), start_(ports.now_ms(ports.context)), now_(start_), next_view_(start_),
      model_(start_, 12 * 60), display_(lv_display_create(sim::kWatchWidth, sim::kWatchHeight)),
      input_(lv_indev_create()) {
    lv_display_set_color_format(display_, LV_COLOR_FORMAT_RGB565);
    lv_display_set_user_data(display_, this);
    lv_display_set_flush_cb(display_, flush);
    lv_display_set_buffers(display_, pixels, nullptr, bytes, LV_DISPLAY_RENDER_MODE_PARTIAL);

    lv_indev_set_display(input_, display_);
    lv_indev_set_type(input_, LV_INDEV_TYPE_POINTER);
    lv_indev_set_user_data(input_, this);
    lv_indev_set_read_cb(input_, read_touch);

    auto* screen = lv_display_get_screen_active(display_);
    lv_obj_remove_style_all(screen);
    lv_obj_set_style_bg_color(screen, lv_color_hex(0x080e10), 0);
    lv_obj_set_style_bg_opa(screen, LV_OPA_COVER, 0);
    renderer_.create(screen, 0, 0, fonts, handle_touch, this);
}

WatchApp::~WatchApp() {
    lv_indev_delete(input_);
    lv_display_delete(display_);
}

void WatchApp::flush(lv_display_t* display, const lv_area_t* area, std::uint8_t* pixels) {
    const auto& ports = static_cast<WatchApp*>(lv_display_get_user_data(display))->ports_;
    const int width = lv_area_get_width(area);
    ports.flush_rgb565(ports.context, {area->x1, area->y1, width, lv_area_get_height(area),
                       lv_draw_buf_width_to_stride(width, LV_COLOR_FORMAT_RGB565)}, pixels);
    lv_display_flush_ready(display);
}

void WatchApp::read_touch(lv_indev_t* input, lv_indev_data_t* data) {
    const auto& ports = static_cast<WatchApp*>(lv_indev_get_user_data(input))->ports_;
    const auto touch = ports.touch(ports.context);
    data->point = {touch.x, touch.y};
    data->state = touch.pressed ? LV_INDEV_STATE_PRESSED : LV_INDEV_STATE_RELEASED;
}

void WatchApp::handle_touch(void* context, sim::Action action) {
    auto& app = *static_cast<WatchApp*>(context);
    app.model_.command(action, app.now_);
    app.next_view_ = app.now_;
}

void WatchApp::step() {
    const auto now = ports_.now_ms(ports_.context);
    lv_tick_inc(static_cast<std::uint32_t>(now - now_));
    now_ = now;
    if (ports_.take_button_press(ports_.context)) handle_touch(this, sim::Action::physical);
    if (now_ >= next_view_) {
        next_view_ = now_ + 100;
        demo_.update(model_, now_ - start_, now_);
        const auto view = model_.view(now_);
        renderer_.render(view);
        if (view.vibrating != vibrating_) {
            vibrating_ = view.vibrating;
            ports_.vibrate(ports_.context, vibrating_);
        }
    }
    lv_timer_handler();
}

}  // namespace wristnav::embedded
