#ifndef OPENDOORS_DOOR_HPP
#define OPENDOORS_DOOR_HPP

#include "detail/input.hpp"
#include <exception>
#include <functional>
#include <type_traits>
#include <utility>
#include <span>
#include <version>
#if defined(__cpp_lib_format) && __cpp_lib_format >= 202106L
#include <format>
#endif

namespace opendoors {

class cleanup_error : public error {
    std::exception_ptr application_, cleanup_;

public:
    cleanup_error(std::exception_ptr application, std::exception_ptr cleanup)
        : error(errc::cleanup, "operation and cleanup both failed"),
          application_(application), cleanup_(cleanup) {}

    std::exception_ptr application() const noexcept { return application_; }
    std::exception_ptr cleanup() const noexcept { return cleanup_; }
};

namespace detail {

template<class F, class Cleanup>
auto scoped(F&& work, Cleanup cleanup)
{
    bool cleaning = false;
    try {
        if constexpr (std::is_void_v<std::invoke_result_t<F>>) {
            std::invoke(std::forward<F>(work));
            cleaning = true;
            cleanup();
        } else {
            auto result = std::invoke(std::forward<F>(work));
            cleaning = true;
            cleanup();
            return result;
        }
    } catch (...) {
        if (cleaning)
            throw;
        auto primary = std::current_exception();
        try { cleanup(); }
        catch (...) { throw cleanup_error(primary, std::current_exception()); }
        throw;
    }
}

} // namespace detail

class window;
class bitmap;
class output_guard;
class reservation;
class door_builder;

class door {
    friend class door_builder;
    detail::session native_;
    detail::decoder input_;
    friend class output_guard;
    std::size_t suppression_depth_{};
    bool previous_output_{};

    void require_idle();
    std::optional<byte_event> byte_input(detail::wait limit, input_mode mode);

    explicit door(const detail::setup& cfg) : native_(cfg)
    {
        if (cfg.inactivity)
            set_inactivity(*cfg.inactivity);
        for (const auto& apply : cfg.live)
            native_.call(apply);
        if (native_.logging)
            native_.checked("open log", [] { return od_log_open(); });
    }

public:
    static door_builder builder();
    door(const door&) = delete;
    door& operator=(const door&) = delete;
    door(door&&) = delete;
    door& operator=(door&&) = delete;
    ~door() noexcept = default;

    user_info user() const { return detail::user(native_); }
    system_info system() const { return detail::system(native_); }
    terminal_info terminal() const { return detail::terminal(native_); }
#ifdef ODPLAT_NIX
    static void notify_hangup() noexcept { od_notify_hangup(); }
#endif
    opendoors::connection connection() const { return detail::carrier(native_); }
    time_balance time_remaining() const { return detail::remaining(native_); }
    void set_time_remaining(std::chrono::minutes value) { detail::remaining(native_, value); }
    inactivity_policy inactivity() const { return detail::inactivity(native_); }
    void set_inactivity(inactivity_policy value) { detail::inactivity(native_, value); }

    template<class Tag>
    auto get(Tag) const
    {
        return native_.call([&](const auto& c) {
            return detail::read_setting<Tag>(c, native_.policy);
        });
    }

    template<class Tag, class V>
        requires (Tag::permissions == detail::access::both || Tag::permissions == detail::access::live)
    void set(Tag tag, const V& value)
    {
        native_.call([&](auto& c) {
            detail::store_field<Tag>(c, detail::replacement(tag, value,
                detail::setting_encoding<Tag>(c), native_.policy));
        });
    }

    bool local_display_is_tty() const;
    bool eight_bit() const;
    void set_eight_bit(bool enabled);
    void set_dtr(bool raised);
    terminal_info autodetect();
    bool set_unsolicited_output(bool enabled);

    void print_markup(std::string_view text);
    unsigned char parse_color(std::string_view description) const;
    void repeat(char32_t character, std::size_t count);
    void put_byte(char byte);
    void emulate_byte(char byte);
    void send_file_section(std::string_view path, std::string_view section);
    void list_files(std::string_view path = {});
    std::vector<screen_cell> read_cells(rect area) const;
    void write_cells(rect area, std::span<const screen_cell> cells);
    void scroll(rect area, int distance, scroll_mode mode);
    std::size_t screen_snapshot_size() const;
    local_screen save_local_screen() const;
    void restore_local_screen(const local_screen& saved);
    [[nodiscard]] window open_window(rect area, std::string_view title = {}, window_style style = {});
    [[nodiscard]] bitmap open_bitmap(bitmap_mode mode);
    popup_result popup_menu(position at, std::string_view title, std::string_view items,
                            popup_options options = {});
    void dismiss_popup(int level = 0);

