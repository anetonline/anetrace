# `Door::attribute` (Rust)

Read the current logical text attribute.

## Synopsis

```rust
pub fn attribute(&mut self) -> Result<Option<u8>>
```

## Description

V6 can begin without a known remote attribute, represented by `None`. A known value is an IBM-PC attribute byte. To restore it call `set_attribute` so both the display and V6 state change together.

## Errors

Returns `Error::SessionEnded` after native shutdown.

## Example

`door` is a `&mut Door` in a function returning `opendoors::Result<()>`.

```rust
let saved = door.attribute()?;
door.set_attribute(0x1e)?;
door.print("Notice")?;
if let Some(attribute) = saved { door.set_attribute(attribute)?; }
```

## See also

[`Door::set_attribute`](Door-set_attribute.md),
[`Door::parse_color`](Door-parse_color.md),
[`od_set_attrib`](../api/od_set_attrib.md),
[Rust errors](index.md#errors)
