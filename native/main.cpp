#include "renderer.hpp"
#include "sdl_display.hpp"

#include <ctime>
#include <fstream>
#include <iostream>
#include <iterator>
#include <stdexcept>

namespace {
using namespace wristnav;
using namespace wristnav::sim;

struct Runtime {
    Runtime() {
        SDL_SetMainReady();
        if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_TIMER) != 0) throw std::runtime_error(SDL_GetError());
        lv_init();
        lv_tick_set_cb([]() -> std::uint32_t { return SDL_GetTicks(); });
    }
    ~Runtime() { lv_deinit(); SDL_Quit(); }
};

class FontStore {
public:
    FontStore(const std::filesystem::path& assets)
        : regular_(read(assets / "NotoSans-Regular.ttf")), bold_(read(assets / "NotoSans-Bold.ttf")),
          small_(make(regular_, 13), lv_tiny_ttf_destroy),
          body_(make(bold_, 17), lv_tiny_ttf_destroy),
          title_(make(bold_, 23), lv_tiny_ttf_destroy),
          large_(make(bold_, 43), lv_tiny_ttf_destroy) {}
    Fonts fonts() const { return {small_.get(), body_.get(), title_.get(), large_.get()}; }
private:
    static std::vector<char> read(const std::filesystem::path& file) {
        std::ifstream stream(file, std::ios::binary);
        if (!stream) throw std::runtime_error("Cannot open font: " + file.u8string());
        return {std::istreambuf_iterator<char>(stream), std::istreambuf_iterator<char>()};
    }
    static lv_font_t* make(const std::vector<char>& data, int size) {
        auto* font = lv_tiny_ttf_create_data(data.data(), data.size(), size);
        if (!font) throw std::runtime_error("Cannot load Noto Sans via LVGL");
        return font;
    }
    std::vector<char> regular_, bold_;
    std::unique_ptr<lv_font_t, decltype(&lv_tiny_ttf_destroy)> small_, body_, title_, large_;
};

unsigned local_minute() {
    const std::time_t now = std::time(nullptr);
    const auto* local = std::localtime(&now);
    return local ? static_cast<unsigned>(local->tm_hour * 60 + local->tm_min) : 12 * 60;
}

struct Session {
    Model model;
    Milliseconds now;
    static void run(void* context, Action action) {
        auto& session = *static_cast<Session*>(context);
        session.model.command(action, session.now);
    }
};

void require(bool condition, const char* message) {
    if (!condition) throw std::runtime_error(message);
}

void verify_vietnamese(Fonts fonts) {
    constexpr char32_t letters[] = U"ÀÁÂÃÈÉÊÌÍÒÓÔÕÙÚÝàáâãèéêìíòóôõùúýĂăĐđĨĩŨũƠơƯư";
    for (auto* font : {fonts.small, fonts.body, fonts.title, fonts.large}) {
        lv_font_glyph_dsc_t glyph{};
        for (const auto letter : letters) {
            if (letter) require(lv_font_get_glyph_dsc(font, &glyph, letter, 0) && !glyph.is_placeholder, "Missing Vietnamese glyph");
        }
        for (char32_t letter = 0x1ea0; letter <= 0x1ef9; ++letter)
            require(lv_font_get_glyph_dsc(font, &glyph, letter, 0) && !glyph.is_placeholder, "Missing extended Vietnamese glyph");
        for (const char32_t mark : {U'\u0300', U'\u0301', U'\u0303', U'\u0309', U'\u0323'})
            require(lv_font_get_glyph_dsc(font, &glyph, mark, 0) && !glyph.is_placeholder, "Missing Vietnamese combining mark");
    }
}

void click(Renderer& renderer, Session& session, Action action) {
    require(lv_obj_send_event(renderer.button(action), LV_EVENT_CLICKED, nullptr) == LV_RESULT_OK,
            "LVGL control event failed");
    renderer.render(session.model.view(session.now));
}

