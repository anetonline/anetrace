# `DoorBuilder::config_file` (Rust)

Enable native configuration processing.

## Synopsis

```rust
pub fn config_file(mut self, file: ConfigFile) -> Self
```

Related type · [`ConfigFile`](types.md#configfile)

## Description

Defaults to disabled until called. `ConfigFile::Default` reads an optional `door.cfg`. `ConfigFile::Required(path)` tries the specified file and then its basename. Use trusted input. The component runs during initialization and can change working directories, connection settings and the drop-file format. See the [configuration guide](../../guides/configuration.md).

## Errors

Empty paths, NUL, paths over 65535 bytes and non-ASCII Windows paths fail validation. V6 terminates the process if a required file cannot be opened.

## Example

```rust
let builder = Door::builder().config_file(ConfigFile::Default);
```

## See also

[`DoorBuilder::on_config_line`](DoorBuilder-on_config_line.md),
[`DoorBuilder::config_keyword`](DoorBuilder-config_keyword.md),
[`DoorBuilder::custom_line`](DoorBuilder-custom_line.md),
[`Door::config_file`](Door-config_file.md)
