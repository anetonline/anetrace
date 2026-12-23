# `DoorBuilder::prompt` (Rust)

Customize a prompt or standard log message.

## Synopsis

```rust
pub fn prompt(mut self, prompt: Prompt, text: impl Into<String>) -> Self
```

Related type · [`Prompt`](types.md#prompt)

## Description

Set [messages and templates](services.md#messages-and-templates) before the activity log opens. Repeated settings use the last value. Validation runs before the initialization claim.

## Errors

Invalid indices, templates, NUL bytes, excessive lengths and encoding failures are reported by `init`.

## Example

```rust
use opendoors::{Door, LogMessage, Prompt};
let builder = Door::builder()
    .prompt(Prompt::Log(LogMessage::Entry), "Welcome {name}")
    .prompt(Prompt::TimeWarning, "{minutes} minutes remain.\r\n");
```

## See also

[`Door::prompt`](Door-prompt.md),
[`Door::set_prompt`](Door-set_prompt.md)
