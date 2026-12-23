# `DoorBuilder::on_native_help` (Rust)

Supply a native help callback.

## Synopsis

```rust
pub fn on_native_help(mut self, handler: impl Fn() + 'static) -> Self
```

## Description

On `-?`, `-H` or `-HELP`, V6 calls this handler in place of text help. The native process exits with status zero after the handler returns.

## Errors

A panic is contained at the callback boundary. Native help exits before the application can recover it. Use portable parsing to handle help as a result.

## Example

```rust
let builder = Door::builder().on_native_help(|| println!("Options for this game"));
```

## See also

[`DoorBuilder::native_help`](DoorBuilder-native_help.md),
[`DoorBuilder::native_args`](DoorBuilder-native_args.md),
[`DoorBuilder::args`](DoorBuilder-args.md)
