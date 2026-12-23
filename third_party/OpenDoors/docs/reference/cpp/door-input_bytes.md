# `door::input_bytes` (C++20)

Read and echo a line within an inclusive byte range.

## Synopsis

```cpp
std::string input_bytes(std::size_t capacity, unsigned char low = 32, unsigned char high = 255);
```

## Description

Capacity counts data bytes. The binding allocates a separate terminator. The default
range is 32 through 255. V6 handles editing keys and discards input outside the
range. Carriage return finishes the line. The native key reader discards line
feeds. Use `read_line` when the result must be decoded as UTF-8.

## Return value

A `std::string` of encoded input bytes without the terminator. Convert signed `char`
values to `unsigned char` before comparing numeric byte values.

## Errors

Zero capacity, more than `INT_MAX` bytes or `low > high` reports
`errc::invalid_argument`. Finish a partial decoded key or deliberately discard it
with [`clear_input`](door-clear_input.md) first. Pending decoded input reports
`errc::unsupported`.

## Example

Use `opendoors` names with an active `door& d`.

```cpp
auto year = d.input_bytes(4, '0', '9');
```

## See also

[`door::read_line`](door-read_line.md),
[`door::answer_byte`](door-answer_byte.md),
[`door::edit_field`](door-edit_field.md),
[`od_input_str`](../api/od_input_str.md),
[C++ exceptions](index.md#errors)
