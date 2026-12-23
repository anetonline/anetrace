# `SuppressedDoor::door` (Rust)

Borrow the door inside an owned suppression scope.

## Synopsis

```rust
pub fn door(&mut self) -> &mut Door
```

Related type · [`SuppressedDoor`](types.md#suppresseddoor)

## Description

The mutable borrow is valid only while the scope is owned. Use normal door methods
through it. Explicit output remains possible, so keep display text out of the
protocol. End the borrow before consuming the scope with `restore`.

## Return value

A mutable reference to the original `Door`.

## Errors

The accessor cannot fail. A later method on the borrowed door can report
`Error::SessionEnded`.

## Example

This example samples the mode before restoration.

```rust
let d = Door::builder().parse_args()?.init()?;
let mut scope = d.suppress_unsolicited_output().map_err(|(_, e)| e)?;
let status = scope.door().telnet_binary()?;
let (d, result) = scope.restore();
result?;
d.finish()?;
```

## See also

[`Door::suppress_unsolicited_output`](Door-suppress_unsolicited_output.md),
[`SuppressedDoor::restore`](SuppressedDoor-restore.md),
[`Door::telnet_binary`](Door-telnet_binary.md),
[Rust errors](index.md#errors)
