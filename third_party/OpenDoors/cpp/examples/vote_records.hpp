#pragma once

#include <algorithm>
#include <array>
#include <charconv>
#include <cstdint>
#include <optional>
#include <opendoors.hpp>
#include <stdexcept>
#include <string_view>
#include <type_traits>

// The record format is shared with examples/ex_votio.c. Use byte arrays
// throughout so existing padding and inactive answer slots survive edits.
namespace vote {

inline std::string creator_bytes(std::string_view name, opendoors::encoding charset)
{
    auto bytes = opendoors::from_utf8(name, charset, opendoors::encoding_errors::replace);
    if (bytes.size() > 35) {
        std::size_t end = 35;
        if (charset == opendoors::encoding::utf8)
            while ((static_cast<unsigned char>(bytes[end]) & 0xc0) == 0x80)
                --end;
        bytes.resize(end);
    }
    return bytes;
}

inline std::string creator_text(std::string_view bytes, opendoors::encoding charset)
{
    try {
        return opendoors::to_utf8(bytes, charset);
    } catch (const opendoors::error& e) {
        if (charset != opendoors::encoding::utf8 || e.code() != opendoors::errc::encoding)
            throw;
        return opendoors::to_utf8(bytes, opendoors::encoding::cp437);
    }
}

struct le32 {
    std::array<unsigned char, 4> bytes{};

    std::uint32_t get() const
    {
        std::uint32_t n = 0;
        for (auto it = bytes.rbegin(); it != bytes.rend(); ++it)
            n = (n << 8) | *it;
        return n;
    }

    void set(std::uint32_t n)
    {
        for (auto& b : bytes) {
            b = static_cast<unsigned char>(n);
            n >>= 8;
        }
    }
};

template<std::size_t N>
struct field {
    std::array<char, N> bytes{};

    std::string_view get() const
    {
        auto end = std::ranges::find(bytes, '\0');
        if (end == bytes.end())
            throw std::runtime_error("unterminated Vote record field");
        return {bytes.data(), static_cast<std::size_t>(end - bytes.begin())};
    }

    void set(std::string_view s)
    {
        if (s.size() >= N || s.find('\0') != s.npos)
            throw std::runtime_error("invalid Vote record field");
        bytes.fill(0);
        std::ranges::copy(s, bytes.begin());
    }
};

struct user_record {
    static constexpr auto path = "vote.usr";
    static constexpr auto resource = "VoteUsers";
    static constexpr std::size_t limit = 30000;
    field<36> name;
    std::array<unsigned char, 200> voted{};

    void validate() const
    {
        name.get();
        if (std::ranges::any_of(voted, [](auto flag) { return flag > 1; }))
            throw std::runtime_error("invalid Vote user record");
    }
};

struct answers_full : std::runtime_error {
    answers_full() : std::runtime_error("Sorry, this question already has the maximum number of answers.") {}
};

struct question {
    static constexpr auto path = "vote.qst";
    static constexpr auto resource = "VoteQuestions";
    static constexpr std::size_t limit = 200;
    field<72> title;
    std::array<field<32>, 15> answers;
    le32 count;
    std::array<le32, 15> votes;
    le32 total, open;
    field<36> creator;
    le32 created;

    void validate() const
    {
        title.get();
        creator.get();
        if (count.get() > answers.size() || open.get() > 1)
            throw std::runtime_error("invalid Vote question record");
        for (unsigned i = 0; i < count.get(); ++i)
            answers[i].get();
    }

    unsigned append(std::string_view answer)
    {
        auto i = count.get();
        if (i >= answers.size()) throw answers_full{};
        if (!open.get())
            throw std::runtime_error("no more answers allowed");
        answers[i].set(answer);
        votes[i].set(0);
        count.set(i + 1);
        return i;
    }

    void increment(unsigned i)
    {
        if (i >= count.get() || i >= votes.size() ||
            votes[i].get() == UINT32_MAX || total.get() == UINT32_MAX)
            throw std::runtime_error("invalid Vote answer or count overflow");
        votes[i].set(votes[i].get() + 1);
        total.set(total.get() + 1);
    }
};

static_assert(sizeof(user_record) == 236 && std::is_trivially_copyable_v<user_record>);
static_assert(sizeof(question) == 664 && std::is_trivially_copyable_v<question>);

inline std::optional<unsigned> choice(std::string_view text, std::size_t count)
{
    if (text.empty())
        return {};
    unsigned index{};
    auto end = text.data() + text.size();
    auto parsed = std::from_chars(text.data(), end, index);
    if (parsed.ec != std::errc{} || parsed.ptr != end || !index || index > count)
        return {};
    return index - 1;
}

} // namespace vote
