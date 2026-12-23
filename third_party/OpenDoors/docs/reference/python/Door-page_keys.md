# `Door.page_keys` (Python)

Case-insensitive responses to the listing prompt.

## Synopsis

```python
door.page_keys: PageKeys
door.page_keys = value
```

Related types · [`PageKeys`](types.md#pagekeys)

## Description

Replace the three responses as a group. Matching ignores case and recognizes the
native stop controls too. Update the visible continuation message separately.

## Return value

The current `PageKeys` value.

## Errors

Each response must be one exactly representable CP437 character.

## Example

Inside an active `Door` context, with the session named `door`.

```python
from opendoors import PageKeys, Prompt

door.page_keys = PageKeys("Y", "N", "C")
door.set_prompt(Prompt.CONTINUE, "More? [Y/N/C]")
```

## See also

[Python operations](operations.md),
[Exceptions](index.md#ownership-and-errors)
