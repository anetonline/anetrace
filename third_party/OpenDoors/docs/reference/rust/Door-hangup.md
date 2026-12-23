# `Door::hangup` (Rust)

End the session and request disconnection.

## Synopsis

```rust
pub fn hangup(mut self) -> Result<()>
```

## Description

Choose this only when the launcher should disconnect the caller. For a normal menu
exit, use `finish()`. The request is passed to the native shutdown path. Actual
disconnection depends on the transport. The method consumes the owner, including on
failure.

## Return value

Returns `Ok(())` on success.

## Errors

A native shutdown error reports `Error::Native`. Automatic shutdown before this call
leaves nothing to disconnect.

## Example

```rust
let mut d = Door::builder().parse_args()?.init()?;
d.print("Disconnect? [YN] ")?;
if d.answer("YN")? == 'Y' {
    d.hangup()?;
} else {
    d.finish()?;
}
```

## See also

[`Door::finish`](Door-finish.md),
[`Door::connection`](Door-connection.md),
[`od_exit`](../api/od_exit.md),
[Rust errors](index.md#errors)
