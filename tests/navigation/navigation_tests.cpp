#include "navigation_core.hpp"

#include <charconv>
#include <fstream>
#include <iostream>
#include <limits>
#include <stdexcept>
#include <string>
#include <system_error>
#include <vector>

namespace {

using namespace wristnav;

constexpr std::string_view kManeuvers[] = {"left", "right", "straight", "uturn", "roundabout"};
constexpr std::string_view kStatuses[] = {"waiting", "navigation", "gps", "offline", "rerouting", "arrived", "expired"};
constexpr std::string_view kResults[] = {"accepted", "offline", "future", "expired", "outOfOrder", "oldRoute", "invalid"};

void require(bool condition, const char* message) {
    if (!condition) throw std::runtime_error(message);
}

template<class Enum, std::size_t Size>
Enum parse_enum(std::string_view value, const std::string_view (&names)[Size]) {
    for (std::size_t index = 0; index < Size; ++index) {
        if (value == names[index]) return static_cast<Enum>(index);
    }
    throw std::runtime_error("Unknown enum in fixture");
}

template<class Value>
Value parse_number(std::string_view text) {
    Value value{};
    const auto end = text.data() + text.size();
    const auto result = std::from_chars(text.data(), end, value);
    require(result.ec == std::errc{} && result.ptr == end, "Expected an unsigned integer");
    return value;
}

std::vector<std::string_view> fields_of(std::string_view line) {
    std::vector<std::string_view> fields;
    for (;;) {
        const auto tab = line.find('\t');
        fields.push_back(line.substr(0, tab));
        if (tab == std::string_view::npos) return fields;
        line.remove_prefix(tab + 1);
    }
}

void check_packet(NavigationCore& core, const std::vector<std::string_view>& row) {
    require(row.size() == 13, "Expected 13 packet fields");
    Packet packet;
    packet.generated_at_ms = parse_number<Milliseconds>(row[2]);
    packet.sequence = parse_number<std::uint32_t>(row[3]);
    packet.route_revision = parse_number<std::uint32_t>(row[4]);
    packet.status = parse_enum<Status>(row[5], kStatuses);
    packet.maneuver = parse_enum<Maneuver>(row[6], kManeuvers);
    packet.total_meters = parse_number<std::uint32_t>(row[7]);
    packet.progress_permille = parse_number<std::uint16_t>(row[8]);
    packet.turn_at_permille = parse_number<std::uint16_t>(row[9]);
    packet.speed_kmh = parse_number<std::uint16_t>(row[10]);
    packet.street = row[11];
    const auto actual = core.receive(packet, parse_number<Milliseconds>(row[1]));
    require(actual == parse_enum<ReceiveResult>(row[12], kResults), "Unexpected packet result");
}

void check_view(const NavigationCore& core, const std::vector<std::string_view>& row) {
    require(row.size() >= 3, "Expected at least 3 view fields");
    const auto view = core.snapshot(parse_number<Milliseconds>(row[1]));
    require(view.status == parse_enum<Status>(row[2], kStatuses), "Unexpected status");
    if (view.status != Status::navigation) {
        require(row.size() == 3 && !view.guidance, "Inactive status must hide guidance");
        return;
    }

    require(row.size() == 10 && view.guidance.has_value(), "Expected active guidance");
    const auto& guidance = *view.guidance;
    require(guidance.maneuver == parse_enum<Maneuver>(row[3], kManeuvers), "Unexpected maneuver");
    require(guidance.turn_distance_mm == parse_number<std::uint32_t>(row[4]), "Unexpected turn distance");
    require(guidance.remaining_mm == parse_number<std::uint32_t>(row[5]), "Unexpected remaining distance");
    if (row[6] == "-") {
        require(!guidance.eta_ms, "Stationary guidance must hide ETA");
    } else {
        require(guidance.eta_ms == parse_number<std::uint32_t>(row[6]), "Unexpected ETA");
    }
    require(guidance.speed_kmh == parse_number<std::uint16_t>(row[7]), "Unexpected speed");
    require(guidance.progress_permille == parse_number<std::uint16_t>(row[8]), "Unexpected progress");
    require(guidance.street() == row[9], "Street text changed");
}

void run_fixtures(const char* path) {
    std::ifstream input(path, std::ios::binary);
    require(input.is_open(), "Cannot open navigation fixture");
    NavigationCore core;
    std::string name;
    std::string line;
    std::size_t line_number{};
    std::size_t shared_checks{};
    std::size_t embedded_checks{};
    bool shared = false;
    while (std::getline(input, line)) {
        ++line_number;
        if (!line.empty() && line.back() == '\r') line.pop_back();
        if (line.empty() || line.front() == '#') continue;
        const auto row = fields_of(line);
        try {
            if (row[0] == "case") {
                require(row.size() == 3 && (row[2] == "shared" || row[2] == "embedded"), "Invalid case header");
                name = row[1];
                shared = row[2] == "shared";
                core = NavigationCore{};
                continue;
            }
            require(!name.empty(), "A case header must precede its events");
            if (row[0] == "link") {
                require(row.size() == 2 && (row[1] == "0" || row[1] == "1"), "Invalid connection event");
                core.set_connected(row[1] == "1");
                continue;
            }
            if (row[0] == "packet") {
                check_packet(core, row);
            } else if (row[0] == "view") {
                check_view(core, row);
            } else {
                throw std::runtime_error("Unknown fixture event");
            }
            ++(shared ? shared_checks : embedded_checks);
        } catch (const std::exception& error) {
            throw std::runtime_error(
                "cases.tsv:" + std::to_string(line_number) + " [" + name + "] " + error.what());
        }
    }
    require(input.eof() && shared_checks > 0 && embedded_checks > 0, "Incomplete fixture");
    std::cout << "C++: " << shared_checks << " shared and " << embedded_checks << " embedded fixture checks passed.\n";
}

void test_storage_and_validation() {
    NavigationCore core;
    Packet packet;
    packet.sequence = 1;
    packet.route_revision = 1;
    packet.total_meters = 500;
    packet.turn_at_permille = 500;
    packet.speed_kmh = 20;

    const std::string good = std::string(kMaxStreetBytes - 3, 'a') + u8"ệ";
    std::string borrowed = good;
    packet.street = borrowed;
    require(core.receive(packet, 0) == ReceiveResult::accepted, "Rejected exact UTF-8 byte limit");
    borrowed.assign("overwritten");
    const auto old_view = core.snapshot(0);
    require(old_view.guidance && old_view.guidance->street() == good, "Core borrowed caller memory");
    require(old_view.guidance->street().data()[kMaxStreetBytes] == '\0', "Missing street terminator");

    packet.sequence = 2;
    const std::string too_long = good + 'x';
    const std::string_view invalid[] = {
        {}, too_long, {"x\0y", 3}, {"x\ny", 3}, {"\x80", 1}, {"\xc0\xaf", 2},
        {"\xe0\x80\xaf", 3}, {"\xed\xa0\x80", 3}, {"\xf4\x90\x80\x80", 4}, {"\xf0\x9f\x92", 3},
        {"\xe1\x41\x80", 3}, {"\xe1\x80\x41", 3}
    };
    for (const auto invalid_street : invalid) {
        packet.street = invalid_street;
        require(core.receive(packet, 0) == ReceiveResult::invalid, "Accepted invalid street");
        const auto unchanged = core.snapshot(0);
        require(unchanged.guidance && unchanged.guidance->street() == good, "Invalid street altered prior guidance");
    }

    packet.street = u8"Đường ngắn";
    packet.maneuver = static_cast<Maneuver>(255);
    require(core.receive(packet, 0) == ReceiveResult::invalid, "Accepted invalid maneuver");
    packet.maneuver = Maneuver::left;
    packet.status = static_cast<Status>(255);
    require(core.receive(packet, 0) == ReceiveResult::invalid, "Accepted invalid status");
    packet.status = Status::navigation;
    require(core.receive(packet, 0) == ReceiveResult::accepted, "Invalid packets changed the sequence watermark");
    require(old_view.guidance->street() == good, "Previous snapshot did not own its UTF-8 data");

    constexpr auto max_time = std::numeric_limits<Milliseconds>::max();
    packet.sequence = 3;
    packet.generated_at_ms = max_time - kGuidanceTtlMs;
    require(core.receive(packet, packet.generated_at_ms) == ReceiveResult::accepted, "Rejected high monotonic time");
    require(core.snapshot(max_time - 1).status == Status::navigation, "Expired one millisecond early");
    require(core.snapshot(max_time).status == Status::expired, "TTL near integer limit overflowed");
    require(core.snapshot(packet.generated_at_ms - 1).status == Status::waiting, "Rendered data from the future");

    std::cout << "C++: UTF-8, snapshot ownership, invalid inputs and clock boundaries passed. Object sizes: "
              << sizeof(NavigationCore) << " bytes (core), " << sizeof(Snapshot) << " bytes (snapshot).\n";
}

}  // namespace

int main(int argc, char** argv) {
    try {
        require(argc == 2, "Usage: navigation_tests <navigation cases.tsv>");
        run_fixtures(argv[1]);
        test_storage_and_validation();
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
