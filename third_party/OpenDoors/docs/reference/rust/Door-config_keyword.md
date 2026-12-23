# `Door::config_keyword` (Rust)

Read a configuration keyword.

## Synopsis

```rust
pub fn config_keyword(&mut self, key: ConfigKeyword) -> Result<String>
```

Related type · [`ConfigKeyword`](types.md#configkeyword)

## Description

The returned string includes any customization. V6 uppercases the table when it opens a configuration file.

## Errors

Returns `Error::SessionEnded` after shutdown.

## Example

```rust
let word = door.config_keyword(ConfigKeyword::SystemName)?;
```

## See also

[`DoorBuilder::config_keyword`](DoorBuilder-config_keyword.md),
[`Door::custom_line`](Door-custom_line.md)
