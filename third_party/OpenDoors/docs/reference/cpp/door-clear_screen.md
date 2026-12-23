# `door::clear_screen` (C++20)

Erase the active output window and home the cursor.

## Synopsis

```cpp
void clear_screen();
```

## Description

When clearing is enabled, the upper-left position becomes row 0, column 0. Cleared
cells receive the current attribute. Operator status lines outside the active window
are preserved. In a remote session the model follows the caller’s dimensions. Some
extended launcher records carry a preference that suppresses the clear. Plain text
terminals receive a form feed when clearing is allowed.

## Return value

Returns `void` on success.

## Errors

A suppressed clear can still succeed. Do not infer terminal capabilities from success.
An operation that triggers native shutdown reports `errc::session_ended`.

## Example

`door` is an active `opendoors::door&`.

```cpp
door.clear_screen();
door.println("Main menu");
```

## See also

[`door::clear_line`](door-clear_line.md),
[`door::set_cursor`](door-set_cursor.md),
[`door::save_screen`](door-save_screen.md),
[`od_clr_scr`](../api/od_clr_scr.md),
[C++ exceptions](index.md#errors)
