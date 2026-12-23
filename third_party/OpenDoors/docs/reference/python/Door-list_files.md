# `Door.list_files` (Python)

Display a FILES.BBS listing or a directory listing.

## Synopsis

```python
door.list_files(path: Path) -> None
```

## Description

Pass a directory, an index file or an empty path for the current directory. Relative
entries resolve against the index directory. V6 expands wildcards and marks missing
entries offline. A stop key ends output successfully.

## Return value

Returns `None` on success.

## Errors

Use at most 99 native bytes and ASCII on Windows. An invalid path, missing index or
unfinished decoded input can prevent display.

## Example

Inside an active `Door` context, with the session named `door`.

```python
door.list_files("FILES.BBS")
```

## See also

[`Door.file_display`](Door-file_display.md),
[`od_list_files`](../api/od_list_files.md),
[Python operations](operations.md),
[Exceptions](index.md#ownership-and-errors)
