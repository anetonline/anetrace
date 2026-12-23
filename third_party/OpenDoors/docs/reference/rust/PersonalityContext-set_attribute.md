# `PersonalityContext::set_attribute` (Rust)

Set the local text attribute.

## Synopsis

```rust
pub fn set_attribute(&mut self, attribute: u8) -> Result<()>
```

Related type · [`PersonalityContext`](types.md#personalitycontext)

## Description

The byte holds the IBM foreground, background and intensity or blink bits.

## Errors

Requires static or bundled Windows console linkage. Otherwise returns `Error::Unsupported`. Only display and update callbacks have a drawing surface.

## Example

```rust
panel.set_attribute(0x1f)?;
```

## See also

[`PersonalityContext::set_cursor`](PersonalityContext-set_cursor.md),
[`PersonalityContext::print`](PersonalityContext-print.md)
