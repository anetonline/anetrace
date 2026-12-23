#ifndef OPENDOORS_DETAIL_SESSION_HPP
#define OPENDOORS_DETAIL_SESSION_HPP

#include "notifications.hpp"
#include <OpenDoor.h>
#include "hooks.hpp"
#include <atomic>
#include <charconv>
#include <cstdlib>
#include <thread>
#include <type_traits>
#include <utility>

namespace opendoors::detail {

struct setup {
    std::array<char, 40> name{}, version{};
    std::array<char, 60> path{};
    std::optional<int> node;
    std::chrono::minutes maximum{};
    std::optional<inactivity_policy> inactivity;
    std::optional<encoding> charset;
    std::optional<telnet_binary> fallback;
    std::optional<std::array<char, 80>> log_path;
    std::optional<std::string> registry;
    bool local{}, silent{}, notify{}, component_log{};
    hooks callbacks;
    using action = std::function<void(tODControl&)>;
    std::vector<action> startup, live;
    action parse;
    std::vector<std::pair<INT16, std::function<void()>>> keys;
    std::size_t personality_count{};
    encoding_errors policy{};
};

inline void validate(inactivity_policy policy)
{
    if (policy.warning.count() < 0 || policy.warning > policy.timeout ||
        policy.timeout.count() > 32767)
        throw error(errc::invalid_argument, "inactivity policy");
}

inline int number(std::string_view value, int minimum, int maximum)
{
    int result{};
    auto end = value.data() + value.size();
    auto parsed = std::from_chars(value.data(), end, result);
    if (parsed.ec != std::errc{} || parsed.ptr != end || result < minimum ||
        result > maximum || value.front() == '-')
        throw error(errc::invalid_argument, "numeric option");
    return result;
}

#ifndef _WIN32
inline bool utf8_locale(std::string_view name)
{
    // Accept a bare codeset or language_TERRITORY.codeset@modifier.
    name = name.substr(0, name.find('@'));
    if (auto dot = name.rfind('.'); dot != name.npos)
        name.remove_prefix(dot + 1);
    if (name.size() != 4 && name.size() != 5)
        return false;
    std::string codeset(name);
    for (auto& c : codeset)
        if (c >= 'A' && c <= 'Z')
            c = static_cast<char>(c - 'A' + 'a');
    return codeset == "utf8" || codeset == "utf-8";
}
#endif

inline telnet_binary parse_binary(std::string mode)
{
    for (auto& c : mode)
        if (c >= 'A' && c <= 'Z')
            c = static_cast<char>(c - 'A' + 'a');
    if (mode == "none") return telnet_binary::none;
    if (mode == "rx") return telnet_binary::receive;
    if (mode == "tx") return telnet_binary::transmit;
    if (mode == "both") return telnet_binary::both;
    throw error(errc::invalid_argument, "Telnet BINARY mode");
}

// V6 is one-shot. The C callback must remain valid even if initialization
// fails, and must never refer to a door object whose lifetime has ended.
inline std::atomic<bool> claimed{false};
inline std::atomic<bool> ended{false};

extern "C" inline void opendoors_cpp_before_exit() noexcept
{
    ended.store(true);
    notices.push(notification_kind::session_ending);
    write_back();
}

inline error failure(std::string_view operation, int code)
{
    errc reason = errc::native;
    switch (code) {
    case ERR_PARAMETER: reason = errc::invalid_argument; break;
    case ERR_NOGRAPHICS:
    case ERR_NOREMOTE:
    case ERR_UNSUPPORTED: reason = errc::unsupported; break;
    }
    return error(reason, operation, code);
}

class session {
    // Retain the former owner slot for layout compatibility.
    [[maybe_unused]] const std::thread::id reserved_{};
    tODControl* control_{};
    std::optional<hook_lifetime> callbacks_;

    void close(bool hangup, int status = 0)
    {
        if (ended.exchange(true))
            return;
        control_->od_error = 0;
        od_exit(status, hangup);
        callbacks_.reset();
        check_callbacks();
        // Direct diagnostic reads remain valid after returning shutdown.
        const int code = control_->od_error;
        if (code)
            throw error(errc::native, "shutdown", code);
    }

public:
    const encoding_errors policy;
    bool logging;

    std::vector<notification> drain() const
    {
        // Final notifications remain readable after shutdown.
        return notices.drain();
    }


