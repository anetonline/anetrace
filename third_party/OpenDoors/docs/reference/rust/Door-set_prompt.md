# `Door::set_prompt` (Rust)

Replace a message for the rest of this session.

## Synopsis

```rust
pub fn set_prompt(&mut self, prompt: Prompt, text: &str) -> Result<()>
```

Related type · [`Prompt`](types.md#prompt)

## Description

Rust owns the encoded message until replacement or shutdown. Follow the [template rules](services.md#messages-and-templates) for the selected prompt. Changing the inactivity interval preserves your custom warning.

## Errors

An inactive session returns `Error::SessionEnded`. Invalid templates, sizes, indices, NUL and encoding errors leave the previous message unchanged.

## Example

```rust
door.set_prompt(opendoors::Prompt::Continue, "More? [Y/n/=]")?;
```

## See also

[`DoorBuilder::prompt`](DoorBuilder-prompt.md),
[`Door::suppress_prompt`](Door-suppress_prompt.md),
[`Door::set_page_keys`](Door-set_page_keys.md)
