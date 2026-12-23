# `Door.config_keyword` (Python)

Get the active configuration spelling.

## Synopsis

```python
door.config_keyword(keyword: ConfigKeyword) -> str
```

Related types · [`ConfigKeyword`](types.md#configkeyword)

## Description

The result reflects startup overrides. Compare it with `keyword.default_name()` to
show the application’s chosen spelling. Iterate over `ConfigKeyword` to inspect all
49 built-in names.

## Return value

The active spelling as a string.

## Errors

Pass a member of `ConfigKeyword`. The keyword spelling belongs in the constructor’s
`config_keywords` mapping.

## Example

Inside an active `Door` context, with the session named `door`.

```python
from opendoors import ConfigKeyword

key = ConfigKeyword.SYSTEM_NAME
print(key.default_name(), door.config_keyword(key))
```

## See also

[`Door.custom_line`](Door-custom_line.md),
[Python operations](operations.md),
[Exceptions](index.md#ownership-and-errors)