    explicit session(const setup& cfg) : policy(cfg.policy), logging(cfg.log_path.has_value() || cfg.component_log)
    {
        if (claimed.exchange(true))
            throw error(errc::already_initialized, "session already claimed");
        control_ = od_control_get();
        if (!control_)
            throw error(errc::initialization, "missing control structure");
        auto& c = *control_;
        c.od_errorlevel[ERRORLEVEL_CRITICAL] = 1;
        c.od_noexit = true;
        c.od_before_exit = opendoors_cpp_before_exit;
        std::copy(cfg.name.begin(), cfg.name.end(), c.od_prog_name);
        std::copy(cfg.version.begin(), cfg.version.end(), c.od_prog_version);
        std::copy(cfg.path.begin(), cfg.path.end(), c.info_path);
        c.od_maxtime = static_cast<WORD>(cfg.maximum.count());
        if (cfg.node)
            c.od_node = static_cast<WORD>(*cfg.node);
        if (cfg.charset)
            c.od_cp437_to_utf8_out = *cfg.charset == encoding::utf8;
        if (cfg.fallback) {
            auto mode = *cfg.fallback;
            bool rx = mode == telnet_binary::receive || mode == telnet_binary::both;
            bool tx = mode == telnet_binary::transmit || mode == telnet_binary::both;
            if (!od_set_telnet_binary_fallback(rx, tx))
                throw error(errc::initialization, "Telnet BINARY fallback", int(c.od_error));
        }
        if (cfg.registry && !od_reserve_configure(cfg.registry->c_str()))
            throw error(errc::initialization, "reservation registry", int(c.od_error));
        if (cfg.log_path)
            std::copy(cfg.log_path->begin(), cfg.log_path->end(), c.od_logfile_name);
        notices.enabled = cfg.notify;
        callbacks_.emplace();
        install_hooks(c, cfg.callbacks, cfg.notify);
        if (cfg.local) {
            c.od_force_local = true;
            c.od_disable |= DIS_INFOFILE;
#ifndef _WIN32
            c.baud = 1;
            // DIS_INFOFILE skips native locale detection. Read the character
            // locale without changing the process-wide C locale.
            if (!cfg.charset) {
                for (auto key : {"LC_ALL", "LC_CTYPE", "LANG"}) {
                    auto value = std::getenv(key);
                    if (!value || !*value)
                        continue;
                    if (utf8_locale(value))
                        c.od_cp437_to_utf8_out = true;
                    break;
                }
            }
#endif
            c.user_ansi = true;
            c.user_timelimit = 60;
        }
        if (cfg.silent) {
            c.od_silent_mode = true;
            c.od_disable |= DIS_NAME_PROMPT;
        }
        for (const auto& apply : cfg.startup)
            apply(c);
        if (cfg.parse)
            cfg.parse(c);
        check_callbacks();
        c.od_error = 0;
        od_init();
        try {
            check_active();
            // The binding decodes remote bytes with its own error policy.
            od_set_input_utf8(false);
            constexpr auto callbacks = key_callbacks(std::make_index_sequence<16>{});
            for (const auto& [key, fn] : cfg.keys) {
                if (c.od_num_keys >= callbacks.size())
                    throw error(errc::initialization, "hotkey table full");
                auto index = c.od_num_keys;
                hotkeys[index] = fn;
                c.od_hot_key[index] = key;
                c.od_hot_function[index] = callbacks[index];
                ++c.od_num_keys;
            }
        } catch (...) {
            if (c.od_error != ERR_GENERALFAILURE)
                close(false);
            throw;
        }
        if (c.od_error == ERR_GENERALFAILURE)
            throw error(errc::initialization, "initialization", ERR_GENERALFAILURE);
    }

    session(const session&) = delete;
    session& operator=(const session&) = delete;

    ~session() noexcept
    {
        try { close(false); }
        catch (...) { /* Explicit finish or run reports shutdown failures. */ }
    }

    void finish(int status = 0) { close(false, status); }
    void hangup(int status = 0) { close(true, status); }

    void check_active() const
    {
        check_callbacks();
        if (ended.load())
            throw error(errc::session_ended, "session ended");
    }

    // One native operation per invocation. A cooperative call can end
    // the session before returning, including inside a compound operation.
    template<class F>
    auto call(F operation) const
    {
        check_active();
        if constexpr (std::is_void_v<std::invoke_result_t<F, tODControl&>>) {
            operation(*control_);
            check_active();
        } else {
            auto result = operation(*control_);
            check_active();
            return result;
        }
    }

    // A boolean result is authoritative. Void commands use the diagnostic
    // written by this call only. Check for shutdown before translating it.
    template<class F>
    void checked(std::string_view name, F operation) const
    {
        auto [ok, code] = call([&](auto& c) {
            c.od_error = 0;
            bool success;
            if constexpr (std::is_void_v<std::invoke_result_t<F>>) {
                operation();
                success = c.od_error == 0;
            } else {
                success = operation() != 0;
            }
            return std::pair{success, int(c.od_error)};
        });
        if (!ok)
            throw failure(name, code);
    }
};

} // namespace opendoors::detail
#endif
