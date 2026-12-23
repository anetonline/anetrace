# `PersonalityContext::print` (Rust)

Format and display local console text.

## Synopsis

```rust
pub fn print(&mut self, value: impl fmt::Display) -> Result<()>
```

Related type · [`PersonalityContext`](types.md#personalitycontext)

## Description

Use Rust formatting for numbers and substitutions. Percent signs are literal. Strict CP437 encoding runs before output.

## Errors

Requires static or bundled Windows console linkage. Otherwise returns `Error::Unsupported`. Only display and update callbacks have a drawing surface. Unrepresentable characters produce `Error::Encoding`.

## Example

```rust
panel.print(format_args!("Load {}%", 75))?;
```

## See also

[`PersonalityContext::write_bytes`](PersonalityContext-write_bytes.md),
[`PersonalityContext::set_cursor`](PersonalityContext-set_cursor.md)
