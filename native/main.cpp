#include "renderer.hpp"
#include "map_projection.hpp"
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

void verify_projection() {
    constexpr Route east{{{0,0},{15,0},{30,0},{45,0},{60,0},{75,0},{90,0}}};
    const auto wide = project_route(east, 500, 400000, 284, 154);
    const auto close = project_route(east, 500, 50000, 304, 239);
    require(close.zoom > wide.zoom && close.zoom > 1.7, "Dynamic zoom did not increase near the turn");
    for (const auto& frame : {wide, close}) {
        bool traveled = false;
        bool ahead = false;
        for (std::size_t i = 0; i < frame.segment_count; ++i) {
            const auto& segment = frame.segments[i];
            require(segment.from.x == frame.marker.x && segment.to.x == frame.marker.x && segment.from.y > segment.to.y,
                    "Eastward motion was not aligned upward");
            if (segment.traveled) traveled = true;
            else ahead = true;
        }
        require(traveled && ahead, "Route did not split around the current position");
    }

    constexpr Route loop{{{0,0},{95,0},{130,55},{100,115},{30,115},{-30,58},{0,0}}};
    for (unsigned progress = 0; progress <= 1000; progress += 25) {
        const auto frame = project_route(loop, progress, 30000, 304, 239);
        require(frame.segment_count > 0 && frame.segment_count <= frame.segments.size(),
                "Loop projection lost its route");
        for (std::size_t i = 0; i < frame.segment_count; ++i) {
            for (const auto point : {frame.segments[i].from, frame.segments[i].to})
                require(point.x >= 0 && point.x < 304 && point.y >= 0 && point.y < 239,
                        "Projected route escaped the map viewport");
        }
    }
    const auto empty = project_route({}, 500, 0, 304, 239);
    require(empty.segment_count == 0, "Degenerate route did not produce an empty map");
}

