# `door::restore_local_screen` (C++20)

Restore a legacy local snapshot.

## Synopsis

```cpp
void restore_local_screen(const local_screen& saved);
```

## Description

Use a `local_screen` returned by `save_local_screen`. The current window must span
80 columns. A shorter window keeps the final rows of the snapshot and adjusts
the cursor upward. In ANSI, AVATAR and RIP modes V6 restores cells, cursor and
attribute. Plain ASCII reconstructs text up to the saved cursor and leaves the
attribute unchanged. In a remote session the caller can see the restored content.
The snapshot remains available for reuse.

## Return value

Returns `void` on success.

## Errors

An incompatible window or a native restoration failure throws `opendoors::error`.

## Example

Use `opendoors` names with an active `door& d`.

```cpp
auto saved = d.save_local_screen();
d.clear_screen();
d.restore_local_screen(saved);
```

## See also

[`door::save_local_screen`](door-save_local_screen.md),
[`door::restore_screen`](door-restore_screen.md),
[`od_restore_screen`](../api/od_restore_screen.md),
[C++ exceptions](index.md#errors)
