# `Door.ListFiles` (Go)

Present a FILES.BBS index with the native listing controls.

## Synopsis

```go
func (d *Door) ListFiles(path string) error
```

## Description

Supply the index filename, a directory containing `FILES.BBS`, or an empty
string for the current directory. Use a trusted index. Native listing logic
handles descriptions, file matching, paging and the pause and stop keys.
See [Options and Colors](settings.md) for `ListPause`, `ListStop` and the
listing attributes.

## Return value

Nil for completion or a user stop. The method displays the list and returns no filenames.

## Errors

Paths over 99 bytes give `ErrInvalidParameter`. Native filename expansion limits and file errors can give `ErrNative`. Use native path bytes on Unix and ASCII paths on Windows. Embedded NULs give `ErrInvalidParameter` and non-ASCII Windows paths give `ErrEncoding`. Finish any partial decoded character and consume any replayed key first. Switching with either pending returns `ErrUnsupported`. [ClearInput](Door-ClearInput.md) also discards queued input.

## Example

Use `d` from [Config.Run](Config-Run.md). The enclosing function returns `error`.

```go
return d.ListFiles("FILES.BBS")
```

## See also

[`Door.SendFile`](Door-SendFile.md),
[`Door.SendFileSection`](Door-SendFileSection.md),
[`od_list_files`](../api/od_list_files.md),
[Session ownership](index.md#session-ownership),
[Go errors](index.md#errors)
