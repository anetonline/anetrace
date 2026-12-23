# `PersonalityContext::user_age` (Rust)

Get the native age estimate.

## Synopsis

```rust
pub fn user_age(&self) -> Result<Option<i32>>
```

Related type · [`PersonalityContext`](types.md#personalitycontext)

## Description

V6 uses the local calendar, the caller's birthday and its two-digit year rule for RemoteAccess 2 and Wildcat DOOR.SYS. Missing or unrecognized dates give `None`.

## Errors

Requires static or bundled Windows console linkage. Otherwise returns `Error::Unsupported`.

## Example

```rust
let years = panel.user_age()?;
```

## See also

[`PersonalityContext::status_text`](PersonalityContext-status_text.md)
