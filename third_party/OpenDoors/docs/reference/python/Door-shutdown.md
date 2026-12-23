# `Door.shutdown` (Python)

Close with a native exit code and optional disconnect.

## Synopsis

```python
door.shutdown(code: int = 0, *, hangup: bool = False) -> None
```

## Description

Pass a signed 32-bit code for native exit processing and logging. The default keeps
the caller connected. Request `hangup=True` to disconnect. Like `close()`, this
returns control to your script. Context exit will skip a second shutdown.

## Return value

Returns `None` on success.

## Errors

Finish inner scopes first. Cleanup can report drop-file or log errors and unhandled
callback exceptions. Shutdown consumes the session even when native cleanup fails.

When a callback and native cleanup both fail, an exception group contains
the callback error first and the shutdown error second.

## Example

Inside an active `Door` context, with the session named `door`.

```python
door.shutdown(code=2)
```

## See also

[`Door.hangup`](Door-hangup.md),
[`Door.exit_process`](Door-exit_process.md),
[Python operations](operations.md),
[Exceptions](index.md#ownership-and-errors)
