# `Door.exit_process` (Python)

Shut down, then signal normal Python process exit.

## Synopsis

```python
door.exit_process(code: int = 0, *, hangup: bool = False) -> Never
```

## Description

Call `shutdown` with the requested code and disconnect policy, then raise
`SystemExit(code)`. Python finally blocks run. The host can catch this exception. For
reusable code, prefer returning from the enclosing with block.

## Return value

Never returns normally.

## Errors

A shutdown error takes precedence over `SystemExit`. Finish all active scopes before
calling.

## Example

Inside an active `Door` context, with the session named `door`.

```python
door.exit_process(0)
```

## See also

[`Door.shutdown`](Door-shutdown.md),
[Python operations](operations.md),
[Exceptions](index.md#ownership-and-errors)
