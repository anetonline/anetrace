#ifndef OPENDOORS_DETAIL_GRAPHICS_HPP
#define OPENDOORS_DETAIL_GRAPHICS_HPP

#include <memory>

namespace opendoors::detail {

inline char glyph(char32_t ch, encoding_errors policy)
{
    if (ch < 128) return static_cast<char>(ch);
    auto i = high_cp437.find(ch);
    if (i != high_cp437.npos) return static_cast<char>(128 + i);
    if (policy == encoding_errors::replace) return '?';
    throw error(errc::encoding, "character outside CP437");
}

inline std::size_t cell_count(rect r)
{
    if (r.left < 0 || r.top < 0 || r.right < r.left || r.bottom < r.top ||
        r.right >= 65535 || r.bottom >= 65535)
        throw error(errc::invalid_argument, "cell rectangle");
    auto count = std::size_t(r.right - r.left + 1) * (r.bottom - r.top + 1);
    if (count > std::numeric_limits<std::size_t>::max() / 2)
        throw error(errc::invalid_argument, "cell count");
    return count;
}

inline std::vector<screen_cell> unpack(std::span<const unsigned char> bytes)
{
    std::vector<screen_cell> cells;
    cells.reserve(bytes.size() / 2);
    for (std::size_t i = 0; i < bytes.size(); i += 2)
        cells.push_back({character(bytes[i]), bytes[i + 1]});
    return cells;
}

inline std::vector<unsigned char> pack(std::span<const screen_cell> cells, encoding_errors policy)
{
    std::vector<unsigned char> bytes;
    bytes.reserve(2 * cells.size());
    for (auto cell : cells) {
        bytes.push_back(static_cast<unsigned char>(glyph(cell.character, policy)));
        bytes.push_back(cell.attribute);
    }
    return bytes;
}

} // namespace opendoors::detail

namespace opendoors {

inline unsigned char door::parse_color(std::string_view description) const
{
    auto bytes = detail::encoded_field(description, encoding::cp437, native_.policy);
    return native_.call([&](auto&) { return od_color_config(bytes.data()); });
}

inline void door::print_markup(std::string_view text)
{
    auto bytes = detail::encoded_field(text, encoding::cp437, native_.policy);
    native_.call([&](auto&) { od_printf("%s", bytes.c_str()); });
}

inline void door::repeat(char32_t character, std::size_t count)
{
    native_.check_active();
    auto ch = detail::glyph(character, native_.policy);
    while (count) {
        auto chunk = static_cast<BYTE>(std::min<std::size_t>(count, 255));
        native_.call([&](auto&) { od_repeat(ch, chunk); });
        count -= chunk;
    }
}

inline void door::put_byte(char byte)
{
    native_.call([&](auto&) { od_putch(byte); });
}

inline void door::emulate_byte(char byte)
{
    native_.call([&](auto&) { od_emulate(byte); });
}

inline std::vector<screen_cell> door::read_cells(rect r) const
{
    auto count = detail::cell_count(r);
    // Validate against the actual window before allocating for a large rectangle.
    cell(r.bottom, r.right);
    std::vector<unsigned char> bytes(count * 2);
    native_.checked("read cells", [&] {
        return od_gettext(r.left + 1, r.top + 1, r.right + 1, r.bottom + 1, bytes.data());
    });
    return detail::unpack(bytes);
}

inline void door::write_cells(rect r, std::span<const screen_cell> cells)
{
    if (detail::cell_count(r) != cells.size())
        throw error(errc::invalid_argument, "cell count");
    auto bytes = detail::pack(cells, native_.policy);
    native_.checked("write cells", [&] {
        return od_puttext(r.left + 1, r.top + 1, r.right + 1, r.bottom + 1, bytes.data());
    });
}

inline std::size_t door::screen_snapshot_size() const { return detail::snapshot_size(native_); }

inline local_screen door::save_local_screen() const
{
    local_screen saved;
    native_.checked("save local screen", [&] { return od_save_screen(saved.data_.data()); });
    return saved;
}

inline void door::restore_local_screen(const local_screen& saved)
{
    auto bytes = saved.data_;
    native_.checked("restore local screen", [&] { return od_restore_screen(bytes.data()); });
}

class window {
    friend class door;
    const detail::session& owner_;
    struct remove_window {
        void operator()(void* handle) const noexcept { od_window_remove(handle); }
    };
    // Own the handle before checked() can rethrow a callback exception.
    std::unique_ptr<void, remove_window> handle_;

    window(const detail::session& owner, rect r, std::string_view title, window_style style)
        : owner_(owner)
    {
        auto label = detail::encoded_field(title, encoding::cp437, owner.policy);
        detail::cell_count(r);
        owner.checked("create window", [&] {
            handle_.reset(od_window_create(r.left + 1, r.top + 1, r.right + 1, r.bottom + 1,
                label.data(), style.border, style.title, style.interior, 0));
            return handle_ != nullptr;
        });
    }

public:
    window(const window&) = delete;
    window& operator=(const window&) = delete;

