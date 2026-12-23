#ifndef OPENDOORS_DETAIL_HOOKS_HPP
#define OPENDOORS_DETAIL_HOOKS_HPP

#include "../options.hpp"
#include "../fields.hpp"
#include <exception>
#include <mutex>
#include <utility>

namespace opendoors {

namespace detail {
void missing_file() noexcept;
void write_back() noexcept;
}

class startup_fields {
    friend void detail::missing_file() noexcept;
    tODControl& control_;
    explicit startup_fields(tODControl& c) : control_(c) {}

public:
    startup_fields(const startup_fields&) = delete;
    template<class Tag>
    auto get(Tag) const { return detail::read_setting<Tag>(control_, encoding_errors::strict); }

    void custom() { control_.od_info_type = CUSTOM; }

    template<class Tag, class V>
        requires (Tag::permissions == detail::access::both || Tag::permissions == detail::access::startup)
    void set(Tag tag, const V& value)
    {
        detail::store_field<Tag>(control_, detail::replacement(tag, value,
            encoding::cp437, encoding_errors::strict));
    }
};

class exit_fields {
    friend void detail::write_back() noexcept;
    tODControl& control_;
    explicit exit_fields(tODControl& c) : control_(c) {}

public:
    exit_fields(const exit_fields&) = delete;

    template<class Tag>
    auto get(Tag) const { return detail::read_setting<Tag>(control_, encoding_errors::strict); }

    template<class Tag, class V> requires (Tag::permissions == detail::access::both)
    void set(Tag tag, const V& value)
    {
        detail::store_field<Tag>(control_, detail::replacement(tag, value,
            detail::setting_encoding<Tag>(control_), encoding_errors::strict));
    }
};

} // namespace opendoors

namespace opendoors::detail {

// V6 has no callback context argument and permits just one session.
// Win32 frame callbacks can report an exception from another thread.
inline hooks handlers;
inline tODControl* callback_control{};
inline std::exception_ptr callback_failure;
inline std::mutex callback_mutex;

inline void capture_failure() noexcept
{
    std::lock_guard lock(callback_mutex);
    if (!callback_failure)
        callback_failure = std::current_exception();
}

template<class F, class... Args>
void dispatch(const F& fn, Args&&... args) noexcept
{
    try {
        if (fn)
            fn(std::forward<Args>(args)...);
    } catch (...) {
        capture_failure();
    }
}

inline void check_callbacks()
{
    std::exception_ptr failure;
    {
        std::lock_guard lock(callback_mutex);
        failure = std::exchange(callback_failure, {});
    }
    if (failure) std::rethrow_exception(failure);
}

inline void missing_file() noexcept
{
    startup_fields settings(*callback_control);
    dispatch(handlers.no_file, settings);
}

inline void write_back() noexcept
{
    exit_fields settings(*callback_control);
    dispatch(handlers.before_exit, settings);
}

inline std::string_view nullable(const char* p) noexcept { return p ? p : ""; }

inline void install_hooks(tODControl& c, const hooks& h, bool notify)
{
    callback_control = &c;
    handlers = h;
    if (notify || h.before_chat)
        c.od_cbefore_chat = [] {
            notices.push(notification_kind::chat_started);
            dispatch(handlers.before_chat);
        };
    if (notify || h.after_chat)
        c.od_cafter_chat = [] {
            notices.push(notification_kind::chat_ended);
            dispatch(handlers.after_chat);
        };
    if (notify || h.time_message)
        c.od_time_msg_func = [](char* text) {
            if (text) notices.push(notification_kind::time_message, text);
            dispatch(handlers.time_message, nullable(text));
        };
    if (h.before_shell) c.od_cbefore_shell = [] { dispatch(handlers.before_shell); };
    if (h.after_shell) c.od_cafter_shell = [] { dispatch(handlers.after_shell); };
    if (h.no_file) c.od_no_file_func = missing_file;
    if (h.configure) c.od_config_callback = [] { dispatch(handlers.configure); };
    if (h.help) c.od_help_callback = [] { dispatch(handlers.help); };
    if (h.kernel) c.od_ker_exec = [] { dispatch(handlers.kernel); };
    if (h.local_input) c.od_local_input = [](INT16 key) { dispatch(handlers.local_input, key); };
    if (h.config) c.od_config_function = [](char* key, char* value) {
        dispatch(handlers.config, nullable(key), nullable(value));
    };
    if (h.command) c.od_cmd_line_handler = [](char* key, char* value) {
        dispatch(handlers.command, nullable(key), nullable(value));
    };
    if (h.command_help) c.od_cmd_line_help_func = [] { dispatch(handlers.command_help); };
    if (h.command_flag) c.od_cmd_line_flag_handler = [](const char* key) -> BOOL {
        try { return handlers.command_flag(nullable(key)); }
        catch (...) {
            capture_failure();
            return false;
        }
    };
}

// Distinct addresses allow the C personality and hotkey tables to dispatch
// each registration even when the native table reorders its entries.
inline std::array<personality_handler, 7> personalities;
inline std::array<std::function<void()>, 16> hotkeys;

// Only the winning session owns these slots. Release captures after V6
// returns from shutdown, or if the session constructor unwinds.
struct hook_lifetime {
    ~hook_lifetime()
    {
        handlers = {};
        hotkeys = {};
        personalities = {};
    }
};

template<std::size_t... I>
constexpr auto personality_callbacks(std::index_sequence<I...>)
{
    return std::array<OD_PERSONALITY_PROC*, sizeof...(I)>{
        +[](BYTE action) { dispatch(personalities[I], personality_action(action)); }...};
}

template<std::size_t... I>
constexpr auto key_callbacks(std::index_sequence<I...>)
{
    return std::array<void(*)(), sizeof...(I)>{+[] { dispatch(hotkeys[I]); }...};
}

} // namespace opendoors::detail
#endif
