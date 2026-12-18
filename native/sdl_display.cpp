#include "sdl_display.hpp"

#include <algorithm>
#include <stdexcept>

namespace wristnav::sim {

SdlDisplay::SdlDisplay(bool hidden) : pixels_(kDesktopWidth * kDesktopHeight) {
    window_.reset(SDL_CreateWindow("WristNav OS Native 0.0.3.2",
        SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, kDesktopWidth, kDesktopHeight,
        hidden ? SDL_WINDOW_HIDDEN : SDL_WINDOW_SHOWN));
    if (!window_) throw std::runtime_error(SDL_GetError());
    renderer_.reset(SDL_CreateRenderer(window_.get(), -1, SDL_RENDERER_SOFTWARE));
    if (!renderer_) throw std::runtime_error(SDL_GetError());
    texture_.reset(SDL_CreateTexture(renderer_.get(), SDL_PIXELFORMAT_XRGB8888,
                                    SDL_TEXTUREACCESS_STREAMING, kDesktopWidth, kDesktopHeight));
    if (!texture_) throw std::runtime_error(SDL_GetError());

    display_.reset(lv_display_create(kDesktopWidth, kDesktopHeight));
    if (!display_) throw std::runtime_error("Could not create LVGL display");
    lv_display_set_color_format(display_.get(), LV_COLOR_FORMAT_XRGB8888);
    lv_display_set_buffers(display_.get(), pixels_.data(), nullptr,
                           static_cast<uint32_t>(framebuffer_bytes()), LV_DISPLAY_RENDER_MODE_FULL);
    lv_display_set_user_data(display_.get(), this);
    lv_display_set_flush_cb(display_.get(), flush);

    input_.reset(lv_indev_create());
    if (!input_) throw std::runtime_error("Could not create LVGL pointer");
    lv_indev_set_type(input_.get(), LV_INDEV_TYPE_POINTER);
    lv_indev_set_display(input_.get(), display_.get());
    lv_indev_set_user_data(input_.get(), this);
    lv_indev_set_read_cb(input_.get(), read_pointer);
    lv_indev_set_mode(input_.get(), LV_INDEV_MODE_EVENT);
}

lv_obj_t* SdlDisplay::screen() const {
    return lv_display_get_screen_active(display_.get());
}

void SdlDisplay::flush(lv_display_t* display, const lv_area_t*, std::uint8_t* pixels) {
    auto& host = *static_cast<SdlDisplay*>(lv_display_get_user_data(display));
    if (SDL_UpdateTexture(host.texture_.get(), nullptr, pixels, kDesktopWidth * 4) != 0 ||
        SDL_RenderClear(host.renderer_.get()) != 0 ||
        SDL_RenderCopy(host.renderer_.get(), host.texture_.get(), nullptr, nullptr) != 0) {
        SDL_Log("WristNav SDL frame failed: %s", SDL_GetError());
    } else {
        SDL_RenderPresent(host.renderer_.get());
    }
    lv_display_flush_ready(display);
}

void SdlDisplay::read_pointer(lv_indev_t* input, lv_indev_data_t* data) {
    const auto& host = *static_cast<SdlDisplay*>(lv_indev_get_user_data(input));
    data->point = host.pointer_;
    data->state = host.pressed_ ? LV_INDEV_STATE_PRESSED : LV_INDEV_STATE_RELEASED;
}

void SdlDisplay::process_pointer(const SDL_Event& event) {
    switch (event.type) {
        case SDL_MOUSEBUTTONDOWN:
        case SDL_MOUSEBUTTONUP:
            if (event.button.which == SDL_TOUCH_MOUSEID || event.button.button != SDL_BUTTON_LEFT) return;
            pointer_ = {event.button.x, event.button.y};
            pressed_ = event.type == SDL_MOUSEBUTTONDOWN;
            break;
        case SDL_MOUSEMOTION:
            if (event.motion.which == SDL_TOUCH_MOUSEID) return;
            pointer_ = {event.motion.x, event.motion.y};
            break;
        case SDL_FINGERDOWN: case SDL_FINGERUP: case SDL_FINGERMOTION:
            pointer_ = {
                std::clamp(static_cast<int>(event.tfinger.x * kDesktopWidth), 0, kDesktopWidth - 1),
                std::clamp(static_cast<int>(event.tfinger.y * kDesktopHeight), 0, kDesktopHeight - 1)
            };
            if (event.type != SDL_FINGERMOTION) pressed_ = event.type == SDL_FINGERDOWN;
            break;
        default: return;
    }
    lv_indev_read(input_.get());
}

void SdlDisplay::capture(const std::filesystem::path& path) {
    lv_refr_now(display_.get());
    std::unique_ptr<SDL_Surface, decltype(&SDL_FreeSurface)> surface(
        SDL_CreateRGBSurfaceWithFormatFrom(pixels_.data(), kDesktopWidth, kDesktopHeight, 32,
                                          kDesktopWidth * 4, SDL_PIXELFORMAT_XRGB8888),
        SDL_FreeSurface);
    if (!surface || SDL_SaveBMP(surface.get(), path.u8string().c_str()) != 0)
        throw std::runtime_error(SDL_GetError());
}

}  // namespace wristnav::sim
