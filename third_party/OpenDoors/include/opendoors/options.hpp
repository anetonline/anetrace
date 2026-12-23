#ifndef OPENDOORS_OPTIONS_HPP
#define OPENDOORS_OPTIONS_HPP

#include "types.hpp"
#include <array>
#include <functional>
#include <cstdint>

namespace opendoors {

enum class scroll_mode { clear, preserve };
struct window_style {
    unsigned char border{0x1f}, title{0x1e}, interior{0x17};
};

class local_screen {
    friend class door;
    std::array<unsigned char, 4004> data_{};
    local_screen() = default;
};

struct popup_options {
    bool cancel{}, pulldown{}, keep{};
    int level{};
};
enum class popup_navigation { cancel, left, right };
using popup_result = std::variant<std::size_t, popup_navigation>;

enum class input_mode { translated, raw, raw_controls, cp437, cp437_raw_controls };
struct byte_event {
    unsigned char byte;
    bool extended;
    origin source;
};
enum class edit_action { cancelled, accepted, previous, next };
struct edit_result {
    edit_action action;
    std::string text;
};
struct field_options {
    unsigned char normal{7}, highlight{0x70};
    char blank{' '};
    bool no_redraw{}, field_mode{}, strict{}, password{}, cancel{}, fill{},
         auto_enter{}, auto_delete{}, keep_blank{}, permanent_literals{},
         leave_blank{}, show_size{}, cp437{}, unrestricted{};
};
enum class text_format { paragraphs, lines, ftsc, no_wrap };
struct multiline_options {
    std::optional<rect> area;
    text_format format{};
    std::size_t capacity{4096};
    bool grow{};
    std::function<bool()> on_menu; // true finishes editing
    bool cp437{};
};

struct bitmap_mode {
    unsigned width, height, colors{256}, aspect_width{}, aspect_height{};
};
struct rgb {
    unsigned char red, green, blue;
};
enum class mouse_action { move, button, wheel };
enum class mouse_button : unsigned { left = 1, middle = 2, right = 4, x1 = 8, x2 = 16 };
struct mouse_event {
    mouse_action action;
    int x, y, wheel_x, wheel_y;
    unsigned buttons;
    bool pressed(mouse_button b) const noexcept { return (buttons & unsigned(b)) != 0; }
};
struct close_request {};
using bitmap_event = std::variant<char32_t, extended_key, mouse_event, close_request>;

enum class child_mode { wait, asynchronous };
enum class personality { standard, one_row, pcboard, remote_access, wildcat };
enum class status_line { normal, alternate1, alternate2, alternate3, alternate4,
                         alternate5, alternate6, alternate7, hidden };
enum class personality_action : unsigned char {
    display1, display2, display3, display4, display5, display6, display7, display8,
    update1 = 10, update2, update3, update4, update5, update6, update7, update8,
    initialize = 20, custom_key, deinitialize
};
using personality_handler = std::function<void(personality_action)>;

class startup_fields;
class exit_fields;

struct hooks {
    std::function<void(exit_fields&)> before_exit;
    std::function<void()> before_chat, after_chat, before_shell,
        after_shell, configure, help, kernel, command_help;
    std::function<void(startup_fields&)> no_file;
    std::function<void(int)> local_input;
    std::function<void(std::string_view)> time_message;
    std::function<void(std::string_view, std::string_view)> config, command;
    std::function<bool(std::string_view)> command_flag;
};

} // namespace opendoors
#endif
