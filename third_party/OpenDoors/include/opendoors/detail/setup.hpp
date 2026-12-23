#ifndef OPENDOORS_DETAIL_SETUP_HPP
#define OPENDOORS_DETAIL_SETUP_HPP

#include <memory>

namespace opendoors::detail {

inline std::string c_string(std::string_view bytes)
{
    if (bytes.find('\0') != bytes.npos)
        throw error(errc::invalid_argument, "embedded NUL");
    return std::string(bytes);
}

inline void validate_args(const std::vector<std::string>& args)
{
    if (args.empty() || args.size() > std::size_t(std::numeric_limits<INT>::max()))
        throw error(errc::invalid_argument, "argument list");
    for (const auto& arg : args)
        if (arg.find('\0') != arg.npos)
            throw error(errc::invalid_argument, "argument contains NUL");
}

} // namespace opendoors::detail

namespace opendoors {

inline std::vector<std::string> split_command_line(std::string_view line)
{
    INT count{};
    auto text = detail::c_string(line);
    std::unique_ptr<char*, decltype(&od_free_split_cmd_line)> args(
        od_split_cmd_line(text.c_str(), &count), od_free_split_cmd_line);
    if (!args) {
        auto* c = od_control_get();
        if (!c) throw error(errc::session_ended, "split command line");
        throw detail::failure("split command line", c->od_error);
    }
    return {args.get(), args.get() + count};
}

inline door_builder& door_builder::native_command_line(std::string_view line)
{
#if defined(ODPLAT_WIN32) && !defined(OD_WINDOWS_CONSOLE)
    options_.parse = [text = detail::c_string(line)](tODControl& c) mutable {
        c.od_error = 0;
        od_parse_cmd_line(text.data());
        if (c.od_error) throw detail::failure("parse command line", c.od_error);
    };
    return *this;
#else
    return native_args(split_command_line(line));
#endif
}

inline door_builder& door_builder::native_args(std::vector<std::string> args)
{
#if defined(ODPLAT_WIN32) && !defined(OD_WINDOWS_CONSOLE)
    (void)args;
    throw error(errc::unsupported, "use native_command_line with WinMain");
#else
    detail::validate_args(args);
    options_.parse = [args = std::move(args)](tODControl& c) mutable {
        std::vector<char*> argv;
        for (auto& arg : args) argv.push_back(arg.data());
        argv.push_back(nullptr);
        c.od_error = 0;
#ifdef ODPLAT_WIN32
        od_parse_cmd_line_cons(static_cast<INT>(args.size()), argv.data());
#else
        od_parse_cmd_line(static_cast<INT>(args.size()), argv.data());
#endif
        if (c.od_error) throw detail::failure("parse command line", c.od_error);
    };
    return *this;
#endif
}

inline door_builder& door_builder::configuration(std::string_view path)
{
    detail::check_path(path);
    options_.startup.emplace_back([file = std::string(path)](tODControl& c) {
        detail::store_field<std::remove_const_t<decltype(fields::configuration_path)>>(c, file);
        c.od_config_file = ODConfigInit;
    });
    return *this;
}

inline door_builder& door_builder::enable_logging()
{
    options_.component_log = true;
    options_.startup.emplace_back([](tODControl& c) { c.od_logfile = ODLogEnable; });
    return *this;
}

inline door_builder& door_builder::port(int index)
{
    if (index < 0 || index > 255)
        throw error(errc::invalid_argument, "port");
    options_.startup.emplace_back([index](tODControl& c) {
        if (!od_set_port(index)) throw detail::failure("select port", c.od_error);
    });
    return *this;
}

inline door_builder& door_builder::eight_bit(bool enabled)
{
    options_.startup.emplace_back([enabled](tODControl& c) {
        if (!od_set_user_8bit(enabled)) throw detail::failure("eight-bit mode", c.od_error);
    });
    return *this;
}

inline door_builder& door_builder::hotkey(std::int16_t key, std::function<void()> callback)
{
    if (!callback || options_.keys.size() == 16)
        throw error(errc::invalid_argument, "hotkey");
    options_.keys.emplace_back(key, std::move(callback));
    return *this;
}

inline door_builder& door_builder::enable_personalities(personality initial)
{
#if defined(ODPLAT_WIN32) && defined(OD_WINDOWS_CONSOLE)
    options_.startup.emplace_back([initial](tODControl& c) {
        c.od_mps = ODMPSEnable;
        auto proc = pdef_opendoors;
        switch (initial) {
        case personality::standard: break;
        case personality::one_row: proc = pdef_od_onerow; break;
        case personality::pcboard: proc = pdef_pcboard; break;
        case personality::remote_access: proc = pdef_ra; break;
        case personality::wildcat: proc = pdef_wildcat; break;
        }
        c.od_default_personality = proc;
    });
    return *this;
#else
    (void)initial;
    throw error(errc::unsupported, "console personalities");
#endif
}

inline door_builder& door_builder::add_personality(std::string_view name, int top, int bottom,
                                                   personality_handler callback)
{
    if (!callback || name.empty() || name.size() > 32 || top < 0 || bottom < top ||
        bottom >= 25 || options_.personality_count >= detail::personalities.size())
        throw error(errc::invalid_argument, "personality");
    options_.startup.emplace_back([label = detail::c_string(name), top, bottom,
            fn = std::move(callback), slot = options_.personality_count](tODControl& c) {
        constexpr auto procs = detail::personality_callbacks(std::make_index_sequence<7>{});
        detail::personalities[slot] = fn;
        if (!od_add_personality(label.c_str(), BYTE(top + 1), BYTE(bottom + 1), procs[slot]))
            throw detail::failure("add personality", c.od_error);
    });
    ++options_.personality_count;
    return *this;
}

} // namespace opendoors
#endif
