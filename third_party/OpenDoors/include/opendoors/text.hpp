#ifndef OPENDOORS_TEXT_HPP
#define OPENDOORS_TEXT_HPP

#include "detail/text.hpp"

namespace opendoors {

// Convert counted text for legacy files without changing the display state.
inline std::string to_utf8(std::string_view bytes, encoding source,
                           encoding_errors policy = encoding_errors::strict)
{
    return detail::decode(bytes, source, policy);
}

inline std::string from_utf8(std::string_view text, encoding target,
                             encoding_errors policy = encoding_errors::strict)
{
    if (target == encoding::cp437)
        return detail::encode(text, policy);
    return detail::decode(text, encoding::utf8, policy);
}

// Replace each unmapped character or malformed UTF-8 subpart, or omit it
// with std::nullopt. Counted strings can contain a literal zero byte.
inline std::string encode_cp437(std::string_view text, std::optional<unsigned char> replacement)
{
    std::string result;
    result.reserve(text.size());
    while (auto scalar = detail::next_utf8(text, encoding_errors::replace)) {
        auto byte = detail::cp437_byte(*scalar);
        if (!byte)
            byte = replacement;
        if (byte)
            result.push_back(static_cast<char>(*byte));
    }
    return result;
}

} // namespace opendoors
#endif
