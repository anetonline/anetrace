# `DoorBuilder::config_keyword` (Rust)

Rename a built-in configuration keyword.

## Synopsis

```rust
pub fn config_keyword(mut self, key: ConfigKeyword, word: impl Into<String>) -> Self
```

Related type · [`ConfigKeyword`](types.md#configkeyword)

## Description

`ConfigKeyword::ALL` lists all 49 entries in [native order](../control/customization.md#od_cfg_text). Each has a `default_name()`. An empty string restores its default. Choose unambiguous names because V6 processes every match.

## Errors

Initialization rejects a name over 32 CP437 bytes or containing NUL, spaces, tabs, newlines or comment delimiters.

## Example

```rust
let builder = Door::builder()
    .config_file(ConfigFile::Default)
    .config_keyword(ConfigKeyword::SystemName, "Board");
```

## See also

[`ConfigKeyword::default_name`](ConfigKeyword-default_name.md),

[`DoorBuilder::config_file`](DoorBuilder-config_file.md),
[`DoorBuilder::custom_line`](DoorBuilder-custom_line.md),
[`Door::config_keyword`](Door-config_keyword.md)
