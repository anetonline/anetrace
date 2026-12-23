# `Door::config_file` (Rust)

Read the selected configuration filename.

## Synopsis

```rust
pub fn config_file(&mut self) -> Result<Option<PathBuf>>
```

## Description

`None` means processing was disabled. The selected name can refer to an absent optional file or to a required path for which the basename fallback succeeded.

## Errors

Reports a closed session or an unsupported Windows narrow path.

## Example

```rust
let selected = door.config_file()?;
```

## See also

[`DoorBuilder::config_file`](DoorBuilder-config_file.md),
[`Door::config_keyword`](Door-config_keyword.md)
