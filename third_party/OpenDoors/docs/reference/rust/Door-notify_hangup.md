# `Door::notify_hangup` (Rust)

Report a Unix standard I/O disconnect from another thread.

## Synopsis

```rust
pub fn notify_hangup()
```

## Description

Available on Unix. A signal listener can call this associated function without
borrowing the session. Keep the door on its owning thread. Configure
[`host_managed_sighup(true)`](DoorBuilder-host_managed_sighup.md) before
initialization when the host receives `SIGHUP`.

The next standard I/O carrier check observes the disconnect. Repeated reports
are harmless. The report cannot be cleared and does not wake a blocked system
call. This also applies to forced-local sessions using standard I/O with a
nonzero baud rate. Socket carrier checks are unaffected.

## Return value

`()`.

## Errors

This operation is infallible.

## Example

Call this from the listener after it receives a hangup.

```rust
opendoors::Door::notify_hangup();
```

## See also

[`Door::connection`](Door-connection.md),
[`od_notify_hangup()`](../api/od_notify_hangup.md)
