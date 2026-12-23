# `DoorBuilder::on_native_option` (Rust)

Handle application options with values.

## Synopsis

```rust
pub fn on_native_option(mut self, handler: impl Fn(&str, &str) + 'static) -> Self
```

## Description

V6 joins following words with spaces until the next option or its buffer limit. The handler receives the original keyword including its prefix and the value decoded as CP437. Standalone flags should first be consumed by `on_native_flag`.

## Errors

A missing final value can cause V6 to exit. A returning parse reports contained panics as `CallbackPanicked`.

## Example

```rust
let builder = Door::builder().on_native_option(|key, value| {
    if key == "-theme" { println!("Theme {value}"); }
});
```

## See also

[`DoorBuilder::on_native_flag`](DoorBuilder-on_native_flag.md),
[`DoorBuilder::native_args`](DoorBuilder-native_args.md)
