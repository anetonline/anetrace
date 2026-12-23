# `DoorBuilder::serial_handle` (Rust)

Use an open serial handle or Unix duplex stream.

## Synopsis

```rust
pub fn serial_handle(mut self, device: impl Into<File>) -> Self
```

## Description

Pass an owned `File`, `OwnedFd` on Unix or `OwnedHandle` on Windows. Use a synchronous serial device on Windows. The door keeps the file open until native cleanup finishes. Startup skips drop files and uses a 60 minute initial allowance. `local`, `drop_file` or `socket` replaces this choice.

## Errors

Initialization rejects a zero identifier and Unix descriptors above 1023. Device failures during native initialization can terminate the process.

## Example

Here `device` is an open `std::fs::File` with read and write access.

```rust
let builder = Door::builder().serial_handle(device);
```

## See also

[`DoorBuilder::socket`](DoorBuilder-socket.md),
[`DoorBuilder::serial`](DoorBuilder-serial.md),
[`Door::communications`](Door-communications.md)
