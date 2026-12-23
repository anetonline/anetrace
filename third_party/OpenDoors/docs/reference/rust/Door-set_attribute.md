# `Door::set_attribute` (Rust)

Set the complete IBM-PC display attribute byte.

## Synopsis

```rust
pub fn set_attribute(&mut self, attribute: u8) -> Result<()>
```

## Description

Bits 0–2 select the foreground, bit 3 adds intensity, bits 4–6 select the background
and bit 7 requests blink or bright background. For example, `0x1e` selects yellow on
blue. The setting affects subsequent output. Existing cells retain their attributes.
Use a saved cell’s attribute to match text already on screen.

## Return value

Returns `Ok(())` on success.

## Errors

A terminal without suitable support reports `Error::NoAnsi`. Supply a byte. The native
leave-unchanged sentinel is outside that range.

## Example

`door` is a `&mut Door` in a function returning `opendoors::Result<()>`.

```rust
door.set_attribute(0x1e)?;
door.println("Notice")?;
```

## See also

[`Door::set_color`](Door-set_color.md),
[`Door::cell`](Door-cell.md),
[`od_set_attrib`](../api/od_set_attrib.md),
[Rust errors](index.md#errors)
