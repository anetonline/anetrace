#ifndef OPENDOORS_DETAIL_INPUT_HPP
#define OPENDOORS_DETAIL_INPUT_HPP

#include "caller.hpp"
#include <cmath>
#include <cstdint>
#include <limits>

namespace opendoors {

using duration = std::chrono::duration<long double, std::milli>;

namespace detail {

inline tODMilliSec milliseconds(duration value)
{
    auto rounded = std::ceil(value.count());
    if (!(value.count() >= 0 && rounded < OD_NO_TIMEOUT))
        throw error(errc::invalid_argument, "timeout");
    return static_cast<tODMilliSec>(rounded);
}

struct wait {
    DWORD seconds{};
    WORD fraction{};
    tODMilliSec relative{};
    bool absolute{};
};

inline wait add_ms(DWORD seconds, WORD fraction, tODMilliSec delta)
{
    std::uint64_t ms = std::uint64_t(fraction) + delta;
    auto end = seconds + ms / 1000;
    if (end > std::numeric_limits<DWORD>::max())
        throw error(errc::invalid_argument, "session deadline");
    return {static_cast<DWORD>(end), static_cast<WORD>(ms % 1000), 0, true};
}

inline wait deadline(const session& native, std::optional<duration> timeout)
{
    auto ms = timeout ? milliseconds(*timeout) : tODMilliSec(OD_NO_TIMEOUT);
    if (!timeout || ms == 0)
        return {0, 0, ms, false};
    DWORD seconds{};
    WORD fraction{};
    native.checked("session time", [&] { od_get_time(&seconds, &fraction); });
    return add_ms(seconds, fraction, ms);
}

inline wait absolute_wait(std::chrono::milliseconds elapsed)
{
    auto ms = elapsed.count();
    if (ms < 0 || ms / 1000 > std::numeric_limits<DWORD>::max())
        throw error(errc::invalid_argument, "session deadline");
    return {static_cast<DWORD>(ms / 1000), static_cast<WORD>(ms % 1000), 0, true};
}

struct sample {
    bool remote, extended;
    unsigned char byte;
};

inline std::optional<sample> read_sample(const session& native, wait limit, WORD flags)
{
    tODInputEvent input{};
    auto [ok, code] = native.call([&](auto& c) {
        c.od_error = 0;
        auto status = limit.absolute
            ? od_get_input_until(&input, limit.seconds, limit.fraction, flags)
            : od_get_input(&input, limit.relative, flags);
        return std::pair{status, int(c.od_error)};
    });
    if (!ok) {
        if (code)
            throw failure("input", code);
        if (carrier(native) == connection::disconnected)
            throw error(errc::disconnected, "carrier lost");
        return {};
    }
    return sample{input.bFromRemote != 0, input.EventType == EVENT_EXTENDED_KEY,
                  static_cast<unsigned char>(input.chKeyPress)};
}

class decoder {
    std::array<char, 4> prefix_{};
    unsigned length_{};

public:
    std::optional<sample> replay;
    // Either keyboard can have a CR awaiting its matching LF. Two unsigned
    // flags keep the storage and alignment of the former optional origin.
    std::array<unsigned, 2> after_cr{};

    bool idle() const noexcept { return !length_ && !replay; }

    // A byte read can consume just the lead of a retained UTF-8 prefix.
    bool orphaned() const noexcept
    {
        return length_ && static_cast<unsigned char>(prefix_[0]) < 0xc2;
    }

    std::optional<sample> take_byte()
    {
        if (!length_)
            return {};
        auto byte = static_cast<unsigned char>(prefix_[0]);
        std::shift_left(prefix_.begin(), prefix_.begin() + length_, 1);
        --length_;
        return sample{true, false, byte};
    }

    bool expired(const session& native, wait limit) const
    {
        if (!limit.absolute || idle())
            return false;
        DWORD seconds{};
        WORD fraction{};
        native.checked("session time", [&] { od_get_time(&seconds, &fraction); });
        return std::pair{seconds, fraction} >= std::pair{limit.seconds, limit.fraction};
    }

    std::optional<event> accept(sample s, bool utf8, bool local_mode, encoding_errors policy)
    {
        auto source = s.remote && !local_mode ? origin::remote : origin::local;
        if (s.extended && (!s.remote || !length_))
            return event{static_cast<extended_key>(s.byte), source};
        if (!s.remote || !utf8)
            return event{character(s.byte), source};

        // Only a remote character can continue a remote UTF-8 prefix.
        // Save an interrupting byte or scan code for the next read, also
        // when strict decoding reports the broken prefix to the caller.
        if (s.extended) {
            replay = s;
            length_ = 0;
            if (policy == encoding_errors::strict)
                throw error(errc::encoding, "interrupted UTF-8 sequence");
            return event{U'\ufffd', source};
        }
        prefix_[length_++] = static_cast<char>(s.byte);
        std::string_view remaining(prefix_.data(), length_);
        std::optional<char32_t> scalar;
        try {
            scalar = next_utf8(remaining, policy, false);
        } catch (const error&) {
            length_ = 0;
            if (!remaining.empty())
                replay = s;
            throw;
        }
        if (!scalar)
            return {};
        length_ = 0;
        if (!remaining.empty())
            replay = s;
        return event{*scalar, source};
    }

    std::optional<event> read(const session& native, std::optional<duration> timeout)
    {
        return read(native, deadline(native, timeout));
    }

    std::optional<event> read(const session& native, wait limit)
    {
        bool utf8 = terminal(native).charset == encoding::utf8;
        bool local_mode = local(native);
        if (expired(native, limit))
            return {};
        if (orphaned()) {
            take_byte();
            if (native.policy == encoding_errors::strict)
                throw error(errc::encoding, "orphaned UTF-8 continuation");
            return event{U'\ufffd', local_mode ? origin::local : origin::remote};
        }
        for (;;) {
            auto s = std::exchange(replay, {});
            if (!s)
                s = read_sample(native, limit, GETIN_RAWCTRL);
            if (!s)
                return {};
            auto source = s->remote && !local_mode ? origin::remote : origin::local;
            if (std::exchange(after_cr[static_cast<unsigned>(source)], 0)
                && !s->extended && s->byte == '\n')
                continue;
            if (auto result = accept(*s, utf8, local_mode, native.policy))
                return result;
        }
    }
};

} // namespace detail
} // namespace opendoors
#endif
