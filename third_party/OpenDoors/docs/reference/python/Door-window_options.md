# `Door.window_options` (Python)

Windows frame startup settings.

## Synopsis

```python
door.window_options: WindowOptions
```

Related types · [`WindowIcon`](types.md#windowicon) · [`WindowOptions`](types.md#windowoptions) · [`WindowShow`](types.md#windowshow)

## Description

Read the Windows frame startup settings. The show mode is a `WindowShow` or a numeric
command. An icon can be a built-in `WindowIcon`, a resource ID, a resource name or
`None`.

## Return value

The current `WindowOptions` value.

## Errors

Unix raises `Unsupported`. Set the frame options before entering the context.

## Example

Inside an active `Door` context, with the session named `door`.

```python
from opendoors import Unsupported

try:
    print(door.window_options.show)
except Unsupported:
    print("No Windows frame")
```

## See also

[`Door.program_info`](Door-program_info.md),
[Python operations](operations.md),
[Exceptions](index.md#ownership-and-errors)
