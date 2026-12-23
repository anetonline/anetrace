#ifndef OPENDOORS_DETAIL_CONSOLE_HPP
#define OPENDOORS_DETAIL_CONSOLE_HPP

#if defined(ODPLAT_WIN32) && defined(OD_WINDOWS_CONSOLE) && defined(OD_WIN32_STATIC)
#include <ODStat.h>

// The static console SDK is also usable from initialization callbacks,
// before door_builder::open has returned a door.
namespace opendoors::console {

inline void add_key(std::uint16_t code) { ODStatAddKey(code); }
inline void remove_key(std::uint16_t code) { ODStatRemoveKey(code); }
inline void refresh() { ODStatForceStatusUpdate(); }

inline std::optional<int> user_age()
{
    char text[16]{};
    ODStatGetUserAge(text);
    if (text[0] == '?') return {};
    int value{};
    auto result = std::from_chars(text, text + sizeof text, value);
    if (result.ec != std::errc{}) throw error(errc::native, "personality age");
    return value;
}

inline std::string status_text()
{
    return detail::decode(detail::field(szStatusText), encoding::cp437, encoding_errors::strict);
}

inline void set_status_text(std::string_view text)
{
    auto bytes = detail::fixed<80>(detail::encode(text, encoding_errors::strict), "status text");
    std::copy(bytes.begin(), bytes.end(), szStatusText);
}

inline void set_attribute(unsigned char attribute) { ODScrnSetAttribute(attribute); }

inline void set_cursor(position at)
{
    if (at.column < 0 || at.column >= 80 || at.row < 0 || at.row >= 25)
        throw error(errc::invalid_argument, "console cursor");
    ODScrnSetCursorPos(BYTE(at.column + 1), BYTE(at.row + 1));
}

inline void write_encoded(std::string_view bytes)
{
    if (!bytes.empty()) ODScrnDisplayBuffer(bytes.data(), detail::byte_count(bytes.size()));
}

inline void print(std::string_view text) { write_encoded(detail::encode(text, encoding_errors::strict)); }

#if defined(__cpp_lib_format) && __cpp_lib_format >= 202106L
template<class... Args> requires (sizeof...(Args) > 0)
void print(std::format_string<Args...> fmt, Args&&... args)
{
    print(std::format(fmt, std::forward<Args>(args)...));
}
#endif

inline std::vector<screen_cell> read_cells(rect r)
{
    auto count = detail::cell_count(r);
    if (r.right >= 80 || r.bottom >= 25)
        throw error(errc::invalid_argument, "console rectangle");
    std::vector<unsigned char> bytes(count * 2);
    if (!ODScrnGetText(BYTE(r.left + 1), BYTE(r.top + 1), BYTE(r.right + 1),
                       BYTE(r.bottom + 1), bytes.data()))
        throw error(errc::native, "console read");
    return detail::unpack(bytes);
}

inline void write_cells(rect r, std::span<const screen_cell> cells)
{
    if (detail::cell_count(r) != cells.size() || r.right >= 80 || r.bottom >= 25)
        throw error(errc::invalid_argument, "console rectangle");
    auto bytes = detail::pack(cells, encoding_errors::strict);
    if (!ODScrnPutText(BYTE(r.left + 1), BYTE(r.top + 1), BYTE(r.right + 1),
                       BYTE(r.bottom + 1), bytes.data()))
        throw error(errc::native, "console write");
}

} // namespace opendoors::console
#endif
#endif
