# `Door.close` (Python)

End the session and return the connected caller to the BBS.

## Synopsis

```python
door.close() -> None
```

## Description

Use checked shutdown to observe errors writing back eligible legacy caller records.
DOOR32.SYS and BBSDEV.DRP remain unchanged. Native shutdown is permanent even when it
reports an error. Context exit calls this automatically. An early close is allowed and
another close is harmless. Leave all nested [resource scopes](resources.md)
and [output suppression scopes](Door-suppress_unsolicited_output.md) before
closing the door.

## Return value

Returns `None` on success.

## Errors

A busy session or wrong thread raises `OwnershipError`. A native shutdown diagnostic
becomes `NativeError`.

When a callback and native cleanup both fail, an exception group contains
the callback error first and the shutdown error second.

## Example

Inside a `with` block, finish before performing unrelated work.

```python
door.println("Goodbye")
door.close()
```

## See also

[`Door.hangup`](Door-hangup.md),
[`Door`](Door.md),
[`od_exit`](../api/od_exit.md),
[Python exceptions](index.md#ownership-and-errors)
