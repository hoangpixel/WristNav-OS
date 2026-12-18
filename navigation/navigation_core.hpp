#ifndef WRISTNAV_NAVIGATION_CORE_HPP
#define WRISTNAV_NAVIGATION_CORE_HPP

#include <array>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <string_view>

namespace wristnav {

using Milliseconds = std::uint64_t;

inline constexpr Milliseconds kGuidanceTtlMs = 15000;
inline constexpr std::size_t kMaxStreetBytes = 128;
inline constexpr std::uint16_t kFullProgress = 1000;
inline constexpr std::uint32_t kMaxRouteMeters = 1000000;
inline constexpr std::uint16_t kMaxSpeedKmh = 400;

enum class Maneuver : std::uint8_t { left, right, straight, uturn, roundabout };
enum class Status : std::uint8_t { waiting, navigation, gps, offline, rerouting, arrived, expired };
enum class ReceiveResult : std::uint8_t { accepted, offline, future, expired, outOfOrder, oldRoute, invalid };

struct Packet {
    // Both timestamps must use the caller's monotonic time domain.
    Milliseconds generated_at_ms{};
    std::uint32_t sequence{};
    // The producer assigns increasing revisions. Rerouting starts a new revision.
    std::uint32_t route_revision{};
    Status status{Status::navigation};
    Maneuver maneuver{Maneuver::straight};
    std::uint32_t total_meters{};
    std::uint16_t progress_permille{};
    std::uint16_t turn_at_permille{};
    std::uint16_t speed_kmh{};
    // Borrowed until receive() returns. The core copies accepted guidance.
    std::string_view street;
};

struct Guidance {
    Maneuver maneuver{Maneuver::straight};
    std::uint32_t turn_distance_mm{};
    std::uint32_t remaining_mm{};
    // ETA is a duration from this position. A stopped vehicle has no ETA.
    std::optional<std::uint32_t> eta_ms;
    std::uint16_t speed_kmh{};
    std::uint16_t progress_permille{};

    [[nodiscard]] std::string_view street() const noexcept {
        return {street_bytes_.data(), street_size_};
    }

private:
    friend class NavigationCore;
    std::array<char, kMaxStreetBytes + 1> street_bytes_{};
    std::uint8_t street_size_{};
};

struct Snapshot {
    Status status{Status::waiting};
    std::optional<Guidance> guidance;
};

class NavigationCore {
public:
    // The adapter discards queued packets at disconnect. Watermarks survive reconnect.
    void set_connected(bool connected) noexcept;
    [[nodiscard]] ReceiveResult receive(const Packet& packet, Milliseconds now_ms) noexcept;
    [[nodiscard]] Snapshot snapshot(Milliseconds now_ms) const noexcept;

private:
    Snapshot current_;
    Milliseconds generated_at_ms_{};
    std::uint32_t last_sequence_{};
    std::uint32_t route_revision_{};
    bool connected_{true};
};

static_assert(sizeof(NavigationCore) <= 256, "NavigationCore exceeded its object budget");
static_assert(sizeof(Snapshot) <= 192, "Snapshot exceeded its object budget");

}  // namespace wristnav

#endif
