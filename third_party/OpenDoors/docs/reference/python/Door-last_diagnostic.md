# `Door.last_diagnostic` (Python)

Most recent native diagnostic without clearing it.

## Synopsis

```python
door.last_diagnostic: int | None
```

## Description

Zero appears as `None`. A successful operation can leave an earlier code in place and
cleanup may replace it. Use the exception from the failed operation for error
handling.

## Return value

The numeric value, or `None` when unavailable.

## Errors

Use the active session on its owner thread. Invalid access raises `OwnershipError`.
Native shutdown can raise `SessionEnded`.

## Example

Inside an active `Door` context, with the session named `door`.

```python
diagnostic = door.last_diagnostic
if diagnostic is not None:
    print(diagnostic)
```

## See also

[`Door.poll`](Door-poll.md),
[Python operations](operations.md),
[Exceptions](index.md#ownership-and-errors)
