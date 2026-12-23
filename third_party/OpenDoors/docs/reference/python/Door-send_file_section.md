# `Door.send_file_section` (Python)

Display one named section of a screen file.

## Synopsis

```python
door.send_file_section(path: Path, section: str) -> None
```

## Description

Give the name without the @# marker. V6 compares a case-sensitive prefix, then
displays through the next marker or end of file. Omit the extension to let the
toolkit choose a display format. Use trusted files.

## Return value

Returns `None` on success.

## Errors

The section name must fit 253 CP437 bytes without NUL. `SectionNotFound`
distinguishes a missing section from file or conversion errors. Finish partial input
first.

## Example

Inside an active `Door` context, with the session named `door`.

```python
from opendoors import SectionNotFound

try:
    door.send_file_section("help", "RULES")
except SectionNotFound:
    door.println("No rules section available.")
```

## See also

[`Door.send_file`](Door-send_file.md),
[`Door.file_display`](Door-file_display.md),
[`od_send_file_section`](../api/od_send_file_section.md),
[Python operations](operations.md),
[Exceptions](index.md#ownership-and-errors)
