#ifndef OPENDOORS_DETAIL_NOTIFICATIONS_HPP
#define OPENDOORS_DETAIL_NOTIFICATIONS_HPP

#include "text.hpp"

namespace opendoors::detail {

// These V6 callbacks run synchronously on the serialized application flow.
// They have no context pointer. Use fixed process-lifetime storage and
// defer string conversion and all application work until the application drains it.
class notification_queue {
    struct entry {
        notification_kind kind;
        char bytes[160];
    };
    std::array<entry, 32> entries_{};
    std::size_t used_{}, dropped_{};

public:
    bool enabled{}, lost{};

    void push(notification_kind kind, const char* message = nullptr) noexcept
    {
        if (!enabled)
            return;
        if (used_ == entries_.size()) {
            ++dropped_;
            return;
        }
        auto& e = entries_[used_++];
        e = {kind, {}};
        if (message)
            for (std::size_t i = 0; i < sizeof e.bytes && message[i]; ++i)
                e.bytes[i] = message[i];
    }

    std::vector<notification> drain()
    {
        std::vector<notification> batch;
        batch.reserve(used_ + (dropped_ != 0));
        for (std::size_t i = 0; i < used_; ++i) {
            const auto& e = entries_[i];
            batch.push_back({e.kind, decode(field(e.bytes), encoding::cp437, encoding_errors::strict)});
        }
        if (dropped_)
            batch.push_back({notification_kind::overflow, {}, dropped_});
        used_ = dropped_ = 0;
        return batch;
    }
};

inline notification_queue notices;

} // namespace opendoors::detail
#endif
