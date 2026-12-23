#ifndef OPENDOORS_DETAIL_OPERATIONS_HPP
#define OPENDOORS_DETAIL_OPERATIONS_HPP

namespace opendoors {

inline bool door::local_display_is_tty() const
{
    return native_.call([](auto&) { return od_local_display_is_tty() != 0; });
}

inline bool door::eight_bit() const
{
    return native_.call([](auto&) { return od_get_user_8bit() != 0; });
}

inline void door::set_eight_bit(bool enabled)
{
    native_.checked("eight-bit mode", [&] { return od_set_user_8bit(enabled); });
}

inline void door::set_dtr(bool raised)
{
    native_.checked("DTR", [&] { od_set_dtr(raised); });
}

inline terminal_info door::autodetect()
{
    require_idle();
    native_.checked("terminal detection", [] { od_autodetect(DETECT_NORMAL); });
    return terminal();
}

inline bool door::set_unsolicited_output(bool enabled)
{
    native_.check_active();
    if (suppression_depth_) throw error(errc::unsupported, "active output guard");
    return output_guard::set_output(*this, enabled);
}

inline void door::send_file_section(std::string_view path, std::string_view section)
{
    detail::check_path(path);
    std::string name(path);
    auto part = detail::c_string(section);
    native_.checked("display file section", [&] { return od_send_file_section(name.data(), part.data()); });
}

inline void door::list_files(std::string_view path)
{
    require_idle();
    if (!path.empty()) detail::check_path(path);
    auto spec = detail::fixed<100>(path, "file list");
    native_.checked("list files", [&] { return od_list_files(spec.data()); });
}

inline void door::chat()
{
    require_idle();
    native_.call([](auto&) { od_chat(); });
}

inline void door::open_log(std::string_view path)
{
    native_.check_active();
    if (native_.logging) throw error(errc::invalid_argument, "log already configured");
    detail::check_path(path);
    auto name = detail::fixed<80>(path, "log file");
    native_.call([&](auto& c) { std::copy(name.begin(), name.end(), c.od_logfile_name); });
    native_.checked("open log", [] { return od_log_open(); });
    native_.logging = true;
}

inline reservation door::request_reservation(std::string_view name)
{
    return reservation(native_, name, {}, true);
}

inline void door::run_command(std::string_view command)
{
    auto line = detail::c_string(command);
    if (line.empty()) throw error(errc::invalid_argument, "empty command");
    native_.checked("command", [&] { return od_spawn(line.c_str()); });
}

inline int door::spawn(std::string_view path, const std::vector<std::string>& args,
                       std::optional<std::vector<std::string>> environment, child_mode mode)
{
    detail::check_path(path);
    detail::validate_args(args);
    std::string file(path);
    std::vector<const char*> argv, env;
    for (auto& arg : args) argv.push_back(arg.c_str());
    argv.push_back(nullptr);
    if (environment) {
        for (auto& entry : *environment) {
            auto split = entry.find('=');
            if (!split || split == entry.npos || entry.find('\0') != entry.npos)
                throw error(errc::invalid_argument, "environment entry");
            env.push_back(entry.c_str());
        }
        env.push_back(nullptr);
    }
    int result{};
    native_.checked("spawn", [&] {
        result = od_spawnvpe(mode == child_mode::wait ? P_WAIT : P_NOWAIT,
                            file.c_str(), argv.data(), environment ? env.data() : nullptr);
        return result != -1;
    });
    return result;
}

inline void door::set_personality(std::string_view name)
{
    auto label = detail::c_string(name);
    if (label.empty()) throw error(errc::invalid_argument, "personality");
    native_.checked("personality", [&] { return od_set_personality(label.c_str()); });
}

inline void door::set_status_line(status_line line)
{
    native_.checked("status line", [&] { od_set_statusline(static_cast<int>(line)); });
}

} // namespace opendoors
#endif
