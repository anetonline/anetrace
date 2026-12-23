#include "check.hpp"
#include <thread>

using namespace opendoors;
static tODControl control{};
static std::string_view scenario;
static int exits, starts;

static std::span<const detail::sample> samples;
extern "C" BOOL ODCALL od_get_input(tODInputEvent* input, tODMilliSec, WORD)
{
    CHECK(!samples.empty());
    auto s = samples.front();
    samples = samples.subspan(1);
    input->bFromRemote = s.remote;
    input->EventType = EVENT_CHARACTER;
    input->chKeyPress = static_cast<char>(s.byte);
    return true;
}
extern "C" BOOL ODCALL od_get_input_until(tODInputEvent*, DWORD, WORD, WORD)
{
    CHECK(false);
    return false;
}
extern "C" void ODCALL od_get_time(DWORD*, WORD*) { CHECK(false); }
extern "C" void ODCALL od_disp(const char*, INT, BOOL) {}

static void interleaved_lines(door& d)
{
    constexpr detail::sample remote_cr{true, false, '\r'}, local_cr{false, false, '\r'};
    constexpr detail::sample remote_lf{true, false, '\n'}, local_lf{false, false, '\n'};
    constexpr detail::sample keys[]{
        remote_cr, local_cr, remote_lf, local_lf, {true, false, 'X'}, remote_lf,
        remote_cr, local_cr, local_lf, local_lf, remote_lf, {true, false, 'Y'},
        local_cr, remote_cr, remote_lf, remote_lf, local_lf, {false, false, 'Z'}
    };
    samples = keys;
    CHECK(d.read_line(8).empty());
    CHECK(d.read_line(8).empty());
    CHECK(d.read_line(8) == "X");

    CHECK(d.read_line(8).empty());
    CHECK(d.read_line(8).empty());
    auto byte = d.read_byte_event(std::nullopt, input_mode::raw);
    CHECK(byte && byte->source == origin::local && byte->byte == '\n');
    CHECK(d.read_key() == key(U'\n'));
    CHECK(d.read_key() == key(U'Y'));

    CHECK(d.read_line(8).empty());
    CHECK(d.read_line(8).empty());
    std::byte raw{};
    CHECK(d.read_raw(std::span(&raw, 1), std::nullopt) == 1 && raw == std::byte{10});
    CHECK(d.read_key() == key(U'\n'));
    CHECK(d.read_key() == key(U'Z'));
    CHECK(samples.empty());
}

extern "C" tODControl* ODCALL od_control_get() { return &control; }
extern "C" BOOL ODCALL od_set_telnet_binary_fallback(BOOL rx, BOOL tx)
{
    CHECK(!starts && rx && !tx);
    return true;
}
extern "C" BOOL ODCALL od_carrier()
{
    CHECK(control.od_error == 0);
    if (scenario == "carrier_error")
        control.od_error = ERR_GENERALFAILURE;
    return false;
}
extern "C" tODSendResult ODCALL od_send(const void*, INT size, INT* accepted, tODMilliSec timeout)
{
    CHECK(size == 4 && control.od_error == 0);
    CHECK(timeout == (scenario == "partial" ? 1u : OD_NO_TIMEOUT));
    *accepted = 2;
    if (scenario == "interrupted")
        control.od_before_exit();
    control.od_error = ERR_GENERALFAILURE;
    return OD_SEND_ERROR;
}
extern "C" BOOL ODCALL od_reserve_configure(const char*) { return true; }
extern "C" BOOL ODCALL od_log_open()
{
    CHECK(starts == 1 && scenario == "log_open");
    control.od_error = ERR_FILEOPEN;
    return false;
}
extern "C" void ODCALL od_init()
{
    ++starts;
    if (scenario == "callbacks")
        control.od_no_file_func();
    if (scenario == "startup")
        control.od_error = ERR_GENERALFAILURE;
    if (scenario == "disconnect")
        control.od_before_exit();
}
extern "C" void ODCALL od_set_input_utf8(BOOL enabled)
{
    CHECK(starts == 1 && !enabled);
}
extern "C" void ODCALL od_kernel() {}
extern "C" void ODCALL od_exit(INT status, BOOL hangup)
{
    CHECK(!status && !hangup);
    CHECK(control.od_error == 0);
    ++exits;
    control.od_before_exit();
    if (scenario == "shutdown" || scenario == "both")
        control.od_error = ERR_FILEOPEN;
}

