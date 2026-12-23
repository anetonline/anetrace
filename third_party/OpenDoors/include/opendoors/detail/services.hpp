#ifndef OPENDOORS_DETAIL_SERVICES_HPP
#define OPENDOORS_DETAIL_SERVICES_HPP

namespace opendoors {

inline void door::log(std::string_view message)
{
    native_.check_active();
    if (!native_.logging)
        throw error(errc::unsupported, "log file not configured");
    auto remaining = message;
    while (auto ch = detail::next_utf8(remaining, native_.policy))
        if (*ch < 32 || (*ch >= 127 && *ch <= 159))
            throw error(errc::invalid_argument, "control character in log entry");
    auto bytes = detail::encode(message, native_.policy);
    native_.checked("write log", [&] { return od_log_write(bytes.c_str()); });
}

inline void door::page_sysop()
{
    native_.check_active();
    if (!input_.idle())
        throw error(errc::unsupported, "pending decoded input");
    native_.call([](auto&) { od_page(); });
}

inline std::optional<char> door::menu(std::string_view path, std::string_view choices)
{
    native_.check_active();
    if (!input_.idle())
        throw error(errc::unsupported, "pending decoded input");
    detail::check_path(path);
    if (choices.empty() || !std::all_of(choices.begin(), choices.end(),
            [](unsigned char b) { return b >= 32 && b <= 126; }))
        throw error(errc::invalid_argument, "menu choices");
    return menu_bytes(path, choices);
}

inline std::optional<char> door::menu_bytes(std::string_view path, std::string_view choices, bool wait)
{
    require_idle();
    detail::check_path(path);
    if (choices.empty() || choices.find('\0') != choices.npos)
        throw error(errc::invalid_argument, "menu choices");
    std::string file(path), keys(choices);
    auto [chosen, code] = native_.call([&](auto& c) {
        c.od_error = 0;
        auto result = od_hotkey_menu(file.data(), keys.data(), wait);
        return std::pair{result, int(c.od_error)};
    });
    if (chosen)
        return chosen;
    if (code == ERR_FILEOPEN || (!wait && !code))
        return {};
    throw detail::failure("hotkey menu", code);
}

class reservation {
    friend class door;
    const detail::session* owner_;

    reservation(const detail::session& native, std::string_view name,
                std::optional<duration> timeout, bool queue_only = false) : owner_(&native)
    {
        if (name.empty() || name.size() > 31 || !std::all_of(name.begin(), name.end(),
                [](unsigned char b) { return b >= 32 && b <= 126; }))
            throw error(errc::invalid_argument, "reservation name");
        auto limit = detail::deadline(native, timeout);
        std::string resource(name);
        native.checked("request reservation", [&] { return od_reserve_request(resource.c_str()); });
        if (queue_only) return;
        try {
            if (!wait(limit))
                throw error(errc::timeout, "reservation timed out");
        } catch (...) {
            release(std::current_exception());
            throw;
        }
    }

    bool wait(detail::wait limit)
    {
        if (!owner_) throw error(errc::invalid_argument, "released reservation");
        if (detail::ended.load()) throw error(errc::session_ended, "session ended");
        auto [status, code] = owner_->call([&](auto& c) {
            c.od_error = 0;
            auto result = limit.absolute
                ? od_reserve_wait_until(limit.seconds, limit.fraction)
                : od_reserve_wait(limit.relative);
            return std::pair{result, int(c.od_error)};
        });
        if (status == OD_RESERVE_PENDING) return false;
        if (status != OD_RESERVE_ACQUIRED) {
            owner_ = nullptr; // An I/O error detaches the registry.
            throw detail::failure("wait for reservation", code);
        }
        return true;
    }

public:
    bool wait_for(duration timeout) { return wait({0, 0, detail::milliseconds(timeout), false}); }
    bool wait_until(std::chrono::milliseconds deadline) { return wait(detail::absolute_wait(deadline)); }
    void wait() { (void)wait({0, 0, tODMilliSec(OD_NO_TIMEOUT), false}); }

    reservation(const reservation&) = delete;
    reservation& operator=(const reservation&) = delete;

    void release(std::exception_ptr primary = {})
    {
        if (!owner_ || detail::ended.load())
            return;
        owner_->check_active();
        auto native = std::exchange(owner_, nullptr);
        try {
            native->checked("release reservation", [] { return od_reserve_end(); });
        } catch (...) {
            if (primary)
                throw cleanup_error(primary, std::current_exception());
            throw;
        }
    }

    ~reservation() noexcept
    {
        try { release(); }
        catch (...) { /* Explicit release reports failures. */ }
    }
};

inline reservation door::reserve(std::string_view name, std::optional<duration> timeout)
{
    return reservation(native_, name, timeout);
}

} // namespace opendoors
#endif
