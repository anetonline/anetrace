# `Door::edit_system` (Rust)

Change BBS details, traffic counters or the next event.

## Synopsis

```rust
pub fn edit_system(&mut self, edit: impl FnOnce(&mut SystemInfo)) -> Result<()>
```

Related type · [`SystemInfo`](types.md#systeminfo)

## Description

The closure receives a fresh [system snapshot](Door-system.md). Edits are validated together and applied in memory. Shutdown writes back the subset supported by the active BBS. The session node is fixed at startup. Hourly traffic starts at midnight and daily traffic starts on Sunday. Event day bits run from Sunday in bit zero through Saturday in bit six. Bit seven means every day.

## Errors

Changing the node or supplying oversized fields, NULs or line breaks returns `Error::InvalidParameter`. Strict encoding can return `Error::Encoding`. An ended session returns `Error::SessionEnded`.

## Example

`door` is a `&mut Door` in a function returning `opendoors::Result<()>`.

```rust
door.edit_system(|bbs| {
    bbs.event_status = opendoors::EventStatus::Enabled;
    bbs.event_days = 0x80;
    bbs.event_start_time = "23:30".into();
})?;
```

## See also

[`Door::system`](Door-system.md),
[`Door::drop_file_info`](Door-drop_file_info.md),
[`Door::edit_user`](Door-edit_user.md),
[`od_exit`](../api/od_exit.md),
[Rust errors](index.md#errors)
