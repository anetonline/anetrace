# `Door::system` (Rust)

Read the BBS identity and current node.

## Synopsis

```rust
pub fn system(&mut self) -> Result<SystemInfo>
```

Related type · [`SystemInfo`](types.md#systeminfo)

## Description

The snapshot contains the BBS name, operator name and actual node selected at startup.
The launcher can override the configured default. Use the live node for per-node
paths. Keep the reservation registry path common to cooperating nodes. BBSDEV names
use UTF-8 even when the terminal uses CP437.

## Fields

Use [`Door::edit_system`](Door-edit_system.md) to apply changes. Editing a
snapshot by itself has no effect on the session. Availability and writeback
depend on the [selected file](Door-drop_file_info.md). The last column links
to the BBS-specific behavior. Text limits are in encoded bytes per string.

The node number is read-only. The remaining fields include the BBS identity,
traffic statistics and next scheduled event. `EventStatus` distinguishes
`Enabled`, `Disabled`, `Deleted` and `Other(byte)`.

| Field | Type | Meaning | Native record |
| --- | --- | --- | --- |
| `name` | `String` | BBS name supplied by the host. Up to 39 bytes. | [`system_name`](../control/caller.md#system_name) |
| `sysop` | `String` | Name of the system operator. Up to 39 bytes. | [`sysop_name`](../control/caller.md#sysop_name) |
| `calls` | `i32` | System-wide call count from EXITINFO. | [`system_calls`](../control/caller.md#system_calls) |
| `last_caller` | `String` | Previous caller’s name. Up to 35 bytes. | [`system_last_caller`](../control/caller.md#system_last_caller) |
| `start_date` | `String` | Starting date of the BBS traffic log. Up to 8 bytes. | [`timelog_start_date`](../control/caller.md#timelog_start_date) |
| `busy_per_hour` | `[i16; 24]` | Hourly traffic counters indexed by hour 0 through 23. | [`timelog_busyperhour`](../control/caller.md#timelog_busyperhour) |
| `busy_per_day` | `[i16; 7]` | Daily traffic counters indexed from Sunday through Saturday. | [`timelog_busyperday`](../control/caller.md#timelog_busyperday) |
| [`sysop_next`](../control/runtime.md#sysop_next) | `bool` | True requests that the BBS reserve the next session for the sysop. | [`sysop_next`](../control/runtime.md#sysop_next) |
| `last_handle` | `String` | Previous caller’s alias in RemoteAccess 2.x. Up to 35 bytes. | [`system_last_handle`](../control/caller.md#system_last_handle) |
| [`event_status`](../control/caller.md#event_status) | `EventStatus` | State of the next BBS event. | [`event_status`](../control/caller.md#event_status) |
| `event_start_time` | `String` | Scheduled event time, normally HH:MM. Up to 5 bytes. | [`event_starttime`](../control/caller.md#event_starttime) |
| `event_error_level` | `u8` | BBS error level associated with this event. | [`event_errorlevel`](../control/caller.md#event_errorlevel) |
| [`event_days`](../control/caller.md#event_days) | `u8` | Sunday through Saturday in bits 0–6. Bit 7 means every day. | [`event_days`](../control/caller.md#event_days) |
| [`event_force`](../control/caller.md#event_force) | `bool` | True for a forced event. | [`event_force`](../control/caller.md#event_force) |
| [`event_last_run`](../control/caller.md#event_last_run) | `String` | Date when the BBS event last ran. Up to 8 bytes. | [`event_last_run`](../control/caller.md#event_last_run) |

## Return value

`Ok(SystemInfo)` with `name`, `sysop` and `node`.

## Errors

Malformed UTF-8 in a BBSDEV field reports `Error::Encoding` under strict conversion.
Replacement mode substitutes U+FFFD. Borrow the active door on the opening thread. It
cannot cross threads.

## Example

`door` is a `&mut Door` in a function returning `opendoors::Result<()>`.

```rust
let bbs = door.system()?;
door.println(format_args!("{} - node {}", bbs.name, bbs.node))?;
```

## See also

[`Door::user`](Door-user.md),
[`DoorBuilder::node`](DoorBuilder-node.md),
[Rust errors](index.md#errors)
