#include "check.hpp"
#include <array>
#include <span>
#include <type_traits>

using namespace opendoors;
using namespace std::literals;
static_assert(!std::is_copy_constructible_v<output_guard>);
static_assert(std::is_nothrow_destructible_v<output_guard>);

extern "C" void exit_on_resume()
{
    od_control_get()->od_ker_exec = nullptr;
    od_exit(0, false);
}

void local_case(door& d)
{
    CHECK(!d.telnet_status());
    std::array<std::byte, 1> data{};
    expect(errc::unsupported, [&] { d.read_raw(data); });
    try { d.write_raw(data); CHECK(false); }
    catch (const send_error& e) {
        CHECK(e.code() == errc::unsupported && e.accepted() == 0);
    }
    CHECK(od_enable_unsolicited_output(true));
    {
        auto outer = d.suppress_unsolicited_output();
        CHECK(!od_enable_unsolicited_output(false));
        try {
            auto inner = d.suppress_unsolicited_output();
            throw 42;
        } catch (int) {}
        CHECK(!od_enable_unsolicited_output(false));
        outer.restore();
        outer.restore();
    }
    CHECK(od_enable_unsolicited_output(true));
    try {
        auto quiet = d.suppress_unsolicited_output();
        throw 17;
    } catch (int) {}
    CHECK(od_enable_unsolicited_output(true));

    auto quiet = d.suppress_unsolicited_output();
    od_control_get()->od_ker_exec = exit_on_resume;
    try {
        quiet.restore(std::make_exception_ptr(27));
        CHECK(false);
    } catch (const cleanup_error& e) {
        try { std::rethrow_exception(e.application()); }
        catch (int value) { CHECK(value == 27); }
        expect(errc::session_ended, [&] { std::rethrow_exception(e.cleanup()); });
    }
}

std::byte next(door& d)
{
    std::byte value{};
    CHECK(d.read_raw(std::span(&value, 1), 2s) == 1);
    return value;
}

void raw(door& d)
{
    CHECK(!d.telnet_status());
    std::array<std::byte, 32> bytes{};
    CHECK(d.read_raw({}) == 0);
    CHECK(d.write_raw({}) == 0);
    expect(errc::timeout, [&] { d.read_raw(bytes, 0ms); });
    expect(errc::timeout, [&] { d.read_raw(bytes, 5ms); });
    expect(errc::invalid_argument, [&] { d.read_raw(bytes, -1ms); });
    try { d.write_raw(bytes, 4294967295ms); CHECK(false); }
    catch (const send_error& e) {
        CHECK(e.code() == errc::invalid_argument && e.accepted() == 0);
    }
    auto guard = d.suppress_unsolicited_output();
    d.print("start");
    std::size_t n = 0;
    while (n < 10)
        n += d.read_raw(std::span(bytes).subspan(n), 2s);
    CHECK(n == 10);
    CHECK(d.write_raw(std::span(bytes).first(n)) == n);
    CHECK(!d.read_event_for(100ms));
    CHECK(next(d) == std::byte{0xc3});
    d.print("resume");
    CHECK(d.read_key() == key(U'é'));
    CHECK(next(d) == std::byte{0});
    expect(errc::encoding, [&] { d.read_key(); });
    expect(errc::unsupported, [&] { d.read_raw(bytes, 1ms); });
    CHECK(d.read_key() == key(U'X'));
    CHECK(next(d) == std::byte{'!'});
    guard.restore();
}

void binary_mode(door& d, std::string_view mode)
{
    auto info = d.telnet_status();
    CHECK(info && !info->reported);
    bool rx = mode == "rx" || mode == "both";
    bool tx = mode == "tx" || mode == "both";
    CHECK(info->mode == (rx ? (tx ? telnet_binary::both : telnet_binary::receive)
                            : (tx ? telnet_binary::transmit : telnet_binary::none)));
    std::array first{std::byte{13}, std::byte{255}};
    CHECK(d.write_raw(first, 2s) == 2);
    std::array<std::byte, 4096> data;
    data.fill(std::byte{255});
    auto rest = std::span<const std::byte>(data);
    try { d.write_raw(rest, 0ms); CHECK(false); }
    catch (const send_error& e) {
        CHECK(e.code() == errc::timeout && e.accepted() > 0 && e.accepted() < rest.size());
        rest = rest.subspan(e.accepted());
    }
    CHECK(d.write_raw(rest, 2s) == rest.size());
    CHECK(next(d) == std::byte{13});
    if (rx)
        CHECK(next(d) == std::byte{0});
    CHECK(next(d) == std::byte{255});
    CHECK(next(d) == std::byte{13});
    CHECK(next(d) == std::byte{0});
    info = d.telnet_status();
    CHECK(info && info->mode == telnet_binary::receive && info->reported);
    CHECK(d.write_raw(std::span(first).first(1)) == 1);
}

int main(int argc, char** argv)
{
    CHECK(argc == 2);
    std::string_view scenario(argv[1]);
    auto cfg = door::builder().silent();
    if (scenario == "suppression") {
        cfg.local();
    } else if (scenario != "raw") {
        const char* args[] = {"test", "--telnet-binary", argv[1]};
        cfg.drop_file("door32.sys").telnet_binary_fallback(telnet_binary::none).parse_args(3, args);
    }
    auto d = cfg.open();
    if (scenario == "suppression")
        local_case(d);
    else if (scenario == "raw")
        raw(d);
    else
        binary_mode(d, scenario);
    d.finish();
    std::cout << "completed\n";
}
