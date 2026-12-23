# `PersonalityContext::set_cursor` (Rust)

Move the local console cursor.

## Synopsis

```rust
pub fn set_cursor(&mut self, row: u16, column: u16) -> Result<()>
```

Related type · [`PersonalityContext`](types.md#personalitycontext)

## Description

Supply a zero-based row and column. The callback sees the full screen including status rows.

## Errors

Requires static or bundled Windows console linkage. Otherwise returns `Error::Unsupported`. Only display and update callbacks have a drawing surface. Rows above 24 or columns above 79 are invalid.

## Example

```rust
panel.set_cursor(23, 0)?;
```

## See also

[`PersonalityContext::set_attribute`](PersonalityContext-set_attribute.md),
[`PersonalityContext::print`](PersonalityContext-print.md)
