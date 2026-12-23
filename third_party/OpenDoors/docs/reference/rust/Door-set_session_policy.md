# `Door::set_session_policy` (Rust)

Replace the live policy after checking the complete value.

## Synopsis

```rust
pub fn set_session_policy(&mut self, policy: SessionPolicy) -> Result<()>
```

Related type · [`SessionPolicy`](types.md#sessionpolicy)

## Description

Disabling `caller_keyboard` discards newly received remote keys. `inactivity_suspended` pauses enforcement separately from time expiry. Status settings depend on the local interface and `diagnostics` only affects diagnostic builds. Paging uses local minutes 0 through 1439. The end is exclusive. An earlier end crosses midnight, and equal values permit the entire day. `Never` and `Always` override the hours. The page beep is a whole number of seconds from 0 through 255. Set `page.status` to `None` to retain the current status display.

## Errors

Invalid hours and fractional or oversized durations leave the session untouched. An ended session reports `Error::SessionEnded`.

## Example

```rust
let mut options = door.session_policy()?;
options.page.policy = opendoors::PagePolicy::Never;
door.set_session_policy(options)?;
```

## See also

[`Door::session_policy`](Door-session_policy.md),
[`Door::page_sysop`](Door-page_sysop.md)
