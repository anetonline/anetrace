# `PersonalityContext::read_cells` (Rust)

Read local character and attribute pairs.

## Synopsis

```rust
pub fn read_cells(&self, rect: Rect) -> Result<Vec<Cell>>
```

Related types · [`Cell`](types.md#cell) · [`PersonalityContext`](types.md#personalitycontext) · [`Rect`](types.md#rect)

## Description

The inclusive zero-based rectangle selects cells in left-to-right row order. Each returned `Cell` contains a CP437-decoded character and IBM attribute.

## Errors

Requires static or bundled Windows console linkage. Otherwise returns `Error::Unsupported`. Only display and update callbacks have a drawing surface. Empty, reversed or out-of-screen rectangles are invalid.

## Example

```rust
let saved = panel.read_cells(opendoors::Rect::new(0, 23, 79, 24))?;
```

## See also

[`PersonalityContext::write_cells`](PersonalityContext-write_cells.md)
