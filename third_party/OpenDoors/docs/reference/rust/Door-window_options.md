# `Door::window_options` (Rust)

Inspect Windows frame options.

## Synopsis

```rust
pub fn window_options(&mut self) -> Result<WindowOptions>
```

Related type · [`WindowOptions`](types.md#windowoptions)

## Description

Returns the icon choice and effective show command. A zero command maps to `Default` and `SW_SHOWMINIMIZED` maps to `Minimized`. The console build stores the settings without showing a frame.

## Errors

Reports `Unsupported` on Unix and `SessionEnded` after Windows shutdown.

## Example

```rust
let options = door.window_options()?;
```

## See also

[`DoorBuilder::window`](DoorBuilder-window.md),
[`Door::program_info`](Door-program_info.md)
