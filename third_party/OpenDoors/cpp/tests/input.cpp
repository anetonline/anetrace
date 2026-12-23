#include "check.hpp"
#include <limits>

using namespace opendoors;
using namespace std::literals;
using clock_type = std::chrono::steady_clock;

static_assert(static_cast<int>(extended_key::f1) == OD_KEY_F1);
static_assert(static_cast<int>(extended_key::f2) == OD_KEY_F2);
static_assert(static_cast<int>(extended_key::f3) == OD_KEY_F3);
static_assert(static_cast<int>(extended_key::f4) == OD_KEY_F4);
static_assert(static_cast<int>(extended_key::f5) == OD_KEY_F5);
static_assert(static_cast<int>(extended_key::f6) == OD_KEY_F6);
static_assert(static_cast<int>(extended_key::f7) == OD_KEY_F7);
static_assert(static_cast<int>(extended_key::f8) == OD_KEY_F8);
static_assert(static_cast<int>(extended_key::f9) == OD_KEY_F9);
static_assert(static_cast<int>(extended_key::f10) == OD_KEY_F10);
static_assert(static_cast<int>(extended_key::f11) == OD_KEY_F11);
static_assert(static_cast<int>(extended_key::f12) == OD_KEY_F12);
static_assert(static_cast<int>(extended_key::up) == OD_KEY_UP);
static_assert(static_cast<int>(extended_key::down) == OD_KEY_DOWN);
static_assert(static_cast<int>(extended_key::left) == OD_KEY_LEFT);
static_assert(static_cast<int>(extended_key::right) == OD_KEY_RIGHT);
static_assert(static_cast<int>(extended_key::home) == OD_KEY_HOME);
static_assert(static_cast<int>(extended_key::end) == OD_KEY_END);
static_assert(static_cast<int>(extended_key::page_up) == OD_KEY_PGUP);
static_assert(static_cast<int>(extended_key::page_down) == OD_KEY_PGDN);
static_assert(static_cast<int>(extended_key::insert) == OD_KEY_INSERT);
static_assert(static_cast<int>(extended_key::del) == OD_KEY_DELETE);
static_assert(static_cast<int>(extended_key::shift_tab) == OD_KEY_SHIFTTAB);

void unit_checks()
{
    using namespace detail;
    CHECK(milliseconds(0ns) == 0);
    CHECK(milliseconds(1ns) == 1);
    CHECK(milliseconds(1000001ns) == 2);
    CHECK(milliseconds(4294967294ms) == 4294967294u);
    expect(errc::invalid_argument, [] { milliseconds(4294967295ms); });
    expect(errc::invalid_argument, [] { milliseconds(-1ns); });
    expect(errc::invalid_argument, [] { milliseconds(std::chrono::hours::max()); });
    expect(errc::invalid_argument, [] {
        milliseconds(std::chrono::duration<double>(std::numeric_limits<double>::quiet_NaN()));
    });
    auto end = add_ms(23, 999, 1002);
    CHECK(end.seconds == 25 && end.fraction == 1);
    expect(errc::invalid_argument, [] { add_ms(0xffffffffu, 999, 1); });
    decoder state;
    auto accept = [&](bool remote, bool extended, unsigned char byte) {
        return state.accept({remote, extended, byte}, true, false, encoding_errors::strict);
    };
    CHECK(!accept(true, false, 0xc3));
    CHECK(!state.idle());
    auto local = accept(false, false, 0x82);
    CHECK(local && local->source == origin::local && local->value == key(U'é'));
    CHECK(accept(true, false, 0xa9)->value == key(U'é'));
    CHECK(accept(false, false, 0)->value == key(U'\0'));
    CHECK(!accept(true, false, 0xe2));
    expect(errc::encoding, [&] { accept(true, true, OD_KEY_LEFT); });
    CHECK(state.replay && state.replay->extended && state.replay->byte == OD_KEY_LEFT);
    state = {};
    CHECK(state.idle());
    CHECK(state.accept({true, false, 0x82}, false, true, encoding_errors::strict)->source
          == origin::local);
}

void await_queue(door& d)
{
    auto end = clock_type::now() + 2s;
    while (!d.key_pending()) {
        CHECK(clock_type::now() < end);
        d.sleep(1ms);
    }
}

extern "C" void exit_in_wait()
{
    od_control_get()->od_ker_exec = nullptr;
    od_exit(0, false);
}

