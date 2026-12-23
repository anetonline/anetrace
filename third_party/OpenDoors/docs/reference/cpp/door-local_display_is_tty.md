# `door::local_display_is_tty` (C++20)

Test whether the operator display uses a Unix terminal.

## Synopsis

```cpp
bool local_display_is_tty() const;
```

## Description

The query leaves the display and terminal settings unchanged. It includes an
output-only operator TTY for a socket call. A TTY carrying the caller’s standard
streams does not count as an operator display.

## Return value

`true` for an active Unix operator TTY. Graphical, disabled, unavailable and Windows
displays return `false`.

## Errors

Using the door after shutdown reports `errc::session_ended`.

## Example

Use `opendoors` names with an active `door& d`.

```cpp
if (d.local_display_is_tty())
    d.println("Local text display active.");
```

## See also

[`door::terminal`](door-terminal.md),
[`door::open_bitmap`](door-open_bitmap.md),
[`od_local_display_is_tty`](../api/od_local_display_is_tty.md),
[C++ exceptions](index.md#errors)
