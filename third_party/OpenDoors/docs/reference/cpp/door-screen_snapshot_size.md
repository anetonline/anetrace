# `door::screen_snapshot_size` (C++20)

Query the buffer size for a full screen snapshot.

## Synopsis

```cpp
std::size_t screen_snapshot_size() const;
```

## Description

Use this to estimate the storage needed by `save_screen` at the current dimensions.
The query does not capture cells. Recheck after a resize. A fixed local snapshot has
a separate representation.

## Return value

The number of bytes in the native extended snapshot, including its metadata.

## Errors

A native size failure throws `opendoors::error`. Using the door after shutdown
reports `errc::session_ended`.

## Example

Use `opendoors` names with an active `door& d`.

```cpp
if (d.screen_snapshot_size() <= 65536) {
    auto saved = d.save_screen();
    d.clear_screen();
    d.restore_screen(saved);
}
```

## See also

[`door::save_screen`](door-save_screen.md),
[`door::save_local_screen`](door-save_local_screen.md),
[`od_save_screen_size`](../api/od_save_screen_size.md),
[C++ exceptions](index.md#errors)
