# `CustomLine::default_name` (Rust)

Look up the original spelling of a custom drop-file field.

## Synopsis

```rust
pub const fn default_name(self) -> &'static str
```

Related type · [`CustomLine`](types.md#customline)

## Description

The spelling comes from the built-in vocabulary. It preserves capitalization
and stays the same after a [builder override](DoorBuilder-custom_line.md).
Iterate [`CustomLine::ALL`](types.md#customline) for all 25 entries
in native order. To read a running session's effective spelling, call
[`Door::custom_line`](Door-custom_line.md).

## Return value

A borrowed string with static lifetime. No session is required.

## Example

```rust
use opendoors::CustomLine;

assert_eq!(CustomLine::ModemBps.default_name(), "ModemBPS");
```
