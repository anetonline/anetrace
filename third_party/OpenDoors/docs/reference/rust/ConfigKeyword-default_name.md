# `ConfigKeyword::default_name` (Rust)

Look up the original spelling of a configuration keyword.

## Synopsis

```rust
pub const fn default_name(self) -> &'static str
```

Related type · [`ConfigKeyword`](types.md#configkeyword)

## Description

The spelling comes from the built-in vocabulary. It preserves capitalization
and stays the same after a [builder override](DoorBuilder-config_keyword.md).
Iterate [`ConfigKeyword::ALL`](types.md#configkeyword) for all 49 entries
in native order. To read a running session's effective spelling, call
[`Door::config_keyword`](Door-config_keyword.md).

## Return value

A borrowed string with static lifetime. No session is required.

## Example

```rust
use opendoors::ConfigKeyword;

assert_eq!(ConfigKeyword::ChatUserColor.default_name(), "ChatUserColour");
```
