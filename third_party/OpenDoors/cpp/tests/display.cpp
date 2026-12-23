#include "check.hpp"
#include <fstream>
#include <limits>
#include <version>
#if defined(__cpp_lib_format) && __cpp_lib_format >= 202106L
#include <format>
#endif

using namespace opendoors;
using namespace std::literals;

static_assert(static_cast<int>(color::black) == D_BLACK);
static_assert(static_cast<int>(color::blue) == D_BLUE);
static_assert(static_cast<int>(color::green) == D_GREEN);
static_assert(static_cast<int>(color::cyan) == D_CYAN);
static_assert(static_cast<int>(color::red) == D_RED);
static_assert(static_cast<int>(color::magenta) == D_MAGENTA);
static_assert(static_cast<int>(color::brown) == D_BROWN);
static_assert(static_cast<int>(color::light_gray) == D_GREY);
static_assert(static_cast<int>(color::dark_gray) == L_BLACK);
static_assert(static_cast<int>(color::light_blue) == L_BLUE);
static_assert(static_cast<int>(color::light_green) == L_GREEN);
static_assert(static_cast<int>(color::light_cyan) == L_CYAN);
static_assert(static_cast<int>(color::light_red) == L_RED);
static_assert(static_cast<int>(color::light_magenta) == L_MAGENTA);
static_assert(static_cast<int>(color::yellow) == L_YELLOW);
static_assert(static_cast<int>(color::white) == L_WHITE);

void screen(door& d)
{
    d.clear_screen();
    d.set_color(color::yellow, color::blue);
    d.print("42% `red`");
    CHECK(d.cursor() == (position{0, 9}));
    CHECK(d.cell(0, 2).character == U'%');
    CHECK(d.cell(0, 3).attribute == 0x1e);
    d.set_attribute(7);
    d.set_cursor(1, 0);
    d.println("é┌─┐");
    CHECK(d.cursor() == (position{2, 0}));
    CHECK(d.cell(1, 0).character == U'é');
    CHECK(d.cell(1, 2).character == U'─');
    expect(errc::encoding, [&] { d.print("prefix☃"); });
    expect(errc::encoding, [&] { d.println("prefix\xff"); });
    CHECK(d.cursor() == (position{2, 0}));
    for (int n : {-1, 65535, std::numeric_limits<int>::max()}) {
        expect(errc::invalid_argument, [&] { d.set_cursor(n, 0); });
        expect(errc::invalid_argument, [&] { d.cell(0, n); });
    }
    expect(errc::invalid_argument, [&] { d.draw_box({2, 2, 1, 3}); });
    expect(errc::invalid_argument, [&] { d.draw_box({2, 2, 80, 3}); });
    expect(errc::invalid_argument, [&] { d.draw_box({2, 2, 4, 25}); });
    expect(errc::invalid_argument, [&] { d.scroll({0, 3, 2, 1}, 1); });
    expect(errc::unsupported, [&] { d.write_encoded("no", destination::local); });
    expect(errc::unsupported, [&] { d.write_emulated("no", destination::remote); });
    expect(errc::invalid_argument, [&] { d.write_emulated("no\0"sv); });
    d.write_emulated("\x1b[3;1Hxyz");
    CHECK(d.cell(2, 0).character == U'x');
    d.set_cursor(2, 1);
    d.clear_line();
    CHECK(d.cell(2, 1).character == U' ');
    d.scroll({0, 0, 4, 2}, 1);
    CHECK(d.cell(0, 0).character == U'é');
    d.draw_box({1, 4, 9, 9});
    CHECK(d.cell(4, 1).character != U' ');
    d.set_cursor(12, 0);
    d.write_encoded("\x82");
    CHECK(d.cell(12, 0).character == U'é');
#if defined(__cpp_lib_format) && __cpp_lib_format >= 202106L
    d.println(std::format("{}", 42));
    CHECK(d.cell(12, 1).character == U'4');
    d.print("{:02d}", 7);
    d.println(" {}!", "Ada");
    CHECK(d.cell(13, 0).character == U'0');
    CHECK(d.cell(13, 3).character == U'A');
    CHECK(d.cursor() == (position{14, 0}));
#endif
}

int main(int argc, char** argv)
{
    CHECK(argc >= 2);
    std::string_view scenario(argv[1]);
    auto cfg = door::builder().silent();
    if (scenario == "local_encoding") {
        CHECK(argc == 3);
        cfg.local();
        std::string_view requested(argv[2]);
        if (requested == "utf8")
            cfg.text_encoding(encoding::utf8);
        else if (requested == "cp437")
            cfg.text_encoding(encoding::cp437);
        else
            CHECK(requested == "default");
        auto d = cfg.open();
        d.print("[é─]");
        std::cout << (d.terminal().charset == encoding::utf8 ? "utf8" : "cp437");
        d.finish();
        return 0;
    }
    CHECK(argc == 2);
    if (scenario == "local_screen")
        cfg.local();
    if (scenario == "utf8" || scenario == "cp437")
        cfg.errors(encoding_errors::replace);
    auto d = cfg.open();
    if (scenario == "local_screen") {
        screen(d);
        expect(errc::unsupported, [&] { d.write_encoded("remote", destination::remote); });
    } else if (scenario == "screen") {
        CHECK(d.connection() == connection::connected);
        screen(d);
        d.set_cursor(24, 79);
        auto saved = d.save_screen();
        d.clear_screen();
        CHECK(d.cell(0, 0).character == U' ');
        od_control_get()->user_screenwidth = 79;
        expect(errc::invalid_argument, [&] { d.restore_screen(saved); });
        od_control_get()->user_screenwidth = 80;
        d.restore_screen(saved);
        CHECK(d.cell(0, 0).character == U'é');
        CHECK(d.cursor() == (position{24, 79}));
    } else if (scenario == "plain" || scenario == "file") {
        if (scenario == "plain") {
            CHECK(!d.terminal().ansi);
            expect(errc::unsupported, [&] { d.set_attribute(4); });
            expect(errc::unsupported, [&] { d.draw_box({0, 0, 2, 2}); });
        }
        std::ofstream("greet.ans") << "graphics";
        std::ofstream("greet.asc") << "plain";
        expect(errc::native, [&] { d.send_file("missing"); });
        expect(errc::invalid_argument, [&] { d.send_file("greet\0"sv); });
        d.send_file("greet");
    } else {
        d.write_emulated("private", destination::local);
        d.println("%`red`{}é─☃");
        CHECK(d.cell(0, 8).character == U'é');
        CHECK(d.cell(0, 9).character == U'─');
        d.print("LF\nCR\rX\r");
        d.print("\nY");
        d.println();
        auto before = d.cursor();
        d.write_encoded("R\0T"sv, destination::remote);
        CHECK(d.cursor() == before);
    }
    d.finish();
    expect(errc::session_ended, [&] { d.print(""); });
    std::cout << "completed\n";
}
