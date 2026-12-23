# `Door.hangup` (Python)

End the session and request disconnection.

## Synopsis

```python
door.hangup() -> None
```

## Description

Choose this only when the launcher should disconnect the caller. For a normal menu
exit, leave the `with` block. The request is passed to the native shutdown path.
Actual disconnection depends on the transport. Context exit will not issue another
native close. As with [close](Door-close.md), leave nested scopes first.

## Return value

Returns `None` on success.

## Errors

A native shutdown error reports `NativeError`. A busy or foreign session raises
`OwnershipError`.

When a callback and native cleanup both fail, an exception group contains
the callback error first and the shutdown error second.

## Example

```python
door.print("Disconnect? [YN] ")
if door.answer("YN") == "Y":
    door.hangup()
```

## See also

[`Door.close`](Door-close.md),
[`Door.connection`](Door-connection.md),
[`od_exit`](../api/od_exit.md),
[Python exceptions](index.md#ownership-and-errors)
