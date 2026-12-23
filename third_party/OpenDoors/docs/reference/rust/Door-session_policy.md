# `Door::session_policy` (Rust)

Read live input, paging, screen and status behavior.

## Synopsis

```rust
pub fn session_policy(&mut self) -> Result<SessionPolicy>
```

Related type · [`SessionPolicy`](types.md#sessionpolicy)

## Description

Read the policy before changing individual values to preserve changes by the operator. The snapshot includes keyboard admission, idle suspension, clearing, RIP window choice, complete color and cell updates, status processing and diagnostics. Paging uses local minutes 0 through 1439. The end is exclusive. An earlier end crosses midnight, and equal values permit the entire day. `Never` and `Always` override the hours. The page beep is a whole number of seconds from 0 through 255. Set `page.status` to `None` to retain the current status display.

## Errors

An ended session reports `Error::SessionEnded`. Unknown native paging modes or status settings return `Error::InvalidParameter`.

## Example

```rust
let page = door.session_policy()?.page;
```

## See also

[`Door::set_session_policy`](Door-set_session_policy.md),
[`DoorBuilder::session_policy`](DoorBuilder-session_policy.md)
