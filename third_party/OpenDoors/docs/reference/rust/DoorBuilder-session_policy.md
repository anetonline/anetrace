# `DoorBuilder::session_policy` (Rust)

Install the initial live policies.

## Synopsis

```rust
pub fn session_policy(self, policy: SessionPolicy) -> Self
```

Related type · [`SessionPolicy`](types.md#sessionpolicy)

## Description

Settings apply after V6 initialization to replace its defaults. The diagnostic flag is also set before startup. Paging uses local minutes 0 through 1439. The end is exclusive. An earlier end crosses midnight, and equal values permit the entire day. `Never` and `Always` override the hours. The page beep is a whole number of seconds from 0 through 255. Set `page.status` to `None` to retain the current status display.

## Errors

Invalid paging times or durations fail before the initialization claim.

## Example

```rust
let policy = opendoors::SessionPolicy { full_updates: true, ..Default::default() };
let builder = opendoors::Door::builder().session_policy(policy);
```

## See also

[`Door::session_policy`](Door-session_policy.md),
[`Door::set_session_policy`](Door-set_session_policy.md)
