#include "navigation_core.hpp"

#include <algorithm>

namespace wristnav {
namespace {

bool valid_maneuver(Maneuver maneuver) noexcept {
    switch (maneuver) {
        case Maneuver::left:
        case Maneuver::right:
        case Maneuver::straight:
        case Maneuver::uturn:
        case Maneuver::roundabout:
            return true;
    }
    return false;
}

bool valid_street(std::string_view value) noexcept {
    if (value.empty() || value.size() > kMaxStreetBytes) return false;

    std::size_t index = 0;
    while (index < value.size()) {
        const auto first = static_cast<unsigned char>(value[index++]);
        if (first < 0x80) {
            if (first < 0x20 || first == 0x7f) return false;
            continue;
        }

        // Restrict the next byte where needed to reject overlong encodings,
        // UTF-16 surrogates and values above U+10FFFF.
        std::size_t trailing;
        unsigned char lower = 0x80;
        unsigned char upper = 0xbf;
        if (first >= 0xc2 && first <= 0xdf) {
            trailing = 1;
        } else if (first >= 0xe0 && first <= 0xef) {
            trailing = 2;
            if (first == 0xe0) lower = 0xa0;
            if (first == 0xed) upper = 0x9f;
        } else if (first >= 0xf0 && first <= 0xf4) {
            trailing = 3;
            if (first == 0xf0) lower = 0x90;
            if (first == 0xf4) upper = 0x8f;
        } else {
            return false;
        }
        if (value.size() - index < trailing) return false;
        const auto next = static_cast<unsigned char>(value[index++]);
        if (next < lower || next > upper) return false;
        for (std::size_t byte = 1; byte < trailing; ++byte) {
            const auto continuation = static_cast<unsigned char>(value[index++]);
            if (continuation < 0x80 || continuation > 0xbf) return false;
        }
    }
    return true;
}

bool valid_payload(const Packet& packet) noexcept {
    switch (packet.status) {
        case Status::navigation:
            return valid_maneuver(packet.maneuver)
                && packet.total_meters > 0 && packet.total_meters <= kMaxRouteMeters
                && packet.progress_permille <= kFullProgress
                && packet.turn_at_permille <= kFullProgress
                && packet.speed_kmh <= kMaxSpeedKmh
                && valid_street(packet.street);
        case Status::gps:
        case Status::rerouting:
        case Status::arrived:
            return true;
        default:
            return false;
    }
}

}  // namespace

void NavigationCore::set_connected(bool connected) noexcept {
    if (connected_ == connected) return;
    connected_ = connected;
    current_ = {};
}

ReceiveResult NavigationCore::receive(const Packet& packet, Milliseconds now_ms) noexcept {
    if (!connected_) return ReceiveResult::offline;
    if (packet.generated_at_ms > now_ms) return ReceiveResult::future;
    if (now_ms - packet.generated_at_ms >= kGuidanceTtlMs) return ReceiveResult::expired;
    if (packet.route_revision == 0 || packet.sequence == 0) return ReceiveResult::invalid;
    if (packet.route_revision < route_revision_) return ReceiveResult::oldRoute;
    if (packet.sequence <= last_sequence_) return ReceiveResult::outOfOrder;
    if (!valid_payload(packet)) return ReceiveResult::invalid;
    if (packet.status == Status::rerouting && packet.route_revision == route_revision_) {
        return ReceiveResult::invalid;
    }

    current_ = {packet.status, std::nullopt};
    generated_at_ms_ = packet.generated_at_ms;
    last_sequence_ = packet.sequence;
    route_revision_ = packet.route_revision;
    if (packet.status != Status::navigation) return ReceiveResult::accepted;
    if (packet.progress_permille == kFullProgress) {
        current_.status = Status::arrived;
        return ReceiveResult::accepted;
    }

    auto& guidance = current_.guidance.emplace();
    const bool past_turn = packet.progress_permille >= packet.turn_at_permille;
    guidance.maneuver = past_turn ? Maneuver::straight : packet.maneuver;
    guidance.remaining_mm = packet.total_meters * (kFullProgress - packet.progress_permille);
    guidance.turn_distance_mm = past_turn ? guidance.remaining_mm
        : packet.total_meters * (packet.turn_at_permille - packet.progress_permille);
    guidance.progress_permille = packet.progress_permille;
    guidance.speed_kmh = packet.speed_kmh;
    if (packet.speed_kmh != 0) {
        const auto divisor = std::uint32_t{packet.speed_kmh} * 10;
        const auto numerator = std::uint64_t{guidance.remaining_mm} * 36;
        guidance.eta_ms = static_cast<std::uint32_t>((numerator + divisor / 2) / divisor);
    }
    std::copy(packet.street.begin(), packet.street.end(), guidance.street_bytes_.begin());
    guidance.street_size_ = static_cast<std::uint8_t>(packet.street.size());
    return ReceiveResult::accepted;
}

Snapshot NavigationCore::snapshot(Milliseconds now_ms) const noexcept {
    if (!connected_) return {Status::offline, std::nullopt};
    if (current_.status == Status::waiting || now_ms < generated_at_ms_) return {};
    if (now_ms - generated_at_ms_ >= kGuidanceTtlMs) return {Status::expired, std::nullopt};
    return current_;
}

}  // namespace wristnav
