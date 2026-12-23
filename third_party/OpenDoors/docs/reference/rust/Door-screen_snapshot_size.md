# `Door::screen_snapshot_size` (Rust)

Query the storage needed for a complete session snapshot.

## Synopsis

```rust
pub fn screen_snapshot_size(&mut self) -> Result<usize>
```

## Description

The result is the native buffer size in bytes at the current dimensions.
Use it to estimate storage before capturing several screens. It excludes
the Rust owner and any allocator overhead. `save_screen` queries the size
again and allocates the buffer itself.

## Errors

An unavailable screen or unrepresentable size can report `Error::Native`.

## Example

`door` is a `&mut Door` in a function returning `opendoors::Result<()>`.

```rust
let budget = 128 * 1024;
let preview = if door.screen_snapshot_size()? <= budget {
    Some(door.save_screen()?)
} else {
    None
};
```

## See also

[`Door::save_screen`](Door-save_screen.md),
[`Door::restore_screen`](Door-restore_screen.md),
[`od_save_screen_size`](../api/od_save_screen_size.md),
[Rust errors](index.md#errors)
