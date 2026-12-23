# `DoorBuilder::graphics` (Rust)

Set startup graphics defaults.

## Synopsis

```rust
pub fn graphics(self, mode: Graphics) -> Self
```

Related type · [`Graphics`](types.md#graphics)

## Description

The three flags apply together to sessions without a drop file. A file can set its own terminal capabilities. V6 clears AVATAR and RIP during initialization, so the wrapper restores them for sessions without a file.

## Errors

This builder method is infallible. Initialization validates the settings before claiming the session.

## Example

```rust
let mode = opendoors::Graphics { ansi: true, avatar: false, rip: false };
let builder = opendoors::Door::builder().local().graphics(mode);
```

## See also

[`Door::terminal`](Door-terminal.md),
[`Door::set_ansi`](Door-set_ansi.md)
