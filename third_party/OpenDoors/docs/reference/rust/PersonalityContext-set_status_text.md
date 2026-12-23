# `PersonalityContext::set_status_text` (Rust)

Replace the shared scratch text.

## Synopsis

```rust
pub fn set_status_text(&mut self, text: &str) -> Result<()>
```

Related type · [`PersonalityContext`](types.md#personalitycontext)

## Description

Encode the text as CP437 and terminate it before storing it in the 80-byte area. Use `print` to display it.

## Errors

Requires static or bundled Windows console linkage. Otherwise returns `Error::Unsupported`. Rejects NUL, unrepresentable characters and more than 79 encoded bytes.

## Example

```rust
panel.set_status_text("Waiting")?;
```

## See also

[`PersonalityContext::status_text`](PersonalityContext-status_text.md),
[`PersonalityContext::print`](PersonalityContext-print.md)
