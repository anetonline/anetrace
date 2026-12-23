#include "check.hpp"
#include <fstream>
#include <memory>

using namespace opendoors;
using namespace std::chrono_literals;
using namespace std::string_view_literals;

void display(door& d)
{
    d.clear_screen();
    CHECK(d.parse_color("bright red on blue") == 0x1c);
    d.print_markup("`bright red on blue`100%");
    CHECK(d.cell(0, 3).character == U'%' && d.cell(0, 3).attribute == 0x1c);
    d.repeat(U'é', 256);
    CHECK(d.cell(3, 19).character == U'é');
    d.put_byte('X');
    d.emulate_byte('Y');
    CHECK(d.cell(3, 21).character == U'Y');
    auto saved = d.save_local_screen();
    d.clear_screen();
    d.restore_local_screen(saved);
    CHECK(d.cell(0, 3).character == U'%');
    auto cells = d.read_cells({0, 0, 1, 1});
    CHECK(cells.size() == 4 && cells[2].character == U'é');
    cells[1] = {U'─', 0x27};
    d.write_cells({4, 4, 5, 5}, cells);
    CHECK(d.cell(4, 5).character == U'─' && d.cell(4, 5).attribute == 0x27);
    d.scroll({4, 4, 5, 5}, 1, scroll_mode::preserve);
    CHECK(d.cell(4, 5).character == U'é' && d.cell(5, 5).character == U'é');
    expect(errc::invalid_argument, [&] { d.write_cells({0, 0, 0, 0}, cells); });
    expect(errc::invalid_argument, [&] { d.read_cells({-1, 0, 1, 1}); });
    expect(errc::encoding, [&] { d.repeat(U'☃', 1); });
    {
        auto w = d.open_window({0, 0, 15, 6}, "Box");
        CHECK(d.cell(0, 0).character != U'1');
    }
    CHECK(d.cell(0, 0).character == U'1');
    expect(errc::invalid_argument, [&] { (void)d.open_window({0, 0, 1, 1}); });
    std::ofstream("parts.asc") << "@#ONE\nfirst\n@#TWO\nsecond\n";
    d.send_file_section("parts.asc", "TWO");
    CHECK(!d.menu_bytes("parts.asc", "A\r", false));
    std::ofstream("files.bbs") << "parts.asc   Demo\n";
    d.list_files("files.bbs");
}

void interactive(door& d)
{
    CHECK(d.screen_snapshot_size() > 0);
    d.print("field-start");
    auto result = d.edit_field({2, 0}, "##", "1");
    CHECK(result.action == edit_action::accepted && result.text == "12");
    expect(errc::invalid_argument, [&] {
        (void)d.edit_field({-1, 0}, "U", "", {.cp437 = true});
    });
    d.print("bytes-start");
    CHECK(static_cast<unsigned char>(d.key_byte()) == 0xc3);
    CHECK(static_cast<unsigned char>(d.key_byte()) == 0xa9);
    d.print("latin-start");
    CHECK(d.edit_field({2, 0}, "U", "", {.cp437 = true}).text == "\xc3\x89");
    d.print("free-start");
    CHECK(d.edit_field({2, 0}, "U#", "", {.unrestricted = true}).text == "a!");
    d.print("popup-start");
    CHECK(d.popup_menu({0, 0}, "Test", "^Yes|^No", {.keep = true}) == popup_result{std::size_t{1}});
    d.dismiss_popup();
    d.print("editor-start");
    int menus = 0;
    multiline_options options;
    options.capacity = 4;
    options.grow = true;
    options.cp437 = true;
    options.on_menu = [&] { return ++menus == 2; };
    CHECK(d.edit_multiline("", options) == "h\xc3\xa9llo");
    CHECK(menus == 2);
    d.print("range-start");
    CHECK(d.input_bytes(4, '0', '9') == "42");
    for (auto invalid : {"", "\n", "\n\n"})
        expect(errc::invalid_argument, [&] { (void)d.answer_byte(invalid); });
    d.print("answer-start");
    CHECK(d.answer_byte("\r") == '\r');
    CHECK(d.answer_byte("\nY\r") == 'Y');
    d.print("key-start");
    CHECK(d.key_byte() == 'z');
    d.print("event-start");
    auto e = d.read_byte_event_until(d.elapsed() + 3s, input_mode::raw);
    CHECK(e && e->byte == 0 && !e->extended && e->source == origin::remote);
}

