# `door::set_cursor` (C++20)

Move to a position in the active text window.

## Synopsis

```cpp
void set_cursor(int row, int column);
```

## Description

Rows and columns start at zero inside the active window. Supply the row first. The
binding adds one before calling the native interface. A remote session uses the
virtual screen even if the operator’s console is smaller. The active window can be
smaller than the reported terminal dimensions. AVATAR addresses at most index 254 in
either direction. An invalid move leaves the cursor unchanged.

## Return value

Returns `void` on success.

## Errors

A position outside the active window reports `errc::invalid_argument`. Missing screen
capabilities can report `errc::unsupported`.

## Example

`door` is an active `opendoors::door&`.

```cpp
door.set_cursor(0, 0);
door.print("Title");
```

## See also

[`door::cursor`](door-cursor.md),
[`door::cell`](door-cell.md),
[`door::terminal`](door-terminal.md),
[`od_set_cursor`](../api/od_set_cursor.md),
[C++ exceptions](index.md#errors)
