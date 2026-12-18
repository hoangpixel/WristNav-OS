#ifndef WRISTNAV_SIM_SDL_DISPLAY_HPP
#define WRISTNAV_SIM_SDL_DISPLAY_HPP

#include "renderer.hpp"
#include <SDL.h>
#include <filesystem>
#include <memory>
#include <vector>

namespace wristnav::sim {

class SdlDisplay {
public:
    explicit SdlDisplay(bool hidden);
    [[nodiscard]] lv_obj_t* screen() const;
    void process_pointer(const SDL_Event& event);
    void capture(const std::filesystem::path& path);
    [[nodiscard]] std::size_t framebuffer_bytes() const { return pixels_.size() * sizeof(std::uint32_t); }

private:
    static void flush(lv_display_t* display, const lv_area_t* area, std::uint8_t* pixels);
    static void read_pointer(lv_indev_t* input, lv_indev_data_t* data);

    std::unique_ptr<SDL_Window, decltype(&SDL_DestroyWindow)> window_{nullptr, SDL_DestroyWindow};
    std::unique_ptr<SDL_Renderer, decltype(&SDL_DestroyRenderer)> renderer_{nullptr, SDL_DestroyRenderer};
    std::unique_ptr<SDL_Texture, decltype(&SDL_DestroyTexture)> texture_{nullptr, SDL_DestroyTexture};
    std::vector<std::uint32_t> pixels_;
    std::unique_ptr<lv_display_t, decltype(&lv_display_delete)> display_{nullptr, lv_display_delete};
    std::unique_ptr<lv_indev_t, decltype(&lv_indev_delete)> input_{nullptr, lv_indev_delete};
    lv_point_t pointer_{};
    bool pressed_{};
};

}  // namespace wristnav::sim
#endif
