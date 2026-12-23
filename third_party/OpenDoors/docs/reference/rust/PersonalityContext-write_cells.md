# `PersonalityContext::write_cells` (Rust)

Restore local cells.

## Synopsis

```rust
pub fn write_cells(&mut self, rect: Rect, cells: &[Cell]) -> Result<()>
```

Related types · [`Cell`](types.md#cell) · [`PersonalityContext`](types.md#personalitycontext) · [`Rect`](types.md#rect)

## Description

Supply one `Cell` per position of the inclusive zero-based rectangle in row-major order. All characters are checked before drawing.

## Errors

Requires static or bundled Windows console linkage. Otherwise returns `Error::Unsupported`. Only display and update callbacks have a drawing surface. Rejects invalid rectangles, mismatched lengths and unrepresentable CP437 characters.

## Example

```rust
let area = opendoors::Rect::new(0, 23, 79, 24);
let saved = panel.read_cells(area)?;
panel.write_cells(area, &saved)?;
```

## See also

[`PersonalityContext::read_cells`](PersonalityContext-read_cells.md)
