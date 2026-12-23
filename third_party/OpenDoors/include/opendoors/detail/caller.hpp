#ifndef OPENDOORS_DETAIL_CALLER_HPP
#define OPENDOORS_DETAIL_CALLER_HPP

#include "session.hpp"

namespace opendoors::detail {

inline user_info user(const session& native)
{
    auto result = native.call([&](const auto& c) {
        auto format = field_encoding(c);
        auto bytes = field(c.user_name);
        return user_info{decode(bytes, format, native.policy),
                         decode(field(c.user_handle), format, native.policy),
                         decode(field(c.user_location), format, native.policy),
                         std::move(bytes), {}, c.user_security};
    });
    auto id = native.call([](auto&) { return od_get_user_id(); });
    if (id && *id)
        result.id = id;
    return result;
}

inline system_info system(const session& native)
{
    return native.call([&](const auto& c) {
        auto format = field_encoding(c);
        return system_info{decode(field(c.system_name), format, native.policy),
                           decode(field(c.sysop_name), format, native.policy), c.od_node};
    });
}

inline terminal_info terminal(const session& native)
{
    return native.call([](const auto& c) {
        return terminal_info{c.user_screenwidth, c.user_screen_length,
                             c.user_ansi != 0, c.user_rip != 0,
                             c.od_cp437_to_utf8_out ? encoding::utf8 : encoding::cp437};
    });
}

inline bool local(const session& native)
{
    return native.call([](const auto& c) { return c.od_force_local || c.baud == 0; });
}

inline connection carrier(const session& native)
{
    if (local(native))
        return connection::local;
    auto [connected, code] = native.call([](auto& c) {
        c.od_error = 0;
        bool ok = od_carrier() != 0;
        return std::pair{ok, int(c.od_error)};
    });
    if (connected) {
        notices.lost = false;
        return connection::connected;
    }
    if (code)
        throw error(errc::native, "carrier", code);
    if (!std::exchange(notices.lost, true))
        notices.push(notification_kind::disconnected);
    return connection::disconnected;
}

inline time_balance remaining(const session& native)
{
    int count = native.call([](const auto& c) { return c.user_timelimit; });
    if (count == 32767)
        return at_maximum{};
    return std::chrono::minutes(std::max(count, 0));
}

inline void remaining(const session& native, std::chrono::minutes balance)
{
    native.call([&](auto& c) {
        // Preserve room for the startup deduction when writing back to the BBS.
        int limit = 32767 - std::max(1, int(c.od_maxtime_deduction));
        if (balance.count() < 0 || balance.count() > limit)
            throw error(errc::invalid_argument, "time remaining");
        c.user_timelimit = static_cast<INT16>(balance.count());
    });
}

inline inactivity_policy inactivity(const session& native)
{
    using std::chrono::seconds;
    return native.call([](const auto& c) {
        return inactivity_policy{seconds(std::max(0, int(c.od_inactivity))),
                                 seconds(std::max(0, int(c.od_inactive_warning)))};
    });
}

inline void inactivity(const session& native, inactivity_policy policy)
{
    validate(policy);
    native.call([&](auto& c) {
        static char message[] = "\r\nInactivity warning. Press a key to continue.\r\n";
        c.od_inactivity = static_cast<INT16>(policy.timeout.count());
        c.od_inactive_warning = static_cast<INT16>(policy.warning.count());
        c.od_inactivity_warning = message;
    });
}

} // namespace opendoors::detail
#endif
