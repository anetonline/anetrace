# `Door.set_personality` (Python)

Select a built-in or registered Windows console personality.

## Synopsis

```python
door.set_personality(personality: Personality | str) -> None
```

Related types · [`Personality`](types.md#personality)

## Description

Select a built-in personality or a registered name without regard to ASCII case.
Changing the selection can alter the application output area, key mappings and paging
defaults. See [console callbacks](startup.md#operator-callbacks).

## Return value

Returns `None` on success.

## Errors

Unix and incompatible Windows interfaces raise `Unsupported`. Unknown names or
malformed identifiers can raise a native or validation error.

## Example

Inside an active `Door` context, with the session named `door`.

```python
from opendoors import Personality, PersonalityContext

if PersonalityContext.has_console_helpers():
    door.set_personality(Personality.ONE_ROW)
```

## See also

[`Door.status_line`](Door-status_line.md),
[Python operations](operations.md),
[Exceptions](index.md#ownership-and-errors)
