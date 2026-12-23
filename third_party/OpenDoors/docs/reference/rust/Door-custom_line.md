# `Door::custom_line` (Rust)

Read a custom drop-file field name.

## Synopsis

```rust
pub fn custom_line(&mut self, line: CustomLine) -> Result<String>
```

Related type · [`CustomLine`](types.md#customline)

## Description

Returns the effective spelling after native initialization and any uppercasing by the configuration component.

## Errors

Returns `Error::SessionEnded` after shutdown.

## Example

```rust
let field = door.custom_line(CustomLine::UserName)?;
```

## See also

[`DoorBuilder::custom_line`](DoorBuilder-custom_line.md),
[`Door::config_keyword`](Door-config_keyword.md)