void verify_dialog(SdlDisplay& display, Fonts fonts, const std::filesystem::path& output) {
    verify_projection();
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
            lv_obj_get_y(renderer.street()) + lv_obj_get_height(renderer.street()) <= lv_obj_get_y(renderer.map()),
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
        const int y = target == Action::touch ? rect.y1 + 22 : (rect.y1 + rect.y2) / 2;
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
    const auto bounds_ok = [&] {
        lv_obj_update_layout(display.screen());
        lv_area_t watch{}, map{}, distance{}, eta{};
        lv_obj_get_coords(renderer.watch(), &watch);
        lv_obj_get_coords(renderer.map(), &map);
        lv_obj_get_coords(renderer.distance(), &distance);
        lv_obj_get_coords(renderer.eta(), &eta);
        return map.x1 >= watch.x1 && map.x2 <= watch.x2 && distance.y1 >= watch.y1
            && distance.y2 < map.y1 && map.y2 < eta.y1 && eta.y2 <= watch.y2;
    };
    const int standard_height = lv_obj_get_height(renderer.map());
    require(standard_height == 154 && bounds_ok(), "Standard layout overflow");
    tap(Action::map_touch, true);
    require(session.model.view(session.now).layout == Layout::map_focus &&
            lv_obj_is_hidden(renderer.clock_face()), "Map tap did not switch layouts");
    require(bounds_ok() && lv_obj_get_height(renderer.map()) == 239, "Map Focus layout overflow");
    display.capture(output / "native-map-focus-dark.bmp");
    click(renderer, session, Action::light);
    require(session.model.view(session.now).layout == Layout::map_focus && bounds_ok(),
            "Light theme moved or clipped the focus layout");
    display.capture(output / "native-map-focus-light.bmp");
    tap(Action::touch, true);
    require(!lv_obj_is_hidden(renderer.clock_face()), "Touch outside map did not show clock");
    tap(Action::physical, false);
    require(lv_obj_is_hidden(renderer.clock_face()), "Side button did not show navigation");
    click(renderer, session, Action::vibrate);
    require(session.model.view(session.now).vibrating, "Vibration feedback failed");
    click(renderer, session, Action::playback);
    session.now = 1000;
    session.model.advance_time(session.now);
    click(renderer, session, Action::dark);
    click(renderer, session, Action::toggle_layout);
    require(session.model.view(session.now).layout == Layout::standard &&
            session.model.view(session.now).playing && session.model.view(session.now).progress == 70,
            "Layout or theme altered playback");
    session.now = 1900;
    session.model.advance_time(session.now);
    require(session.model.view(session.now).progress == 90, "Layout changed the playback timer");
    click(renderer, session, Action::stationary);
    const auto stopped = session.model.view(session.now);
    require(stopped.stationary && stopped.navigation.guidance->speed_kmh == 0 &&
            !stopped.navigation.guidance->eta_ms, "Stationary view must show zero speed and no ETA");
    click(renderer, session, Action::advance);
    click(renderer, session, Action::toggle_layout);
    session.now += 500;
    session.model.advance_time(session.now);
    require(session.model.view(session.now).progress == stopped.progress, "Stationary position moved");
    click(renderer, session, Action::stationary);

    click(renderer, session, Action::offline);
    require(session.model.view(session.now).navigation.status == Status::offline, "Disconnect failed");
    click(renderer, session, Action::gps);
    require(session.model.view(session.now).navigation.status == Status::gps, "GPS loss failed");
    click(renderer, session, Action::reroute);
    require(session.model.view(session.now).navigation.status == Status::rerouting, "Rerouting failed");
    click(renderer, session, Action::toggle_layout);
    click(renderer, session, Action::automatic);
    session.now += 2199;
    session.model.advance_time(session.now);
    require(session.model.view(session.now).navigation.status == Status::rerouting, "Reroute timer reset by appearance");
    ++session.now;
    session.model.advance_time(session.now);
    require(session.model.view(session.now).navigation.guidance->street() == u8"Đường Lê Thánh Tôn",
            "Replacement route not delivered");
    session.now += kGuidanceTtlMs - 1;
    click(renderer, session, Action::light);
    click(renderer, session, Action::toggle_layout);
    require(session.model.view(session.now).navigation.guidance.has_value(), "Appearance expired the packet early");
    ++session.now;
    renderer.render(session.model.view(session.now));
    require(session.model.view(session.now).navigation.status == Status::expired, "Timed expiration failed");
    require(std::string_view(lv_label_get_text(renderer.street())).empty() &&
            std::string_view(lv_label_get_text(renderer.warning())) == u8"Chỉ dẫn hết hạn",
            "Expired guidance still exposed in the renderer");
    click(renderer, session, Action::light);
    display.capture(output / "native-expired.bmp");
    click(renderer, session, Action::arrive);
    require(session.model.view(session.now).navigation.status == Status::arrived, "Arrival failed");

    click(renderer, session, Action::roundabout);
    const auto far = session.model.view(session.now);
    require(far.navigation.guidance->maneuver == Maneuver::roundabout, "Wrong roundabout maneuver");
    const auto far_zoom = project_route(far.route, far.progress, far.navigation.guidance->turn_distance_mm, 304, 239).zoom;
    for (int step = 0; step < 13; ++step) click(renderer, session, Action::advance);
    const auto near = session.model.view(session.now);
    require(near.navigation.guidance->maneuver == Maneuver::roundabout &&
            near.navigation.guidance->turn_distance_mm == 11000 &&
            project_route(near.route, near.progress, near.navigation.guidance->turn_distance_mm, 304, 239).zoom > far_zoom,
            "Approaching the roundabout did not zoom in");

    std::cout << "320 x 385: Standard and Map Focus bounds, Heading Up, Dynamic Zoom, roundabout, "
                 "stationary, Vietnamese fonts, themes, playback, touch, side button, vibration, "
                 "GPS, link, reroute, arrival and expiry passed; framebuffer "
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
                    case SDLK_m: session.model.command(Action::toggle_layout, session.now); break;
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