int main(int argc, char** argv)
{
    CHECK(argc == 2);
    if (std::string_view(argv[1]) == "interactive") {
        door::builder().silent().run(interactive);
        return 0;
    }
    if (std::string_view(argv[1]) == "startup") {
        std::ofstream("settings.cfg") << "CUSTOM value\n";
        bool configured = false, finished = false;
        auto owned = std::make_shared<int>(42);
        std::weak_ptr<int> captured = owned;
        hooks callbacks;
        callbacks.config = [&](std::string_view key, std::string_view value) {
            configured = key == "CUSTOM" && value.starts_with("value");
        };
        callbacks.before_exit = [&, owned](exit_fields& record) {
            finished = *owned == 42 && record.get(fields::user_name) == "Fixture";
            record.set(fields::user_group, 5);
        };
        auto d = door::builder().local().silent().configuration("settings.cfg").enable_logging()
            .callbacks(callbacks).native_command_line("-USERNAME Fixture").open();
        callbacks = {}; // Drop the application's own copy of the capture.
        owned.reset();
        CHECK(!captured.expired());
        CHECK(configured && d.user().name == "Fixture");
        d.log("component log");
        d.finish();
        CHECK(finished && captured.expired());
        std::cout << "completed\n";
        return 0;
    }
    auto args = split_command_line("one two");
    CHECK(args.size() == 3 && args[1] == "one" && args[2] == "two");
    expect(errc::invalid_argument, [] { split_command_line("a\0b"sv); });
    expect(errc::invalid_argument, [] { door::builder().port(256); });
    expect(errc::invalid_argument, [] { door::builder().set(fields::user_name, std::string(36, 'a')); });
    expect(errc::invalid_argument, [] { door::builder().set(fields::user_group, -1); });
    auto builder = door::builder().local().silent().port(0).eight_bit(false)
        .set(fields::user_group, 42).set(fields::user_comment, "Café")
        .set(fields::before_chat, "Begin").registry("test.reg")
        .set(fields::page_len, 17).set(fields::page_pausing, false)
        .set(fields::inactivity, 60).set(fields::inactive_warning, 5)
        .set(fields::inactivity_warning, "Still here?");
#ifdef ODPLAT_WIN32
    builder.enable_personalities();
    builder.set(fields::cmd_show, 1);
#endif
    auto d = builder.open();
    CHECK(d.get(fields::user_group) == 42 && d.get(fields::user_comment) == "Café");
    CHECK(d.get(fields::before_chat) == "Begin");
    CHECK(d.get(fields::inactivity_warning) == "Still here?");
    CHECK(d.inactivity() == (inactivity_policy{60s, 5s}));
    CHECK(d.get(fields::page_len) == 17 && !d.get(fields::page_pausing));
    auto address = d.get(fields::user_address);
    address[2] = "Ottawa";
    d.set(fields::user_address, address);
    CHECK(d.get(fields::user_address)[2] == "Ottawa");
    auto flags = d.get(fields::user_flags);
    flags[2] = 0xff;
    d.set(fields::user_flags, flags);
    CHECK(d.get(fields::user_flags) == flags);
    CHECK(!d.eight_bit());
    d.set_eight_bit(true);
    CHECK(d.eight_bit());
    CHECK(!d.local_display_is_tty());
    d.autodetect();
    expect(errc::unsupported, [&] { d.set_dtr(true); });
    d.set(fields::okaytopage, paging::hours);
    CHECK(d.get(fields::okaytopage) == paging::hours);
    CHECK(d.get(fields::disable).contains(feature::name_prompt));
    d.set(fields::time_warning, "%d minutes left");
    expect(errc::invalid_argument, [&] { d.set(fields::time_warning, "%s"); });
    expect(errc::invalid_argument, [&] { d.set(fields::pagestartmin, 1440); });
    d.set(fields::user_menustackpointer, 49);
    expect(errc::invalid_argument, [&] { d.set(fields::user_menustackpointer, 50); });
    expect(errc::invalid_argument, [&] { d.read_event_until(-1ms); });
    expect(errc::invalid_argument, [&] { multiline_options o; o.capacity = 2; d.edit_multiline("ab", o); });
    CHECK(!d.read_byte_event(0ms));
    CHECK(!d.read_event_until(d.elapsed()));
    CHECK(d.set_unsolicited_output(false));
    CHECK(!d.set_unsolicited_output(true));
    auto request = d.request_reservation("one");
    CHECK(request.wait_until(d.elapsed() + 1s));
    request.release();
    expect(errc::invalid_argument, [&] { request.wait_for(0ms); });
    d.open_log("late.log");
    d.log("late");
    display(d);
    expect(errc::unsupported, [&] { auto bitmap = d.open_bitmap({32, 16, 2}); });
    expect(errc::invalid_argument, [&] { auto bitmap = d.open_bitmap({0, 0, 0}); });
#ifndef _WIN32
    expect(errc::unsupported, [&] { d.set_status_line(status_line::normal); });
    expect(errc::unsupported, [&] { d.set_personality("STANDARD"); });
    CHECK(d.spawn("/bin/sh", {"sh", "-c", "exit 7"}) == 7);
    d.run_command("true");
#endif
#if defined(ODPLAT_WIN32) && defined(OD_WIN32_STATIC) && defined(OD_WINDOWS_CONSOLE)
    CHECK(!console::user_age());
    console::set_status_text("Node 1");
    CHECK(console::status_text() == "Node 1");
    console::add_key(0x7e00);
    console::remove_key(0x7e00);
    console::set_cursor({0, 0});
    console::set_attribute(7);
    console::print("test");
    auto block = console::read_cells({0, 0, 3, 0});
    CHECK(block[0].character == U't');
    console::write_cells({0, 1, 3, 1}, block);
    console::refresh();
#endif
    d.finish(3);
    expect(errc::session_ended, [&] { d.get(fields::user_comment); });
    std::cout << "completed\n";
}
