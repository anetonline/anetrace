# `door::print_markup` (C++20)

Print UTF-8 text with embedded V6 color changes.

## Synopsis

```cpp
void print_markup(std::string_view text);
```

## Description

Enclose a color description in the configured delimiter, normally a backtick. The
binding converts the text to CP437 and passes it as a single string argument.
Percent signs are literal. Color changes affect subsequent output. Use `print` when
text must be shown without interpreting color markup.

## Return value

Returns `void` on success.

## Errors

Embedded NUL reports `errc::invalid_argument`. In strict mode invalid UTF-8 or a
character outside CP437 reports `errc::encoding`.

## Example

Use `opendoors` names with an active `door& d`.

```cpp
d.print_markup("`bright yellow`75% complete`grey`\r\n");
```

## See also

[`door::print`](door-print.md),
[`door::parse_color`](door-parse_color.md),
[`od_printf`](../api/od_printf.md),
[C++ exceptions](index.md#errors)
