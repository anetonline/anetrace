# `Door.status_line` (Python)

Selected Windows console status display.

## Synopsis

```python
door.status_line: StatusLine
door.status_line = value
```

Related types · [`StatusLine`](types.md#statusline)

## Description

Read the last selection or assign NORMAL, ALTERNATE1 through ALTERNATE7, or HIDDEN.
An initial reading alone cannot establish Windows console support.

## Return value

The current `StatusLine` value.

## Errors

Changing the selection requires a classic Windows console. Incompatible systems raise
`Unsupported`.

## Example

Inside an active `Door` context, with the session named `door`.

```python
from opendoors import PersonalityContext, StatusLine

if PersonalityContext.has_console_helpers():
    door.status_line = StatusLine.NORMAL
```

## See also

[Python operations](operations.md),
[Exceptions](index.md#ownership-and-errors)
