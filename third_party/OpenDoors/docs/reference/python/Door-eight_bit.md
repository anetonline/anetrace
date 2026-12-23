# `Door.eight_bit` (Python)

Read or change the live eight bit setting.

## Synopsis

```python
door.eight_bit: bool
door.eight_bit = value
```

## Description

This Boolean describes character framing. It is independent of text encoding and
Telnet BINARY negotiation. Assign it only when you know the connection’s framing.

## Return value

A Boolean reflecting the current setting.

## Errors

Use the active session on its owner thread. Invalid access raises `OwnershipError`.
Native shutdown can raise `SessionEnded`.

## Example

Inside an active `Door` context, with the session named `door`.

```python
if not door.eight_bit:
    door.println("Using seven-bit text")
```

## See also

[`Door.terminal`](Door-terminal.md),
[`Door.telnet_binary`](Door-telnet_binary.md),
[`od_set_user_8bit`](../api/od_set_user_8bit.md),
[Python operations](operations.md),
[Exceptions](index.md#ownership-and-errors)
