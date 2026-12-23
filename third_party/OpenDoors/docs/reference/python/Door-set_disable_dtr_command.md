# `Door.set_disable_dtr_command` (Python)

Replace the modem hangup command.

## Synopsis

```python
door.set_disable_dtr_command(command: str) -> None
```

## Description

Replace the modem command used when disabling DTR. This changes future hangup
handling and leaves the current electrical line state alone. Read it back through
`communications.disable_dtr_command`.

## Return value

Returns `None` on success.

## Errors

The limit is 39 CP437 bytes. NUL is invalid. A conversion error leaves the old
command in place.

## Example

Inside an active `Door` context, with the session named `door`.

```python
door.set_disable_dtr_command("AT")
```

## See also

[`Door.communications`](Door-communications.md),
[`Door.set_dtr`](Door-set_dtr.md),
[Python operations](operations.md),
[Exceptions](index.md#ownership-and-errors)
