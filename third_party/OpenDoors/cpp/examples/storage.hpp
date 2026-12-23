#pragma once

#include <cstdio>
#include <filesystem>
#include <fstream>
#include <memory>
#include <span>
#include <stdexcept>
#include <string>
#include <type_traits>
#include <vector>

namespace storage {

// The caller holds the named reservation throughout reading and replacing.
template<class Record>
std::vector<Record> load(const std::string& path, std::size_t limit)
{
    static_assert(std::is_trivially_copyable_v<Record>);
    if (!std::filesystem::exists(path))
        return {};
    auto size = std::filesystem::file_size(path);
    if (size % sizeof(Record) || size / sizeof(Record) > limit)
        throw std::runtime_error("invalid record length in " + path);

    std::vector<Record> rows(size / sizeof(Record));
    std::ifstream input(path, std::ios::binary);
    if (!input || (size && !input.read(reinterpret_cast<char*>(rows.data()),
                                       static_cast<std::streamsize>(size))))
        throw std::runtime_error("cannot read " + path);
    return rows;
}

inline void replace(const std::string& path, std::span<const std::byte> data)
{
    auto staging = path + ".new";
    using file = std::unique_ptr<std::FILE, decltype(&std::fclose)>;
    file out(std::fopen(staging.c_str(), "wbx"), &std::fclose);
    if (!out)
        throw std::runtime_error("cannot create " + staging);
    try {
        auto written = std::fwrite(data.data(), 1, data.size(), out.get());
        if (std::fclose(out.release()) != 0 || written != data.size())
            throw std::runtime_error("cannot write " + staging);
        std::filesystem::rename(staging, path);
    } catch (...) {
        std::error_code ignored;
        std::filesystem::remove(staging, ignored);
        throw;
    }
}

} // namespace storage
