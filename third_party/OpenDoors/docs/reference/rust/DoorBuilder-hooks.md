# `DoorBuilder::hooks` (Rust)

Select individual synchronous callbacks.

## Synopsis

```rust
pub fn hooks(self, hooks: Hooks) -> Self
```

Related type · [`Hooks`](types.md#hooks)

## Description

Use `..Hooks::default()` to leave unneeded callbacks unset. Each handler owns
its captures and implements `Fn + 'static`. Only Windows frame callbacks
(`help` and `configure`) also require `Send + Sync`. The session releases
them after shutdown. Returning `ChatDecision::Cancel` skips the chat loop
and still runs cleanup. A panicking before-chat handler also cancels.

| Field | When it runs |
| --- | --- |
| `kernel` | Near the start of each nonrecursive kernel pass. |
| `before_chat`, `after_chat` | Decide whether to enter chat, then observe cleanup. |
| `before_shell`, `after_shell` | Around an operator shell on supporting consoles. |
| `before_exit` | During shutdown, including automatic exit. |
| `local_input` | Receive an `OperatorKey` before normal local queue delivery. |
| `time_message` | Receive the full formatted CP437 message decoded as `&str`. This replaces default display. |
| `configure`, `help` | Keep the corresponding Windows menu commands. These run on the frame thread. |
| `missing_file` | Select `MissingFile::Local`, `Custom(CustomLogin)` or `Continue` after ordinary drop-file discovery fails. |

A custom login supplies name (1–35 CP437 bytes), location (0–25 bytes),
security, whole minutes (1–1440), graphics and baud. Zero baud selects
local operation. V6 does not rewrite a custom file. Continuing with
insufficient startup data can terminate the process. The explicit BBSDEV
launcher path has its own fatal error handling.

Return promptly. Send work through an application channel and perform
any door operations after returning to Rust. The notification queue
can run alongside these handlers.

## Errors

Registration is infallible. Initialization reports invalid custom data and callback failures. Later failures are available from `check_callbacks` or explicit shutdown.

## Example

```rust
let builder = opendoors::Door::builder().hooks(opendoors::Hooks {
    before_chat: Some(Box::new(|| opendoors::ChatDecision::Cancel)),
    ..Default::default()
});
```

## See also

[`Door::check_callbacks`](Door-check_callbacks.md),
[`DoorBuilder::notifications`](DoorBuilder-notifications.md),
[`Door::bind_key`](Door-bind_key.md)