static int window_removals;
extern "C" void* ODCALL od_window_create(INT, INT, INT, INT, char*, BYTE, BYTE, BYTE, INT)
{
    if (scenario == "window_callback")
        control.od_ker_exec();
    return &window_removals;
}
extern "C" BOOL ODCALL od_window_remove(void* handle)
{
    CHECK(handle == &window_removals);
    ++window_removals;
    if (scenario == "window_callback") {
        CHECK(exits == 0);
        return true;
    }
    CHECK(exits == 1);
    control.od_error = ERR_GENERALFAILURE;
    return false;
}

struct ODBitmap {};
static ODBitmap display;
static int frames, closed, inputs;
extern "C" int ODCALL od_local_bitmap_open(const tODBitmapMode* m, tODBitmap** out)
{
    CHECK(m->width == 2 && m->height == 2 && m->palette_size == 2);
    CHECK(m->aspect_width == 4 && m->aspect_height == 3 && m->pixel_format == OD_BITMAP_INDEX8);
    *out = &display;
    return OD_BITMAP_OK;
}
extern "C" int ODCALL od_local_bitmap_present(tODBitmap* b, const tODBitmapFrame* f)
{
    CHECK(b == &display && f->length == 5 && f->stride == 3 && f->pixels[4] == 1);
    CHECK(f->palette[1].blue == 123);
    return ++frames == 1 ? OD_BITMAP_OK : OD_BITMAP_ERROR;
}
extern "C" int ODCALL od_local_bitmap_wait(tODBitmap* b, tODBitmapEvent* e, tODMilliSec ms)
{
    CHECK(b == &display && ms == 5);
    switch (++inputs) {
    case 1: return OD_BITMAP_TIMEOUT;
    case 2: e->type = OD_BITMAP_CHARACTER; e->data.key = 0x82; break;
    case 3: e->type = OD_BITMAP_EXTENDED_KEY; e->data.key = OD_KEY_LEFT; break;
    case 4: e->type = OD_BITMAP_MOUSE_WHEEL; e->data.mouse = {5, 7, 0, -2, OD_BITMAP_MOUSE_X1}; break;
    default: e->type = OD_BITMAP_CLOSE;
    }
    return OD_BITMAP_OK;
}
extern "C" int ODCALL od_local_bitmap_set_pointer_visible(tODBitmap* b, BOOL visible)
{
    CHECK(b == &display);
    return visible ? OD_BITMAP_OK : OD_BITMAP_UNAVAILABLE;
}
extern "C" void ODCALL od_local_bitmap_close(tODBitmap* b)
{
    CHECK(b == &display && !closed++);
}

void graphics(door& d)
{
    using namespace std::chrono_literals;
    auto image = d.open_bitmap({2, 2, 2, 4, 3});
    const unsigned char pixels[]{0, 1, 255, 0, 1};
    const rgb colors[]{{0, 0, 0}, {1, 2, 123}};
    expect(errc::invalid_argument, [&] { image.present(pixels, colors, 4); });
    expect(errc::invalid_argument, [&] { image.present(pixels, {}, 3); });
    image.present(pixels, colors, 3);
    expect(errc::native, [&] { image.present(pixels, colors, 3); });
    image.pointer_visible(true);
    expect(errc::unsupported, [&] { image.pointer_visible(false); });
    CHECK(!image.wait(5ms));
    CHECK(std::get<char32_t>(*image.wait(5ms)) == U'\u00e9');
    CHECK(std::get<extended_key>(*image.wait(5ms)) == extended_key::left);
    auto mouse = std::get<opendoors::mouse_event>(*image.wait(5ms));
    CHECK(mouse.x == 5 && mouse.wheel_y == -2 && mouse.pressed(mouse_button::x1));
    CHECK(std::holds_alternative<close_request>(*image.wait(5ms)));
}

extern "C" void ODCALL od_chat()
{
    control.od_cbefore_chat();
    control.od_cafter_chat();
}
extern "C" BOOL ODCALL od_add_personality(const char* name, BYTE top, BYTE bottom,
                                         OD_PERSONALITY_PROC* fn)
{
    CHECK(std::string_view(name) == "TEST" && top == 1 && bottom == 22);
    fn(PEROP_INITIALIZE);
    return true;
}

