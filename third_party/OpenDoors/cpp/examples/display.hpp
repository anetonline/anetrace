#pragma once

#include <opendoors.hpp>
#include <cstdint>
#include <ctime>
#include <utility>

namespace display {

// The native display uses one CP437 byte per cell, even on UTF-8 connections.
// Fit the converted text so truncation never splits a UTF-8 character.
inline void column(opendoors::door& door, std::string_view text, std::size_t width)
{
    auto cells = opendoors::from_utf8(text, opendoors::encoding::cp437,
                                     opendoors::encoding_errors::replace);
    cells.resize(width, ' ');
    door.write_encoded(cells);
}

inline std::uint32_t now()
{
    using namespace std::chrono;
    auto seconds = duration_cast<std::chrono::seconds>(system_clock::now().time_since_epoch()).count();
    if (!std::in_range<std::uint32_t>(seconds))
        throw std::runtime_error("date outside the record format");
    return static_cast<std::uint32_t>(seconds);
}

// Vote uses ctime's local date. Ski supplies its own scoreboard format.
inline std::string date(std::uint32_t seconds, const char* format = nullptr)
{
    if (std::in_range<std::time_t>(seconds)) {
        auto stamp = static_cast<std::time_t>(seconds);
        if (!format) {
            if (auto text = std::ctime(&stamp))
                return std::string(text, 24);
        } else if (auto local = std::localtime(&stamp)) {
            char buffer[64];
            if (std::strftime(buffer, sizeof buffer, format, local))
                return buffer;
        }
    }
    return "epoch second " + std::to_string(seconds) + " UTC";
}

} // namespace display
