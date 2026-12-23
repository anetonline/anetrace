#ifndef OPENDOORS_DETAIL_READ_HPP
#define OPENDOORS_DETAIL_READ_HPP

namespace opendoors {

inline event door::read_event()
{
    auto next = input_.read(native_, std::nullopt);
    if (!next)
        throw error(errc::session_ended, "blocking input ended");
    return *next;
}

inline bool door::key_pending() const
{
    return native_.call([](auto&) { return od_key_pending() != 0; }) || input_.replay.has_value();
}

inline void door::clear_input()
{
    native_.checked("clear input", [] { od_clear_keybuffer(); });
    input_ = {};
}

inline void door::sleep(duration delay)
{
    using clock = std::chrono::steady_clock;
    auto end = clock::now() + std::chrono::milliseconds(detail::milliseconds(delay));
    do {
        auto left = std::max(end - clock::now(), clock::duration::zero());
        auto slice = std::min<tODMilliSec>(50, detail::milliseconds(left));
        native_.call([&](auto&) { od_sleep(slice); });
        poll();
    } while (clock::now() < end);
}

inline void door::reset_inactivity()
{
    native_.checked("reset inactivity", [] { return od_reset_inactivity(); });
}

inline std::string door::read_line(std::size_t capacity)
{
    if (!capacity || capacity > 65534)
        throw error(errc::invalid_argument, "line capacity");
    const bool utf8 = terminal().charset == encoding::utf8;
    std::string line;
    std::size_t used = 0;
    for (;;) {
        auto [k, source] = read_event();
        auto ch = std::get_if<char32_t>(&k);
        if (ch && (*ch == U'\r' || *ch == U'\n')) {
            if (*ch == U'\r')
                input_.after_cr[static_cast<unsigned>(source)] = 1;
            println();
            return line;
        }
        if ((ch && (*ch == U'\b' || *ch == 127)) || k == key(extended_key::del)) {
            if (!line.empty()) {
                auto start = line.size() - 1;
                while (start && (line[start] & 0xc0) == 0x80)
                    --start;
                used -= utf8 ? line.size() - start : 1;
                line.resize(start);
                print("\b \b");
            }
        } else if (ch && *ch >= 32 && (*ch < 127 || *ch >= 160)) {
            std::string text;
            detail::append_utf8(text, *ch);
            auto width = utf8 ? text.size() : 1;
            if (used + width <= capacity) {
                print(text);
                used += width;
                line += text;
            }
        }
    }
}

inline char door::answer(std::string_view choices)
{
    if (choices.empty() || !std::all_of(choices.begin(), choices.end(),
            [](unsigned char b) { return b >= 32 && b <= 126; }))
        throw error(errc::invalid_argument, "answer choices");
    auto fold = [](char32_t c) { return c >= U'A' && c <= U'Z' ? c + 32 : c; };
    for (;;) {
        auto k = read_key();
        if (auto ch = std::get_if<char32_t>(&k))
            for (char choice : choices)
                if (fold(choice) == fold(*ch))
                    return choice;
    }
}

} // namespace opendoors
#endif
