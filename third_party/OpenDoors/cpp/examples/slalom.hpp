#pragma once
#include <opendoors.hpp>
#include <algorithm>
#include <charconv>
#include <cstdint>
#include <random>
#include <utility>

namespace ski {

// Columns are one-based. A turn takes one frame, with no sideways motion.
class course {
    std::minstd_rand random_;
    int player_ = 17, left_ = 1, right_ = 32, direction_ = 1;
    std::uint32_t points_ = 0;

public:
    explicit course(unsigned seed) : random_(seed) {}
    int player() const { return player_; }
    int left() const { return left_; }
    int right() const { return right_; }
    int direction() const { return direction_; }
    std::uint32_t points() const { return points_; }

    void steer(opendoors::key key)
    {
        using opendoors::extended_key;
        if (auto ch = std::get_if<char32_t>(&key)) {
            switch (*ch) {
            case U'q': case U'Q': case U'a': case U'A': --player_; break;
            case U'w': case U'W': case U'd': case U'D': ++player_; break;
            }
        } else {
            auto arrow = std::get<extended_key>(key);
            if (arrow == extended_key::left) --player_;
            if (arrow == extended_key::right) ++player_;
        }
    }

    bool move_course()
    {
        std::uniform_int_distribution<int> percent(0, 99);
        if (percent(random_) < 10) {
            direction_ *= -1;
        } else {
            left_ += direction_;
            right_ += direction_;
        }
        bool shrink = (points_ + 1) % 100 == 0;
        if (shrink) {
            if (percent(random_) < 50) ++left_;
            else --right_;
        }
        if (left_ < 1) {
            direction_ = 1;
            ++left_;
            ++right_;
        } else if (right_ > 79) {
            direction_ = -1;
            --left_;
            --right_;
        }
        return shrink;
    }

    bool advance()
    {
        if (player_ <= left_ || player_ >= right_) return false;
        ++points_;
        return true;
    }
};

struct score {
    std::uint32_t points;
    std::string name;
    std::uint32_t played;
};
using scores = std::vector<score>;

inline std::string clean_name(std::string_view name)
{
    auto text = opendoors::to_utf8(name, opendoors::encoding::utf8);
    std::string result;
    for (std::size_t i = 0; i < text.size(); ++i) {
        unsigned char byte = text[i];
        if (byte < 32 || byte == 127) continue;
        // In valid UTF-8 all C1 control characters start with C2.
        if (byte == 0xc2 && static_cast<unsigned char>(text[i+1]) < 0xa0)
            ++i;
        else
            result += text[i];
    }
    return result;
}

inline bool record(scores& board, std::uint32_t points, std::string_view name, std::uint32_t played)
{
    auto pos = std::find_if(board.begin(), board.end(),
                            [points](const score& row) { return points >= row.points; });
    if (pos == board.end() && board.size() == 15) return false;
    board.insert(pos, score{points, clean_name(name), played});
    if (board.size() > 15) board.resize(15);
    return true;
}

inline std::string serialize(const scores& board)
{
    std::string text = "SKI2\n";
    for (auto& [points, name, played] : board)
        text += std::to_string(points) + "\t" + name + "\t" + std::to_string(played) + "\n";
    if (text.size() > 8192) throw std::runtime_error("score file too large");
    return text;
}

inline scores parse(std::string_view text)
{
    scores board;
    constexpr auto bad = "invalid Ski score record";
    if (!text.starts_with("SKI2\n")) throw std::runtime_error(bad);
    text.remove_prefix(5);
    while (!text.empty()) {
        auto end = text.find('\n');
        if (end == text.npos || board.size() == 15) throw std::runtime_error(bad);
        auto row = text.substr(0, end);
        text.remove_prefix(end + 1);
        std::uint32_t points;
        auto last = row.data() + row.size();
        auto [ptr, ec] = std::from_chars(row.data(), last, points);
        if (ec != std::errc{} || ptr == last || *ptr != '\t') throw std::runtime_error(bad);
        auto tab = std::find(ptr + 1, last, '\t');
        if (tab == last) throw std::runtime_error(bad);
        std::string name(ptr + 1, tab);
        if (name != clean_name(name)) throw std::runtime_error(bad);
        std::uint32_t played;
        auto [stop, error] = std::from_chars(tab + 1, last, played);
        if (error != std::errc{} || stop != last) throw std::runtime_error(bad);
        board.push_back({points, std::move(name), played});
    }
    return board;
}

} // namespace ski