int main(int argc, char** argv)
{
    CHECK(argc == 2);
    scenario = argv[1];
    auto cfg = door::builder().silent().local();
    if (scenario == "interleaved") {
        auto d = door::builder().open();
        control.baud = 9600;
        interleaved_lines(d);
    } else if (scenario == "window_callback") {
        hooks h;
        h.kernel = [] { throw 42; };
        auto d = cfg.callbacks(h).open();
        try {
            auto w = d.open_window({0, 0, 16, 5});
            CHECK(false);
        } catch (int value) {
            CHECK(value == 42);
        }
        CHECK(window_removals == 1);
    } else if (scenario == "window_late") {
        auto d = cfg.open();
        {
            auto w = d.open_window({0, 0, 16, 5});
            d.finish();
            w.close();
            w.close();
        }
        CHECK(window_removals == 1);
    } else if (scenario == "bitmap") {
        auto d = cfg.open();
        graphics(d);
        CHECK(closed == 1);
    } else if (scenario == "callbacks") {
        int count = 0;
        hooks h;
        h.no_file = [](startup_fields& settings) {
            settings.set(fields::user_name, "Fallback");
            settings.custom();
        };
        h.configure = [] { throw 42; };
        h.before_chat = [&] { ++count; };
        h.after_chat = [] { throw 12; };
        h.local_input = [&](int n) { count += n; };
        auto d = cfg.callbacks(h).notifications().hotkey(123, [&] { ++count; })
            .add_personality("TEST", 0, 21, [&](personality_action a) {
                CHECK(a == personality_action::initialize);
                ++count;
            }).open();
        CHECK(control.od_info_type == CUSTOM && std::string_view(control.user_name) == "Fallback");
        std::thread([] { control.od_config_callback(); }).join();
        try { d.poll(); CHECK(false); }
        catch (int value) { CHECK(value == 42); }
        CHECK(count == 1 && control.od_num_keys == 1 && control.od_hot_key[0] == 123);
        control.od_hot_function[0]();
        control.od_local_input(3);
        try { d.chat(); CHECK(false); }
        catch (int value) { CHECK(value == 12); }
        CHECK(count == 6 && d.drain_notifications().size() == 2);
        d.poll();
    } else if (scenario == "startup" || scenario == "disconnect") {
        expect(scenario == "startup" ? errc::initialization : errc::session_ended,
               [&] { cfg.open(); });
        CHECK(exits == 0);
    } else if (scenario == "log_open") {
        auto e = expect(errc::native, [&] { cfg.log_file("missing/log").open(); });
        CHECK(e.native_code() == ERR_FILEOPEN && exits == 1);
    } else if (scenario == "carrier_error" || scenario == "lost") {
        auto d = door::builder().notifications().telnet_binary_fallback(telnet_binary::receive).open();
        control.baud = 9600;
        control.od_error = ERR_UNSUPPORTED;
        if (scenario == "lost") {
            CHECK(d.connection() == connection::disconnected);
            CHECK(d.connection() == connection::disconnected);
            auto events = d.drain_notifications();
            CHECK(events.size() == 1 && events.front().kind == notification_kind::disconnected);
        } else
            CHECK(expect(errc::native, [&] { d.connection(); }).native_code() == ERR_GENERALFAILURE);
    } else if (scenario == "partial" || scenario == "interrupted") {
        auto d = door::builder().open();
        control.baud = 9600;
        std::array<std::byte, 4> bytes{};
        try {
            if (scenario == "partial")
                d.write_raw(bytes, std::chrono::nanoseconds(1));
            else
                d.write_raw(bytes);
            CHECK(false);
        }
        catch (const send_error& e) {
            CHECK(e.accepted() == 2);
            CHECK(e.code() == (scenario == "partial" ? errc::native : errc::session_ended));
        }
    } else if (scenario == "stale") {
        cfg.run([](door&) { control.od_error = ERR_UNSUPPORTED; });
    } else if (scenario == "both") {
        try {
            cfg.run([](door&) { throw 33; });
            CHECK(false);
        } catch (const cleanup_error& e) {
            CHECK(e.code() == errc::cleanup);
            try { std::rethrow_exception(e.application()); }
            catch (int value) { CHECK(value == 33); }
            auto failure = expect(errc::native, [&] { std::rethrow_exception(e.cleanup()); });
            CHECK(failure.native_code() == ERR_FILEOPEN);
        }
    } else {
        auto d = cfg.open();
        auto e = expect(errc::native, [&] { d.finish(); });
        CHECK(e.operation() == "shutdown" && e.native_code() == ERR_FILEOPEN);
        d.finish();
    }
    expect(errc::already_initialized, [&] { cfg.open(); });
    CHECK(starts == 1);
    CHECK(exits == (scenario == "startup" || scenario == "disconnect" || scenario == "interrupted" ? 0 : 1));
    std::cout << "completed\n";
}
