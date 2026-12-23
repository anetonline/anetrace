# `PersonalityContext::write_bytes` (Rust)

Write counted local console bytes.

## Synopsis

```rust
pub fn write_bytes(&mut self, bytes: &[u8]) -> Result<()>
```

Related type · [`PersonalityContext`](types.md#personalitycontext)

## Description

Pass one CP437 byte or an entire buffer including embedded zeros. Native controls such as bell and tab retain their effects.

## Errors

Requires static or bundled Windows console linkage. Otherwise returns `Error::Unsupported`. Only display and update callbacks have a drawing surface. Length must fit a C `int`.

## Example

```rust
panel.write_bytes(b"A\0B")?;
```

## See also

[`PersonalityContext::print`](PersonalityContext-print.md),
[`PersonalityContext::write_cells`](PersonalityContext-write_cells.md)
