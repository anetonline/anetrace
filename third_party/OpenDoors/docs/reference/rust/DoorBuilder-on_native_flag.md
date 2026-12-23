# `DoorBuilder::on_native_flag` (Rust)

Recognize standalone native options.

## Synopsis

```rust
pub fn on_native_flag(mut self, handler: impl Fn(&str) -> bool + 'static) -> Self
```

## Description

The owner-thread handler sees each unrecognized option with its original prefix and case. Return true to consume it. Return false to pass it to the value handler if installed. Text is decoded as CP437.

## Errors

Panics are contained. A returning parse reports `CallbackPanicked`.

## Example

```rust
let builder = Door::builder().on_native_flag(|key| key == "-debug");
```

## See also

[`DoorBuilder::on_native_option`](DoorBuilder-on_native_option.md),
[`DoorBuilder::native_args`](DoorBuilder-native_args.md)
