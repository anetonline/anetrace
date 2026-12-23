#ifndef OPENDOORS_DETAIL_TEXT_HPP
#define OPENDOORS_DETAIL_TEXT_HPP

#include "../types.hpp"
#include <algorithm>
#include <array>

namespace opendoors::detail {

// Preserve control bytes in the lower half of the code page.
inline constexpr std::u32string_view high_cp437 =
    U"\u00c7\u00fc\u00e9\u00e2\u00e4\u00e0\u00e5\u00e7"
    U"\u00ea\u00eb\u00e8\u00ef\u00ee\u00ec\u00c4\u00c5"
    U"\u00c9\u00e6\u00c6\u00f4\u00f6\u00f2\u00fb\u00f9"
    U"\u00ff\u00d6\u00dc\u00a2\u00a3\u00a5\u20a7\u0192"
    U"\u00e1\u00ed\u00f3\u00fa\u00f1\u00d1\u00aa\u00ba"
    U"\u00bf\u2310\u00ac\u00bd\u00bc\u00a1\u00ab\u00bb"
    U"\u2591\u2592\u2593\u2502\u2524\u2561\u2562\u2556"
    U"\u2555\u2563\u2551\u2557\u255d\u255c\u255b\u2510"
    U"\u2514\u2534\u252c\u251c\u2500\u253c\u255e\u255f"
    U"\u255a\u2554\u2569\u2566\u2560\u2550\u256c\u2567"
    U"\u2568\u2564\u2565\u2559\u2558\u2552\u2553\u256b"
    U"\u256a\u2518\u250c\u2588\u2584\u258c\u2590\u2580"
    U"\u03b1\u00df\u0393\u03c0\u03a3\u03c3\u00b5\u03c4"
    U"\u03a6\u0398\u03a9\u03b4\u221e\u03c6\u03b5\u2229"
    U"\u2261\u00b1\u2265\u2264\u2320\u2321\u00f7\u2248"
    U"\u00b0\u2219\u00b7\u221a\u207f\u00b2\u25a0\u00a0";

inline char32_t character(unsigned char b) noexcept
{
    return b < 128 ? b : high_cp437[b - 128];
}

inline void append_utf8(std::string& result, char32_t ch)
{
    if (ch < 128) {
        result.push_back(static_cast<char>(ch));
        return;
    }
    int shift = ch < 0x800 ? 6 : ch < 0x10000 ? 12 : 18;
    unsigned prefix = shift == 6 ? 0xc0 : shift == 12 ? 0xe0 : 0xf0;
    result.push_back(static_cast<char>(prefix | (ch >> shift)));
    while (shift > 0) {
        shift -= 6;
        result.push_back(static_cast<char>(0x80 | ((ch >> shift) & 63)));
    }
}

// Consume one scalar or the longest valid prefix of a malformed sequence.
// Streaming callers can retain an incomplete prefix by passing final=false.
inline std::optional<char32_t> next_utf8(std::string_view& text, encoding_errors policy,
                                         bool final = true)
{
    if (text.empty())
        return {};
    unsigned char lead = text.front();
    auto invalid = [&](unsigned count) -> char32_t {
        text.remove_prefix(count);
        if (policy == encoding_errors::strict)
            throw error(errc::encoding, "invalid UTF-8");
        return 0xfffd;
    };
    if (lead < 128) {
        text.remove_prefix(1);
        return lead;
    }
    if (lead < 0xc2 || lead > 0xf4)
        return invalid(1);
    unsigned width = lead < 0xe0 ? 2 : lead < 0xf0 ? 3 : 4;
    char32_t ch = lead & (0x7f >> width);
    for (unsigned i = 1; i < width; ++i) {
        if (i == text.size()) {
            if (!final)
                return {};
            return invalid(i);
        }
        unsigned char b = text[i];
        if (b < 0x80 || b > 0xbf ||
            (i == 1 && ((lead == 0xe0 && b < 0xa0) || (lead == 0xed && b >= 0xa0)
                     || (lead == 0xf0 && b < 0x90) || (lead == 0xf4 && b >= 0x90))))
            return invalid(i);
        ch = (ch << 6) | (b & 63);
    }
    text.remove_prefix(width);
    return ch;
}

inline std::string decode(std::string_view bytes, encoding format, encoding_errors policy)
{
    std::string result;
    if (format == encoding::cp437) {
        for (unsigned char byte : bytes)
            append_utf8(result, character(byte));
    } else {
        while (auto scalar = next_utf8(bytes, policy))
            append_utf8(result, *scalar);
    }
    return result;
}

inline std::optional<unsigned char> cp437_byte(char32_t scalar) noexcept
{
    if (scalar < 128)
        return static_cast<unsigned char>(scalar);
    auto index = high_cp437.find(scalar);
    if (index == high_cp437.npos)
        return {};
    return static_cast<unsigned char>(128 + index);
}

inline std::string encode(std::string_view text, encoding_errors policy)
{
    std::string result;
    while (auto scalar = next_utf8(text, policy)) {
        if (auto byte = cp437_byte(*scalar)) {
            result.push_back(static_cast<char>(*byte));
        } else if (policy == encoding_errors::replace) {
            result.push_back('?');
        } else {
            throw error(errc::encoding, "character outside CP437");
        }
    }
    return result;
}

template<std::size_t N>
std::string field(const char (&bytes)[N])
{
    return std::string(bytes, std::find(bytes, bytes + N, '\0'));
}

template<std::size_t N>
std::array<char, N> fixed(std::string_view bytes, std::string_view label)
{
    if (bytes.size() >= N || bytes.find('\0') != bytes.npos)
        throw error(errc::invalid_argument, label);
    std::array<char, N> result{};
    std::copy(bytes.begin(), bytes.end(), result.begin());
    return result;
}

inline void check_path(std::string_view path)
{
    if (path.empty() || path.find('\0') != path.npos)
        throw error(errc::invalid_argument, "invalid path");
#ifdef _WIN32
    for (unsigned char byte : path)
        if (byte >= 128)
            throw error(errc::encoding, "Windows path requires ASCII");
#endif
}

} // namespace opendoors::detail
#endif
