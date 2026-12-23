# `DoorBuilder::custom_line` (Rust)

Rename a custom drop-file field.

## Synopsis

```rust
pub fn custom_line(mut self, line: CustomLine, word: impl Into<String>) -> Self
```

Related type · [`CustomLine`](types.md#customline)

## Description

`CustomLine::ALL` covers the 25 [custom mapping names](../control/customization.md#od_cfg_lines). This changes the value recognized by `CustomFileLine` in the configuration file. The file still determines the order of the records. Empty restores the native name.

## Errors

Initialization validates the spelling as for `config_keyword`.

## Example

```rust
let builder = Door::builder()
    .config_file(ConfigFile::Default)
    .custom_line(CustomLine::UserName, "Caller");
```

## See also

[`CustomLine::default_name`](CustomLine-default_name.md),

[`DoorBuilder::config_keyword`](DoorBuilder-config_keyword.md),
[`DoorBuilder::config_file`](DoorBuilder-config_file.md),
[`Door::custom_line`](Door-custom_line.md)
