#ifndef OPENDOORS_DETAIL_TRANSPORT_HPP
#define OPENDOORS_DETAIL_TRANSPORT_HPP

namespace opendoors {

inline std::size_t door::read_raw(std::span<std::byte> data, std::optional<duration> timeout)
{
    native_.check_active();
    if (data.empty())
        return 0;
    if (input_.replay || detail::local(native_))
        throw error(errc::unsupported, "raw read requires an idle remote stream");
    auto limit = detail::deadline(native_, timeout);
    std::size_t count = 0;
    try {
        for (auto& byte : data) {
            auto s = input_.take_byte();
            if (!s)
                s = detail::read_sample(native_, limit, GETIN_RAW);
            if (!s) {
                if (count)
                    break;
                throw error(errc::timeout, "raw read timed out");
            }
            if (!s->remote || s->extended) {
                input_.replay = s;
                throw error(errc::unsupported, "pending operator key");
            }
            input_.after_cr[static_cast<unsigned>(origin::remote)] = 0;
            byte = std::byte{s->byte};
            ++count;
            limit = {}; // After the first byte, only drain available input.
        }
    } catch (const error&) {
        if (!count)
            throw;
    }
    return count;
}

inline std::size_t door::write_raw(std::span<const std::byte> data, std::optional<duration> timeout)
{
    INT sent{};
    try {
        if (detail::local(native_))
            throw error(errc::unsupported, "no remote stream");
        auto size = detail::byte_count(data.size());
        auto ms = timeout ? detail::milliseconds(*timeout) : tODMilliSec(OD_NO_TIMEOUT);
        auto [status, code] = native_.call([&](auto& c) {
            c.od_error = 0;
            auto result = od_send(data.data(), size, &sent, ms);
            return std::pair{result, int(c.od_error)};
        });
        if (status == OD_SEND_TIMEOUT)
            throw error(errc::timeout, "raw write timed out");
        if (status != OD_SEND_OK || sent != size)
            throw detail::failure("raw write", code);
        return data.size();
    } catch (const error& cause) {
        // Native shutdown can interrupt a send after accepting a prefix.
        throw send_error(cause, std::min(data.size(), std::size_t(std::max(0, sent))));
    }
}

inline std::optional<telnet_info> door::telnet_status() const
{
    BOOL rx{}, tx{}, reported{};
    auto [ok, code] = native_.call([&](auto& c) {
        c.od_error = 0;
        auto status = od_get_telnet_binary(&rx, &tx, &reported);
        return std::pair{status, int(c.od_error)};
    });
    if (!ok) {
        if (code == ERR_UNSUPPORTED)
            return {};
        throw detail::failure("Telnet status", code);
    }
    auto mode = rx ? (tx ? telnet_binary::both : telnet_binary::receive)
                   : (tx ? telnet_binary::transmit : telnet_binary::none);
    return telnet_info{mode, reported != 0};
}

class output_guard {
    friend class door;
    door* owner_;

    static bool set_output(door& d, bool enabled)
    {
        bool previous{};
        d.native_.checked("unsolicited output", [&] {
            previous = od_enable_unsolicited_output(enabled) != 0;
        });
        return previous;
    }

    explicit output_guard(door& d) : owner_(&d)
    {
        d.native_.check_active();
        if (!d.suppression_depth_)
            d.previous_output_ = set_output(d, false);
        ++d.suppression_depth_;
    }

public:
    output_guard(const output_guard&) = delete;
    output_guard& operator=(const output_guard&) = delete;

    void restore(std::exception_ptr primary = {})
    {
        if (!owner_ || detail::ended.load())
            return;
        owner_->native_.check_active();
        auto& d = *std::exchange(owner_, nullptr);
        if (--d.suppression_depth_)
            return;
        try {
            set_output(d, d.previous_output_);
        } catch (...) {
            if (primary)
                throw cleanup_error(primary, std::current_exception());
            throw;
        }
    }

    ~output_guard() noexcept
    {
        try { restore(); }
        catch (...) { /* Use restore() to observe deferred shutdown. */ }
    }
};

inline output_guard door::suppress_unsolicited_output()
{
    return output_guard(*this);
}

} // namespace opendoors
#endif