    std::chrono::milliseconds elapsed() const;
    std::optional<event> read_event_until(std::chrono::milliseconds deadline)
    {
        return input_.read(native_, detail::absolute_wait(deadline));
    }
    std::optional<byte_event> read_byte_event(std::optional<duration> timeout = {},
                                              input_mode mode = input_mode::translated);
    std::optional<byte_event> read_byte_event_until(std::chrono::milliseconds deadline,
                                                    input_mode mode = input_mode::translated);
    char key_byte(bool wait = true);
    char answer_byte(std::string_view choices);
    std::string input_bytes(std::size_t capacity, unsigned char low = 32, unsigned char high = 255);
    edit_result edit_field(position at, std::string_view format, std::string_view initial = {},
                           field_options options = {});
    std::string edit_multiline(std::string_view initial = {}, multiline_options options = {});

    void chat();
    void open_log(std::string_view path);
    std::optional<char> menu_bytes(std::string_view path, std::string_view choices, bool wait = true);
    [[nodiscard]] reservation request_reservation(std::string_view name);
    void run_command(std::string_view command);
    int spawn(std::string_view path, const std::vector<std::string>& args,
              std::optional<std::vector<std::string>> environment = {},
              child_mode mode = child_mode::wait);
    void set_personality(std::string_view name);
    void set_status_line(status_line line);

    void print(std::string_view text);
    void println(std::string_view text = {});
#if defined(__cpp_lib_format) && __cpp_lib_format >= 202106L
    // One argument always means literal text, including any braces.
    template<class... Args> requires (sizeof...(Args) > 0)
    void print(std::format_string<Args...> fmt, Args&&... args)
    {
        print(std::format(fmt, std::forward<Args>(args)...));
    }

    template<class... Args> requires (sizeof...(Args) > 0)
    void println(std::format_string<Args...> fmt, Args&&... args)
    {
        println(std::format(fmt, std::forward<Args>(args)...));
    }
#endif
    void write_encoded(std::string_view bytes, destination to = destination::both);
    void write_emulated(std::string_view bytes, destination to = destination::both);
    void send_file(std::string_view path);
    void set_color(color foreground, color background);
    void set_attribute(unsigned char attribute);
    void clear_screen();
    void clear_line();
    void set_cursor(int row, int column);
    position cursor() const;
    screen_cell cell(int row, int column) const;
    void draw_box(rect area);
    void scroll(rect area, int distance);
    screen_snapshot save_screen() const;
    void restore_screen(const screen_snapshot& saved);

    event read_event();
    key read_key() { return read_event().value; }
    std::optional<event> read_event_for(duration timeout) { return input_.read(native_, timeout); }
    std::optional<event> poll_event() { return read_event_for(duration::zero()); }
    bool key_pending() const;
    void clear_input();
    void sleep(duration delay);
    void reset_inactivity();
    std::string read_line(std::size_t capacity);
    char answer(std::string_view choices);

    std::size_t read_raw(std::span<std::byte> data, std::optional<duration> timeout = {});
    std::size_t write_raw(std::span<const std::byte> data, std::optional<duration> timeout = {});
    std::optional<telnet_info> telnet_status() const;
    [[nodiscard]] output_guard suppress_unsolicited_output();

    std::vector<notification> drain_notifications() { return native_.drain(); }
    void log(std::string_view message);
    void page_sysop();
    std::optional<char> menu(std::string_view path, std::string_view choices);
    [[nodiscard]] reservation reserve(std::string_view name, std::optional<duration> timeout = {});

    void finish() { native_.finish(); }
    void hangup() { native_.hangup(); }
    void finish(int status) { native_.finish(status); }
    void hangup(int status) { native_.hangup(status); }
    void poll() { native_.call([](auto&) { od_kernel(); }); }
};

class door_builder {
    std::optional<std::string> name_;
    std::string version_;
    std::optional<std::string> drop_;
    detail::setup options_;

    detail::setup prepare() const
    {
        auto cfg = options_;
        if (name_) {
            if (name_->empty())
                throw error(errc::invalid_argument, "empty program name");
            cfg.name = detail::fixed<40>(detail::encode(*name_, cfg.policy), "program name");
            cfg.version = detail::fixed<40>(detail::encode(version_, cfg.policy), "program version");
        }
        if (drop_) {
            detail::check_path(*drop_);
            cfg.path = detail::fixed<60>(*drop_, "drop file");
        }
        if (cfg.node && (*cfg.node < 1 || *cfg.node > 65535))
            throw error(errc::invalid_argument, "node");
        if (cfg.maximum.count() < 0 || cfg.maximum.count() > 1440)
            throw error(errc::invalid_argument, "maximum session time");
        if (cfg.inactivity)
            detail::validate(*cfg.inactivity);
        return cfg;
    }

public:
    template<class Tag, class V> requires (Tag::permissions != detail::access::read)
    door_builder& set(Tag tag, const V& value)
    {
        auto prepared = detail::replacement(tag, value, encoding::cp437, options_.policy);
        // V6 initializes both timeout fields unconditionally. Merge explicit
        // assignments into the policy so the pair is validated before open.
        if constexpr (std::is_same_v<Tag, std::remove_const_t<decltype(fields::inactivity)>> ||
                      std::is_same_v<Tag, std::remove_const_t<decltype(fields::inactive_warning)>>) {
            auto policy = options_.inactivity.value_or(inactivity_policy{std::chrono::seconds(200), {}});
            if constexpr (std::is_same_v<Tag, std::remove_const_t<decltype(fields::inactivity)>>)
                policy.timeout = std::chrono::seconds(prepared);
            else
                policy.warning = std::chrono::seconds(prepared);
            return inactivity(policy);
        }
        auto& actions = Tag::permissions == detail::access::live ? options_.live : options_.startup;
        actions.emplace_back([prepared = std::move(prepared)](tODControl& c) {
            detail::store_field<Tag>(c, prepared);
        });
        return *this;
    }

