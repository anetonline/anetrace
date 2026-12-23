# `DoorBuilder::native_byte_args` (Rust)

Pass pre-encoded console arguments.

## Synopsis

```rust
pub fn native_byte_args(mut self, args: impl IntoIterator<Item = impl AsRef<[u8]>>) -> Self
```

## Description

Like `native_args`, this takes arguments after the executable name. It preserves narrow byte strings on both Windows and Unix. Use the encoding expected by the native library for each argument.

## Errors

Embedded NUL fails validation. Native parsing may terminate the process as described by `native_args`.

## Example

```rust
let builder = Door::builder().native_byte_args([b"-LOCAL"]);
```

## See also

[`DoorBuilder::native_args`](DoorBuilder-native_args.md),
[`DoorBuilder::win_main_args`](DoorBuilder-win_main_args.md)
