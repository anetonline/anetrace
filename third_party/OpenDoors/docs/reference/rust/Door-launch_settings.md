# `Door::launch_settings` (Rust)

Inspect effective launch settings.

## Synopsis

```rust
pub fn launch_settings(&mut self) -> Result<LaunchSettings>
```

Related type · [`LaunchSettings`](types.md#launchsettings)

## Description

`LaunchSettings` reports the drop-file search path, configured log path, optional time cap, local override and silent mode after native startup. The search path can be empty when a launcher provided the caller record.

## Errors

Reports a closed session or a non-ASCII Windows narrow path.

## Example

```rust
let settings = door.launch_settings()?;
```

## See also

[`Door::drop_file_info`](Door-drop_file_info.md),
[`Door::program_info`](Door-program_info.md),
[`DoorBuilder::max_time`](DoorBuilder-max_time.md)
