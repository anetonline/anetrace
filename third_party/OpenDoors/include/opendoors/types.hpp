#ifndef OPENDOORS_TYPES_HPP
#define OPENDOORS_TYPES_HPP

#include <chrono>
#include <optional>
#include <stdexcept>
#include <string>
#include <string_view>
#include <variant>
#include <vector>

namespace opendoors {

enum class errc {
    invalid_argument, already_initialized, wrong_thread, initialization,
    encoding, unsupported, disconnected, session_ended, timeout, native,
    cleanup, help_requested
};

class error : public std::runtime_error {
    errc code_;
    std::string operation_;
    std::optional<int> native_;

public:
    error(errc code, std::string_view operation, std::optional<int> native = {})
        : std::runtime_error(std::string(operation) +
              (native ? " (OpenDoors error " + std::to_string(*native) + ")" : "")),
          code_(code), operation_(operation), native_(native) {}

    errc code() const noexcept { return code_; }
    std::string_view operation() const noexcept { return operation_; }
    std::optional<int> native_code() const noexcept { return native_; }
};

enum class encoding { cp437, utf8 };
enum class encoding_errors { strict, replace };
enum class telnet_binary { none, receive, transmit, both };
enum class connection { local, connected, disconnected };

struct telnet_info {
    telnet_binary mode;
    bool reported;
};

class send_error : public error {
    std::size_t accepted_;

public:
    send_error(const error& cause, std::size_t accepted)
        : error(cause), accepted_(accepted) {}
    std::size_t accepted() const noexcept { return accepted_; }
};

struct user_info {
    std::string name, alias, location;
    std::string name_bytes;
    std::optional<std::string> id;
    unsigned security;
};

struct system_info {
    std::string name, sysop;
    unsigned node;
};

struct terminal_info {
    unsigned columns, rows;
    bool ansi, rip;
    encoding charset;
};

struct at_maximum {
    bool operator==(const at_maximum&) const = default;
};
using time_balance = std::variant<std::chrono::minutes, at_maximum>;

struct inactivity_policy {
    std::chrono::seconds timeout{}, warning{};
    bool operator==(const inactivity_policy&) const = default;
};

enum class destination { both, local, remote };
enum class color : unsigned char {
    black, blue, green, cyan, red, magenta, brown, light_gray,
    dark_gray, light_blue, light_green, light_cyan, light_red, light_magenta,
    yellow, white
};

struct position {
    int row, column;
    bool operator==(const position&) const = default;
};

struct rect {
    int left, top, right, bottom;
};

struct screen_cell {
    char32_t character;
    unsigned char attribute;
};

class door;

class screen_snapshot {
    friend class door;
    const door* owner_;
    unsigned columns_, rows_;
    std::vector<unsigned char> bytes_;

    screen_snapshot(const door* owner, terminal_info t, std::size_t size)
        : owner_(owner), columns_(t.columns), rows_(t.rows), bytes_(size) {}
};

enum class notification_kind {
    chat_started, chat_ended, time_message, disconnected, session_ending, overflow
};

struct notification {
    notification_kind kind;
    std::string text;
    std::size_t dropped{};
};

enum class extended_key : unsigned char {
    shift_tab = 0x0f, f1 = 0x3b, f2, f3, f4, f5, f6, f7, f8, f9, f10,
    home = 0x47, up, page_up, left = 0x4b, right = 0x4d,
    end = 0x4f, down, page_down, insert, del, f11 = 0x85, f12
};

using key = std::variant<char32_t, extended_key>;
enum class origin { local, remote };

struct event {
    key value;
    origin source;
};

} // namespace opendoors
#endif
