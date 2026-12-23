# `PersonalityContext::status_text` (Rust)

Copy the current status scratch area.

## Synopsis

```rust
pub fn status_text(&self) -> Result<String>
```

Related type · [`PersonalityContext`](types.md#personalitycontext)

## Description

Returns owned CP437-decoded text up to the first NUL or the end of the shared 80-byte buffer. Other personalities can overwrite this area.

## Errors

Requires static or bundled Windows console linkage. Otherwise returns `Error::Unsupported`.

## Example

```rust
let text = panel.status_text()?;
```

## See also

[`PersonalityContext::set_status_text`](PersonalityContext-set_status_text.md)
