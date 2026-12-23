# `door::println` (C++20)

Display literal text on both screens and end the line.

## Synopsis

```cpp
void println(std::string_view text = {});

template<class... Args> requires (sizeof...(Args) > 0)
void println(std::format_string<Args...> fmt, Args&&... args);
```

## Description

A single string view is literal UTF-8. Braces are ordinary characters. With
`__cpp_lib_format >= 202106L`, supplying at least one extra argument selects the
checked `std::format` overload. Formatting runs before conversion. Omitting text
writes a blank line. The call appends CR LF.

Percent signs and backticks in the result are literal. Control characters retain their
terminal effects. Text becomes CP437 screen cells. The native library performs any
UTF-8 wire conversion. Success cannot confirm delivery to the peer.

## Return value

Returns `void` on success.

## Errors

In strict mode, text outside CP437 reports `errc::encoding` before any part of this
display block is sent. Replacement mode writes `?` for each unavailable glyph. An
operation that triggers native shutdown reports `errc::session_ended`.

## Example

`door` is an active `opendoors::door&`.

```cpp
door.println("Score: " + std::to_string(42));
```

## See also

[`door::print`](door-print.md),
[`door::write_encoded`](door-write_encoded.md),
[`door::set_color`](door-set_color.md),
[`od_disp`](../api/od_disp.md),
[C++ exceptions](index.md#errors)
