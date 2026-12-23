# `DoorBuilder::window` (Rust)

Set Windows frame startup options.

## Synopsis

```rust
pub fn window(mut self, options: WindowOptions) -> Self
```

Related type · [`WindowOptions`](types.md#windowoptions)

## Description

`WindowShow` selects the default, minimized state, or the show command passed to WinMain. `WindowIcon` selects a shared system icon or a numeric or named icon resource in the executable. Windows owns these icons. A console session stores the options without creating a GUI.

## Errors

Initialization reports `Unsupported` on Unix. It rejects an empty or NUL-containing resource name and resource ID zero. Failed icon loads return an I/O error.

## Example

```rust
let builder = Door::builder().window(WindowOptions {
    show: WindowShow::Minimized,
    icon: Some(WindowIcon::Information),
});
```

## See also

[`Door::window_options`](Door-window_options.md),
[`DoorBuilder::program`](DoorBuilder-program.md)
