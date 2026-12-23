# `DoorBuilder::socket` (Rust)

Start a door on a connected TCP stream.

## Synopsis

```rust
pub fn socket(mut self, stream: TcpStream) -> Self
```

## Description

The builder takes ownership, skips drop-file discovery and starts with a 60 minute allowance. This is a plain TCP connection. V6 closes it on disconnect or shutdown. Cloned streams share socket options. The last call to `socket`, `serial_handle`, `local` or `drop_file` wins and drops any displaced stream.

## Errors

Initialization checks the peer address and rejects a zero identifier. Unix sockets use `poll` and can have a descriptor above 1023. Fatal V6 startup errors can exit the process.

## Example

Here `listener` is a bound `std::net::TcpListener`.

```rust
let (stream, _) = listener.accept()?;
Door::builder().socket(stream).run(|door| door.println("Welcome"))?;
```

## See also

[`DoorBuilder::serial_handle`](DoorBuilder-serial_handle.md),
[`DoorBuilder::local`](DoorBuilder-local.md),
[`DoorBuilder::drop_file`](DoorBuilder-drop_file.md),
[`Door::communications`](Door-communications.md)