    door_builder& callbacks(hooks value)
    {
        options_.callbacks = std::move(value);
        return *this;
    }

    door_builder& hotkey(std::int16_t key, std::function<void()> callback);
    door_builder& native_command_line(std::string_view line);
    door_builder& native_args(std::vector<std::string> args);
    door_builder& configuration(std::string_view path = "door.cfg");
    door_builder& enable_logging();
    door_builder& port(int index);
    door_builder& eight_bit(bool enabled);
    door_builder& enable_personalities(personality initial = personality::standard);
    door_builder& add_personality(std::string_view name, int top, int bottom,
                                  personality_handler callback);

    door_builder& program(std::string_view name, std::string_view version)
    {
        name_ = name;
        version_ = version;
        return *this;
    }

    door_builder& local()
    {
        drop_.reset();
        options_.local = true;
        return *this;
    }

    door_builder& silent(bool enabled = true)
    {
        options_.silent = enabled;
        return *this;
    }

    door_builder& drop_file(std::string_view path)
    {
        drop_ = path;
        options_.local = false;
        return *this;
    }

    door_builder& node(int value)
    {
        options_.node = value;
        return *this;
    }

    door_builder& max_time(std::chrono::minutes value)
    {
        options_.maximum = value;
        return *this;
    }

    door_builder& inactivity(inactivity_policy value)
    {
        options_.inactivity = value;
        return *this;
    }

    door_builder& errors(encoding_errors policy)
    {
        options_.policy = policy;
        return *this;
    }

    door_builder& text_encoding(encoding value)
    {
        options_.charset = value;
        return *this;
    }

    door_builder& telnet_binary_fallback(telnet_binary mode)
    {
        options_.fallback = mode;
        return *this;
    }

    door_builder& log_file(std::string_view path)
    {
        detail::check_path(path);
        options_.log_path = detail::fixed<80>(path, "log file");
        return *this;
    }

    door_builder& registry(std::string_view path)
    {
        detail::check_path(path);
        options_.registry = path;
        return *this;
    }

    door_builder& notifications(bool enabled = true)
    {
        options_.notify = enabled;
        return *this;
    }

    door_builder& parse_args(int argc, const char* const* argv)
    {
        if (argc < 0 || (argc && !argv))
            throw error(errc::invalid_argument, "argument list");
        for (int i = 1; i < argc; ++i) {
            auto value = [&]() -> std::string_view {
                if (++i >= argc || !argv[i] || !*argv[i])
                    throw error(errc::invalid_argument, "missing option value");
                return argv[i];
            };
            std::string_view option = argv[i] ? argv[i] : "";
            if (option == "--help" || option == "-h")
                throw error(errc::help_requested, "help requested");
            else if (option == "--local" || option == "-l")
                local();
            else if (option == "--silent")
                silent();
            else if (option == "--drop" || option == "-d")
                drop_file(value());
            else if (option == "--node" || option == "-n")
                node(detail::number(value(), 1, 65535));
            else if (option == "--time" || option == "-t")
                max_time(std::chrono::minutes(detail::number(value(), 0, 1440)));
            else if (option == "--telnet-binary")
                telnet_binary_fallback(detail::parse_binary(std::string(value())));
            else
                throw error(errc::invalid_argument, "unknown command-line option");
        }
        return *this;
    }

    door open() const { return door(prepare()); }

    template<class F>
    auto run(F&& work) const
    {
        auto d = open();
        return detail::scoped([&] { return std::invoke(std::forward<F>(work), d); },
                              [&] { d.finish(); });
    }
};

inline door_builder door::builder() { return {}; }

} // namespace opendoors

#include "detail/display.hpp"
#include "detail/read.hpp"
#include "detail/transport.hpp"
#include "detail/services.hpp"
#include "detail/setup.hpp"
#include "detail/graphics.hpp"
#include "detail/console.hpp"
#include "detail/edit.hpp"
#include "detail/operations.hpp"
#endif
