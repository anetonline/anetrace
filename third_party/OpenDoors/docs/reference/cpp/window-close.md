# `window::close` (C++20)

Remove a temporary window and restore the background.

## Synopsis

```cpp
void close();
```

## Description

Close the most recently opened overlapping window first. After shutdown,
`close` releases the saved cells without touching the screen. Repeated calls
are harmless. The destructor attempts the same cleanup and suppresses exceptions.

## Return value

Returns `void` on success.

## Errors

During an active session, a native removal failure throws `opendoors::error`. The binding relinquishes the
handle when removal starts, even if restoration fails.

## Example

Use `opendoors` names with an active `door& d`.

```cpp
auto message = d.open_window({8, 4, 34, 9}, "Ready");
d.read_key();
message.close();
```

## See also

[`door::open_window`](door-open_window.md),
[`door::restore_screen`](door-restore_screen.md),
[`od_window_remove`](../api/od_window_remove.md),
[C++ exceptions](index.md#errors)
