#pragma once

#include "model.hpp"

namespace wristnav::embedded {

// A repeating route playback for the headless reference build.
struct DemoStep {
    Milliseconds time;
    sim::Action action;
};

inline constexpr DemoStep demo_steps[] = {
    {0, sim::Action::automatic},
    {0, sim::Action::straight},
    {1400, sim::Action::advance},
    {1800, sim::Action::change_hour},
    {2400, sim::Action::map_touch},
    {3000, sim::Action::change_hour},
    {3800, sim::Action::dark},
    {5000, sim::Action::gps},
    {7000, sim::Action::navigate},
    {8300, sim::Action::offline},
    {10300, sim::Action::navigate},
    {11600, sim::Action::reroute},
    {15000, sim::Action::light},
    {16200, sim::Action::arrive},
    {18500, sim::Action::navigate},
    {35500, sim::Action::physical},
    {37200, sim::Action::physical},
    {39000, sim::Action::roundabout},
    {40200, sim::Action::vibrate},
};
inline constexpr Milliseconds demo_period = 43000;

class Demo {
public:
    void update(sim::Model& model, Milliseconds elapsed, Milliseconds now) {
        const auto cycle = elapsed / demo_period;
        if (cycle_ != cycle) {
            cycle_ = cycle;
            next_ = 0;
            if (model.view(now).layout != sim::Layout::standard) {
                model.command(sim::Action::toggle_layout, now);
            }
        }
        const auto phase = elapsed % demo_period;
        while (next_ < sizeof demo_steps / sizeof demo_steps[0] && demo_steps[next_].time <= phase) {
            const auto& step = demo_steps[next_++];
            const auto event_time = now - (phase - step.time);
            model.advance_time(event_time);
            model.command(step.action, event_time);
        }
        model.advance_time(now);
    }

private:
    Milliseconds cycle_{};
    std::size_t next_{};
};

}  // namespace wristnav::embedded
