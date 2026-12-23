# `Door::prompt` (Rust)

Read an active message.

## Synopsis

```rust
pub fn prompt(&mut self, prompt: Prompt) -> Result<Option<String>>
```

Related type · [`Prompt`](types.md#prompt)

## Description

Returns the current [prompt or template](services.md#messages-and-templates) in owned Rust text, including substitutions written with braces. Suppressed messages give `None`.

## Errors

An inactive session returns `Error::SessionEnded`. Calendar indices outside the documented range are invalid.

## Example

```rust
let text = door.prompt(opendoors::Prompt::InactivityWarning)?;
```

## See also

[`Door::set_prompt`](Door-set_prompt.md),
[`Door::suppress_prompt`](Door-suppress_prompt.md)
