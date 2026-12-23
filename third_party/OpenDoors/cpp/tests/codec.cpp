#include "check.hpp"

using namespace opendoors;
using namespace opendoors::detail;
using enum encoding_errors;
using namespace std::literals;

int main()
{
#ifndef _WIN32
    CHECK(utf8_locale("en_CA.UTF-8"));
    CHECK(utf8_locale("sr_RS.uTf8@latin"));
    CHECK(utf8_locale("UTF-8"));
    CHECK(!utf8_locale("en_US.ISO8859-1@UTF-8"));
    CHECK(!utf8_locale("xx.NOTUTF-8"));
    CHECK(!utf8_locale("C"));
    CHECK(!utf8_locale(""));
#endif
    CHECK(opendoors::from_utf8("Café", encoding::cp437) == "Caf\x82");
    CHECK(opendoors::from_utf8("Café", encoding::utf8) == "Café");
    CHECK(opendoors::from_utf8("☃", encoding::cp437, replace) == "?");
    CHECK(opendoors::encode_cp437("é🔑\0!"sv, '*') == "\x82*\0!"sv);
    CHECK(opendoors::encode_cp437("é🔑\0!"sv, std::nullopt) == "\x82\0!"sv);
    CHECK(opendoors::encode_cp437("\xe2\x80X", '#') == "#X");
    CHECK(opendoors::to_utf8("Caf\x82", encoding::cp437) == "Café");
    CHECK(opendoors::to_utf8("a\0b"sv, encoding::utf8) == "a\0b"sv);
    expect(errc::encoding, [] { opendoors::from_utf8("\xff", encoding::utf8); });
    expect(errc::encoding, [] { opendoors::to_utf8("\xff", encoding::utf8); });
    for (int i = 0; i <= 255; ++i) {
        std::string byte(1, static_cast<char>(i));
        auto text = decode(byte, encoding::cp437, strict);
        CHECK(encode(text, strict) == byte);
        CHECK(decode(text, encoding::utf8, strict) == text);
    }
    CHECK(encode("é┌─┐", strict) == "\x82\xda\xc4\xbf");
    CHECK(decode("🛶", encoding::utf8, strict) == "🛶");
    CHECK(encode("☃", replace) == "?");
    expect(errc::encoding, [] { encode("☃", strict); });
    for (auto bad : {"\xff", "\xc0\x80", "\xed\xa0\x80", "\xe0\x80\x80",
                     "\xf0\x80\x80\x80", "\xf4\x90\x80\x80", "\xe2\x82", "\xc2X"}) {
        expect(errc::encoding, [=] { decode(bad, encoding::utf8, strict); });
        expect(errc::encoding, [=] { encode(bad, strict); });
    }
    CHECK(decode("\xe2\x82X", encoding::utf8, replace) == "�X");
    CHECK(encode("\xf0\x9f", replace) == "?");
    CHECK(decode("\xf4\x8f\xbf\xbf", encoding::utf8, strict) == "\xf4\x8f\xbf\xbf");
    const char raw[] = {'a', 'b'};
    CHECK(field(raw) == "ab");
    CHECK(field("a\0b") == "a");
    CHECK(fixed<3>("ab", "name")[2] == 0);
    expect(errc::invalid_argument, [] { fixed<3>("a\0"sv, "name"); });
    expect(errc::invalid_argument, [] { fixed<3>("abc", "name"); });
    expect(errc::invalid_argument, [] { check_path(""); });
    expect(errc::invalid_argument, [] { check_path("a\0b"sv); });
#ifdef _WIN32
    expect(errc::encoding, [] { check_path("é"); });
#else
    check_path("\xff");
#endif
}
