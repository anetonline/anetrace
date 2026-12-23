// Echo one ODBIN1 frame. Use a dedicated protocol client.
#include <opendoors.hpp>
#include <algorithm>
#include <array>
#include <chrono>
#include <cstddef>
#include <iostream>
#include <span>

using namespace std::chrono_literals;

namespace {

void require_binary(const opendoors::door& door)
{
    if (auto state = door.telnet_status(); state && state->mode != opendoors::telnet_binary::both)
        throw std::runtime_error("requires bidirectional Telnet BINARY");
}

void exchange(opendoors::door& door)
{
    auto quiet = door.suppress_unsolicited_output();
    using clock = std::chrono::steady_clock;
    const auto deadline = clock::now() + 10s;
    auto remaining = [&]() -> opendoors::duration {
        auto now = clock::now();
        if (now >= deadline)
            throw std::runtime_error("exchange timed out");
        return deadline - now;
    };

    auto send = [&](std::span<const std::byte> pending) {
        while (!pending.empty()) {
            require_binary(door);
            try {
                door.write_raw(pending, std::min<opendoors::duration>(remaining(), 250ms));
                return;
            } catch (const opendoors::send_error& e) {
                if (e.code() != opendoors::errc::timeout)
                    throw;
                pending = pending.subspan(e.accepted());
            }
        }
    };
    auto receive = [&](std::span<std::byte> pending) {
        while (!pending.empty()) {
            auto n = door.read_raw(pending, remaining());
            require_binary(door); // A STATUS report can change either direction.
            pending = pending.subspan(n);
        }
    };

    send(std::as_bytes(std::span("ODBIN1", 6)));
    std::array<std::byte, 4098> frame{};
    std::span bytes(frame);
    receive(bytes.first<2>());
    auto size = (std::to_integer<unsigned>(frame[0]) << 8) | std::to_integer<unsigned>(frame[1]);
    if (size > frame.size() - 2)
        throw std::runtime_error("invalid frame length");
    receive(bytes.subspan(2, size));
    door.reset_inactivity();
    send(bytes.first(2 + size));
    quiet.restore();
}

} // namespace

int main(int argc, char** argv)
try {
    auto door = opendoors::door::builder()
        .program("Binary", "1.0")
        .silent()
        .parse_args(argc, argv)
        .open();
    exchange(door);
    door.finish();
    return 0;
} catch (const opendoors::error& e) {
    if (e.code() == opendoors::errc::help_requested) {
        std::cout << "Usage: binary [--drop PATH] [--telnet-binary both]\n";
        return 0;
    }
    std::cerr << e.what() << '\n';
    return 1;
} catch (const std::exception& e) {
    std::cerr << e.what() << '\n';
    return 1;
}