void verify_dialog(SdlDisplay& display, Fonts fonts, const std::filesystem::path& output) {
    Session session{Model(0, 12 * 60), 0};
    Renderer renderer(display.screen(), fonts, Session::run, &session);
    renderer.render(session.model.view(session.now));
    lv_obj_update_layout(display.screen());
    require(lv_obj_get_width(renderer.watch()) == 320 && lv_obj_get_height(renderer.watch()) == 385,
            "Watch resolution mismatch");
    verify_vietnamese(fonts);

    click(renderer, session, Action::straight);
    click(renderer, session, Action::advance);
    const auto original = session.model.view(session.now).navigation.guidance;
    require(original && original->progress_permille == 50, "NavigationCore not connected to simulator");
    lv_obj_update_layout(display.screen());
    lv_point_t measured{};
    lv_text_get_size(&measured, original->street().data(), fonts.body, 0, 2, 284, LV_TEXT_FLAG_NONE);
    require(measured.y > lv_obj_get_height(renderer.street()) &&
            lv_obj_get_height(renderer.street()) == 2 * lv_font_get_line_height(fonts.body) + 2 &&
            lv_obj_get_y(renderer.street()) + lv_obj_get_height(renderer.street()) <= 153,
            "Long street did not exercise clipping");
    display.capture(output / "native-dark.bmp");
    click(renderer, session, Action::light);
    auto themed = session.model.view(session.now);
    require(themed.light && themed.navigation.guidance->remaining_mm == original->remaining_mm,
            "Light mode altered navigation");
    display.capture(output / "native-light.bmp");
    click(renderer, session, Action::automatic);
    require(session.model.view(session.now).light, "Auto daylight failed");
    click(renderer, session, Action::change_hour);
    require(!session.model.view(session.now).light, "Auto night failed");

    const auto tap = [&](Action target, bool finger) {
        lv_area_t rect{};
        lv_obj_update_layout(display.screen());
        lv_obj_get_coords(renderer.button(target), &rect);
        const int x = (rect.x1 + rect.x2) / 2;
        const int y = (rect.y1 + rect.y2) / 2;
        SDL_Event event{};
        if (finger) {
            event.type = SDL_FINGERDOWN;
            event.tfinger.x = static_cast<float>(x) / kDesktopWidth;
            event.tfinger.y = static_cast<float>(y) / kDesktopHeight;
            display.process_pointer(event);
            event.type = SDL_FINGERUP;
        } else {
            event.type = SDL_MOUSEBUTTONDOWN;
            event.button.button = SDL_BUTTON_LEFT;
            event.button.x = x;
            event.button.y = y;
            display.process_pointer(event);
            event.type = SDL_MOUSEBUTTONUP;
        }
        display.process_pointer(event);
        renderer.render(session.model.view(session.now));
    };
    tap(Action::touch, true);
    require(!lv_obj_is_hidden(renderer.clock_face()), "Touch did not show clock");
    tap(Action::physical, false);
    require(lv_obj_is_hidden(renderer.clock_face()), "Side button did not show navigation");
    click(renderer, session, Action::vibrate);
    require(session.model.view(session.now).vibrating, "Vibration feedback failed");
    click(renderer, session, Action::playback);
    session.now = 1000;
    session.model.advance_time(session.now);
    click(renderer, session, Action::dark);
    require(session.model.view(session.now).playing && session.model.view(session.now).progress == 70,
            "Theme altered playback");

    click(renderer, session, Action::offline);
    require(session.model.view(session.now).navigation.status == Status::offline, "Disconnect failed");
    click(renderer, session, Action::gps);
    require(session.model.view(session.now).navigation.status == Status::gps, "GPS loss failed");
    click(renderer, session, Action::reroute);
    require(session.model.view(session.now).navigation.status == Status::rerouting, "Rerouting failed");
    session.now += 2200;
    session.model.advance_time(session.now);
    require(session.model.view(session.now).navigation.guidance->street() == u8"Đường Lê Thánh Tôn",
            "Replacement route not delivered");
    session.now += kGuidanceTtlMs;
    renderer.render(session.model.view(session.now));
    require(session.model.view(session.now).navigation.status == Status::expired, "Timed expiration failed");
    require(std::string_view(lv_label_get_text(renderer.street())).empty() &&
            std::string_view(lv_label_get_text(renderer.warning())) == u8"Chỉ dẫn hết hạn",
            "Expired guidance still exposed in the renderer");
    click(renderer, session, Action::light);
    display.capture(output / "native-expired.bmp");
    click(renderer, session, Action::arrive);
    require(session.model.view(session.now).navigation.status == Status::arrived, "Arrival failed");

    std::cout << "320 x 385; Vietnamese fonts and long label; themes, playback, touch, side button, "
                 "vibration, GPS, link, reroute, arrival and expiration passed; main framebuffer "
              << display.framebuffer_bytes() << " bytes.\n";
}

void interactive(SdlDisplay& display, Fonts fonts) {
    auto now = SDL_GetTicks64();
    Session session{Model(now, local_minute()), now};
    Renderer renderer(display.screen(), fonts, Session::run, &session);
    auto refresh_at = now;
    bool running = true;
    while (running) {
        session.now = SDL_GetTicks64();
        SDL_Event event;
        bool refresh = false;
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT) running = false;
            else if (event.type == SDL_KEYDOWN && !event.key.repeat) {
                switch (event.key.keysym.sym) {
                    case SDLK_ESCAPE: running = false; break;
                    case SDLK_SPACE: session.model.command(Action::physical, session.now); break;
                    case SDLK_v: session.model.command(Action::vibrate, session.now); break;
                    default: break;
                }
            } else display.process_pointer(event);
            refresh = true;
        }
        session.model.advance_time(session.now);
        if (refresh || session.now >= refresh_at) {
            renderer.render(session.model.view(session.now));
            refresh_at = session.now + 100;
        }
        lv_timer_handler();
        SDL_Delay(12);
    }
}

}  // namespace

int main(int argc, char** argv) {
    try {
        Runtime runtime;
        const bool test = argc >= 2 && std::string_view(argv[1]) == "--self-test";
        require(argc == 1 || (test && argc == 3), "Usage: wristnav_lvgl [--self-test <image-output-directory>]");
        std::unique_ptr<char, decltype(&SDL_free)> path(SDL_GetBasePath(), SDL_free);
        require(path != nullptr, "SDL could not find the executable directory");
        FontStore font_store(std::filesystem::u8path(path.get()) / "assets");
        SdlDisplay display(test);
        if (test) verify_dialog(display, font_store.fonts(), std::filesystem::u8path(argv[2]));
        else interactive(display, font_store.fonts());
    } catch (const std::exception& error) {
        std::cerr << "WristNav native simulator: " << error.what() << '\n';
        return 1;
    }
}
