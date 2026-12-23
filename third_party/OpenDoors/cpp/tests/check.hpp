#pragma once
#include <opendoors.hpp>
#include <iostream>
#include <cstdlib>

#define CHECK(condition) do { if (!(condition)) { \
    std::cerr << __FILE__ << ':' << __LINE__ << " failed " #condition << '\n'; \
    std::exit(2); \
} } while (false)

template<class F>
opendoors::error expect(opendoors::errc code, F test)
{
    try {
        test();
    } catch (const opendoors::error& e) {
        if (e.code() == code)
            return e;
        std::cerr << "unexpected error " << e.what() << '\n';
    }
    std::cerr << "expected error " << static_cast<int>(code) << '\n';
    std::exit(2);
}
