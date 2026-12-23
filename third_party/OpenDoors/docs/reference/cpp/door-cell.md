# `door::cell` (C++20)

Read one character and attribute without moving the cursor.

## Synopsis

```cpp
screen_cell cell(int row, int column) const;
```

## Description

Rows and columns start at zero inside the active window. Supply the row first. The
binding adds one before calling the native interface. A remote session uses the
virtual screen even if the operator’s console is smaller. The library decodes one
CP437 screen byte to a character even on a UTF-8 connection. The attribute is the byte
stored at that location, which can differ from the current drawing attribute. The read
leaves the character and attribute unchanged.

## Return value

A `screen_cell` containing `char32_t character` and `unsigned char attribute`.

## Errors

A location outside the current window reports `errc::invalid_argument`. Failure to
read the screen can report `errc::native`.

## Example

`door` is an active `opendoors::door&`.

```cpp
auto first = door.cell(0, 0);
door.set_attribute(first.attribute);
```

## See also

[`door::cursor`](door-cursor.md),
[`door::set_attribute`](door-set_attribute.md),
[`door::save_screen`](door-save_screen.md),
[`od_gettext`](../api/od_gettext.md),
[C++ exceptions](index.md#errors)
