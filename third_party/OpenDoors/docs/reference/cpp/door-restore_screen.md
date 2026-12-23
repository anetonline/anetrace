# `door::restore_screen` (C++20)

Redraw a previously captured session screen.

## Synopsis

```cpp
void restore_screen(const screen_snapshot& saved);
```

## Description

Supply an unchanged snapshot from the same session. Current rows, columns and storage
size must match. After restoring cells the library restores the saved window, cursor,
attribute and scrolling flag. Plain remote terminals receive a best-effort text
rendering. If the terminal has resized, redraw the application from its data instead.

## Return value

Returns `void` on success.

## Errors

Incompatible dimensions or size report `errc::invalid_argument`. The owner must be the
original door. A failure during output can leave a partially updated terminal.

## Example

`door` is an active `opendoors::door&`.

```cpp
auto saved = door.save_screen();
door.clear_screen();
door.restore_screen(saved);
```

## See also

[`door::save_screen`](door-save_screen.md),
[`door::clear_screen`](door-clear_screen.md),
[`od_restore_screen_ex`](../api/od_restore_screen_ex.md),
[C++ exceptions](index.md#errors)