int main(int argc, char** argv)
{
    CHECK(argc == 2);
    std::string_view test(argv[1]);
    auto config = door::builder().silent();
    if (test == "idle" || test == "stdio" || test == "input_exit" || test == "local_input")
        config.local();
    if (test == "lossy")
        config.errors(encoding_errors::replace);
    if (test == "idle")
        config.inactivity({1s, 0s});
    auto d = config.open();
    if (test == "local_input") {
        unit_checks();
        CHECK(!d.poll_event());
        d.reset_inactivity();
        d.sleep(0ms);
        auto before = clock_type::now();
        d.sleep(51ms);
        CHECK(clock_type::now() - before >= 50ms);
        expect(errc::invalid_argument, [&] { d.sleep(-1ms); });
        expect(errc::invalid_argument, [&] { d.read_event_for(4294967295ms); });
    } else if (test == "stdio") {
        auto e = d.read_event();
        CHECK(e.source == origin::local && e.value == key(U'q'));
    } else if (test == "input_exit" || test == "idle") {
        d.poll();
        if (test == "input_exit")
            od_control_get()->od_ker_exec = exit_in_wait;
        expect(errc::session_ended, [&] { d.read_event_for(5s); });
        expect(errc::session_ended, [&] { d.clear_input(); });
    } else if (test == "keys") {
        await_queue(d);
        auto first = d.poll_event();
        CHECK(first && first->source == origin::remote && first->value == key(U'Z'));
        CHECK(d.read_key() == key(U'é'));
        CHECK(d.read_key() == key(extended_key::up));
        CHECK(d.read_key() == key(extended_key::f12));
        CHECK(d.read_key() == key(U'\x05'));
        CHECK(d.read_key() == key(extended_key::left));
        await_queue(d);
        d.clear_input();
        CHECK(!d.poll_event());
        d.print("ready");
        expect(errc::invalid_argument, [&] { d.read_line(0); });
        expect(errc::invalid_argument, [&] { d.read_line(65535); });
        CHECK(d.read_line(3) == "acd");
        expect(errc::invalid_argument, [&] { d.answer(""); });
        expect(errc::invalid_argument, [&] { d.answer("é"); });
        CHECK(d.answer("YN") == 'Y');
    } else if (test == "lines") {
        for (auto expected : {"first", "second", "", "last"})
            CHECK(d.read_line(20) == expected);
        CHECK(d.read_line(20) == "one");
        CHECK(!d.read_event_for(10ms));
        d.print("split");
        CHECK(d.read_key() == key(U'K'));
        CHECK(d.read_line(20).empty());
        CHECK(d.read_line(20).empty());
        CHECK(d.read_line(20) == "raw");
        std::byte next{};
        CHECK(d.read_raw(std::span(&next, 1), 1s) == 1 && next == std::byte{10});
        CHECK(d.read_key() == key(U'\n'));
        CHECK(d.read_line(20).empty());
        d.clear_input();
        d.print("cleared");
        CHECK(d.read_key() == key(U'\n'));
    } else if (test == "deadline") {
        CHECK(!d.read_event_for(0ms));
        CHECK(!d.read_event_for(1ns));
        auto before = clock_type::now();
        CHECK(!d.read_event_for(20ms));
        CHECK(clock_type::now() - before >= 15ms);
        d.print("esc");
        await_queue(d);
        CHECK(!d.read_event_until(0ms));
        before = clock_type::now();
        auto escape = d.read_event_for(20ms);
        CHECK(escape && escape->value == key(U'\x1b'));
        CHECK(clock_type::now() - before < 200ms);
        d.print("next");
        CHECK(d.read_event_for(4294967294ms)->value == key(U'M'));
    } else if (test == "lost") {
        d.print("close");
        try { d.read_event_for(2s); CHECK(false); }
        catch (const error& e) {
            CHECK(e.code() == errc::session_ended || e.code() == errc::disconnected);
        }
    } else {
        for (int i = 0; i < 3; ++i) {
            d.print("one");
            await_queue(d);
            CHECK(!d.read_event_for(20ms));
        }
        d.print("rest");
        CHECK(d.read_key() == key(U'🔑'));
        for (char32_t next : {U'X', U'A'}) {
            if (test == "lossy")
                CHECK(d.read_key() == key(U'�'));
            else
                expect(errc::encoding, [&] { d.read_key(); });
            CHECK(d.key_pending());
            CHECK(!d.read_event_until(0ms));
            CHECK(d.read_key() == key(next));
        }
        CHECK(!d.read_event_for(30ms));
        auto lead = d.read_byte_event(0ms, input_mode::raw);
        CHECK(lead && lead->byte == 0xc3);
        d.print("modes");
        auto mapped = d.read_byte_event(1s, input_mode::cp437);
        CHECK(mapped && mapped->byte == 0x82 && mapped->source == origin::remote);
        auto ctrl = d.read_byte_event_until(d.elapsed() + 1s, input_mode::cp437_raw_controls);
        CHECK(ctrl && !ctrl->extended && ctrl->byte == 5);
        auto up = d.read_byte_event(1s, input_mode::cp437);
        CHECK(up && up->extended && up->byte == OD_KEY_UP);
        CHECK(d.read_byte_event(1s).value().byte == 0xc3);
        CHECK(d.read_byte_event(1s).value().byte == 0xa9);
        CHECK(d.read_key() == key(U'�'));
        d.print("partial");
        await_queue(d);
        CHECK(!d.read_byte_event(30ms, input_mode::cp437));
        CHECK(!d.read_byte_event_until(0ms, input_mode::raw));
        CHECK(d.read_byte_event(0ms, input_mode::raw).value().byte == 0xf0);
        d.print("sync");
        CHECK(d.read_byte_event(1s, input_mode::cp437).value().byte == 'Z');
        d.print("line");
        CHECK(d.read_line(3) == "Aé");
    }
    d.finish();
    std::cout << "completed\n";
}
