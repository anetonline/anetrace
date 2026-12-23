# `door::repeat` (C++20)

Write one character repeatedly with the current attribute.

## Synopsis

```cpp
void repeat(char32_t character, std::size_t count);
```

## Description

Pass a Unicode code point and a repetition count. The binding converts the character
to one CP437 glyph and divides large counts into runs of at most 255. Zero still
checks the session and character. Normal wrapping and scrolling apply.

## Return value

Returns `void` on success.

## Errors

A character outside CP437 reports `errc::encoding` in strict mode. Replacement mode
uses a question mark.

## Example

Use `opendoors` names with an active `door& d`.

```cpp
d.repeat(U'─', 40);
```

## See also

[`door::put_byte`](door-put_byte.md),
[`door::print`](door-print.md),
[`od_repeat`](../api/od_repeat.md),
[C++ exceptions](index.md#errors)
