#include <opendoors.hpp>
#include <opendoors.hpp>
#include <OpenDoor.h>
#include <algorithm>
#include <chrono>
#include <span>
#include <variant>
#include <type_traits>
#include <iostream>
#include <filesystem>
#ifndef _WIN32
#include <dlfcn.h>
#endif

struct packing_check { char c; double d; };
static_assert(alignof(packing_check) == alignof(double));
static_assert(std::is_base_of_v<std::runtime_error, opendoors::error>);
static_assert(std::is_same_v<opendoors::key, std::variant<char32_t, opendoors::extended_key>>);

tODControl* other_control();

// Prove the loader used this SDK, including when another release is installed.
bool loaded_from(const std::filesystem::path& expected)
{
#ifdef _WIN32
    auto module = GetModuleHandleW(expected.filename().c_str());
    wchar_t path[32768];
    auto size = module ? GetModuleFileNameW(module, path, 32768) : 0;
    return size && size < 32768 && std::filesystem::equivalent(path, expected);
#else
    Dl_info info{};
    auto symbol = dlsym(RTLD_DEFAULT, "od_control_get");
    return symbol && dladdr(symbol, &info) && std::filesystem::equivalent(info.dli_fname, expected);
#endif
}

int main(int argc, char** argv)
{
    if (argc == 2 && !loaded_from(argv[1]))
        return 2;
    std::cout << "C++ " << __cplusplus;
#if defined(_LIBCPP_VERSION)
    std::cout << " libc++ " << _LIBCPP_VERSION;
#elif defined(__GLIBCXX__)
    std::cout << " libstdc++ " << __GLIBCXX__;
#elif defined(_MSVC_STL_VERSION)
    std::cout << " MSVC STL " << _MSVC_STL_VERSION;
#endif
    std::cout << '\n';
    opendoors::error e(opendoors::errc::native, "check", 42);
    opendoors::error plain(opendoors::errc::invalid_argument, "test");
    return !(e.code() == opendoors::errc::native && e.native_code() == 42
        && e.operation() == "check" && std::string_view(e.what()).find("42") != std::string_view::npos
        && !plain.native_code() && other_control() == od_control_get()
        && std::min(1, 2) == 1 && std::span("C++").size() == 4);
}
