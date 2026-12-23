# `Door.custom_line` (Python)

Get the active custom drop-file field spelling.

## Synopsis

```python
door.custom_line(line: CustomLine) -> str
```

Related types · [`CustomLine`](types.md#customline)

## Description

Look up the spelling accepted as a CustomFileLine value. Iterate over `CustomLine` to
see all 25 mappings. A spelling override changes the vocabulary. The configuration
file still determines the record order.

## Return value

The active spelling as a string.

## Errors

Use a `CustomLine` member. An unknown mapping raises `ValueError`.

## Example

Inside an active `Door` context, with the session named `door`.

```python
from opendoors import CustomLine

print(door.custom_line(CustomLine.USER_NAME))
```

## See also

[`Door.config_keyword`](Door-config_keyword.md),
[Python operations](operations.md),
[Exceptions](index.md#ownership-and-errors)
