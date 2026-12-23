# `Door::suppress_prompt` (Rust)

Turn off an optional message.

## Synopsis

```rust
pub fn suppress_prompt(&mut self, prompt: Prompt) -> Result<()>
```

Related type · [`Prompt`](types.md#prompt)

## Description

Choose `BeforeChat`, `AfterChat`, `BeforeShell`, `AfterShell` or `HangingUp`. Restore a saved string with `set_prompt`.

## Errors

An inactive session returns `Error::SessionEnded`. A mandatory message gives `Error::InvalidParameter`.

## Example

```rust
door.suppress_prompt(opendoors::Prompt::BeforeChat)?;
```

## See also

[`Door::prompt`](Door-prompt.md),
[`Door::set_prompt`](Door-set_prompt.md)