    void close()
    {
        if (!handle_) return;
        if (detail::ended.load()) {
            handle_.reset(); // Only the saved cells remain after shutdown.
            return;
        }
        owner_.checked("remove window", [&] { return od_window_remove(handle_.release()); });
    }

    ~window() noexcept { try { close(); } catch (...) {} }
};

inline window door::open_window(rect r, std::string_view title, window_style style)
{
    return window(native_, r, title, style);
}

class bitmap {
    friend class door;
    const detail::session& owner_;
    bitmap_mode mode_;
    tODBitmap* handle_{};

    static void check(int result, std::string_view operation)
    {
        if (result == OD_BITMAP_UNAVAILABLE) throw error(errc::unsupported, operation);
        if (result != OD_BITMAP_OK) throw error(errc::native, operation);
    }

    void active() const
    {
        if (detail::ended.load()) throw error(errc::session_ended, "session ended");
        owner_.check_active();
        if (!handle_) throw error(errc::invalid_argument, "closed bitmap");
    }

    bitmap(const detail::session& owner, bitmap_mode mode) : owner_(owner), mode_(mode)
    {
        if (!mode.width || !mode.height || !mode.colors || mode.colors > 256 ||
            bool(mode.aspect_width) != bool(mode.aspect_height))
            throw error(errc::invalid_argument, "bitmap mode");
        tODBitmapMode spec{mode.width, mode.height, mode.aspect_width, mode.aspect_height,
                           OD_BITMAP_INDEX8, mode.colors};
        check(owner_.call([&](auto&) { return od_local_bitmap_open(&spec, &handle_); }), "open bitmap");
    }

public:
    bitmap(const bitmap&) = delete;
    bitmap& operator=(const bitmap&) = delete;

    void present(std::span<const unsigned char> pixels, std::span<const rgb> palette,
                 unsigned stride = 0)
    {
        active();
        if (!stride) stride = mode_.width;
        if (palette.size() != mode_.colors || stride < mode_.width ||
            pixels.size() > std::numeric_limits<DWORD>::max() ||
            pixels.size() < std::uint64_t(mode_.height - 1) * stride + mode_.width)
            throw error(errc::invalid_argument, "bitmap frame");
        std::array<tODBitmapColor, 256> colors;
        std::transform(palette.begin(), palette.end(), colors.begin(), [](rgb c) {
            return tODBitmapColor{c.red, c.green, c.blue};
        });
        tODBitmapFrame frame{pixels.data(), static_cast<DWORD>(pixels.size()), stride, colors.data()};
        check(owner_.call([&](auto&) { return od_local_bitmap_present(handle_, &frame); }), "present bitmap");
    }

    void pointer_visible(bool visible)
    {
        active();
        check(owner_.call([&](auto&) { return od_local_bitmap_set_pointer_visible(handle_, visible); }),
              "bitmap pointer");
    }

    std::optional<bitmap_event> wait(std::optional<duration> timeout = {})
    {
        active();
        auto ms = timeout ? detail::milliseconds(*timeout) : tODMilliSec(OD_NO_TIMEOUT);
        tODBitmapEvent e{};
        auto result = owner_.call([&](auto&) { return od_local_bitmap_wait(handle_, &e, ms); });
        if (result == OD_BITMAP_TIMEOUT) return {};
        check(result, "bitmap input");
        switch (e.type) {
        case OD_BITMAP_CHARACTER: return detail::character(e.data.key);
        case OD_BITMAP_EXTENDED_KEY: return extended_key(e.data.key);
        case OD_BITMAP_CLOSE: return close_request{};
        case OD_BITMAP_MOUSE_MOVE:
        case OD_BITMAP_MOUSE_BUTTON:
        case OD_BITMAP_MOUSE_WHEEL: {
            auto m = e.data.mouse;
            auto action = e.type == OD_BITMAP_MOUSE_MOVE ? mouse_action::move :
                e.type == OD_BITMAP_MOUSE_BUTTON ? mouse_action::button : mouse_action::wheel;
            return mouse_event{action, m.x, m.y, m.wheel_x, m.wheel_y, m.buttons};
        }
        }
        throw error(errc::native, "unknown bitmap event");
    }

    void close()
    {
        if (handle_ && !detail::ended.load())
            owner_.call([&](auto&) { od_local_bitmap_close(std::exchange(handle_, nullptr)); });
    }

    ~bitmap() noexcept { try { close(); } catch (...) {} }
};

inline bitmap door::open_bitmap(bitmap_mode mode) { return bitmap(native_, mode); }

} // namespace opendoors
#endif
