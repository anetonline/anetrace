# `od_get_telnet_binary()`

Reads the effective Telnet BINARY directions on Windows and Unix-like systems.

## Synopsis

```c
BOOL od_get_telnet_binary(BOOL *receive, BOOL *transmit, BOOL *reported);
```

## Description

During an active session, supply three distinct writable flags. `receive`
describes bytes from the client and `transmit` describes bytes to the client.
Each is true for BINARY and false for NVT. `reported` is true once OpenDoors
has accepted a valid STATUS reply. Until then the flags reflect the fallback.

The query returns immediately without requesting negotiation. Processing
input can change the result. A later report cannot undo earlier translation.
See [Telnet connections](../../guides/terminal-screen.md#telnet-connections).

## Return value

Returns [`TRUE`](../constants/general.md#true) on success. On failure returns
[`FALSE`](../constants/general.md#false) and leaves all output flags unchanged.

## Errors

- [`ERR_PARAMETER`](../constants/errors.md#err_parameter) if any pointer is null.
- [`ERR_GENERALFAILURE`](../constants/errors.md#err_generalfailure) outside an active session.
- [`ERR_UNSUPPORTED`](../constants/errors.md#err_unsupported) without an open Telnet connection, including local mode and plain sockets.

## Example

```c
BOOL rx, tx, reported;
if(od_get_telnet_binary(&rx, &tx, &reported) && reported && rx && tx)
{
   /* The peer reported BINARY in both directions. */
}
```

## See also

[`od_set_telnet_binary_fallback()`](od_set_telnet_binary_fallback.md),
[`od_send()`](od_send.md)
