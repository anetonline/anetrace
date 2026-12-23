# `Door.SendFileSection` (Go)

Display the lines belonging to one named section of a trusted file.

## Synopsis

```go
func (d *Door) SendFileSection(path, name string) error
```

## Description

Pass a path as for [Door.SendFile](Door-SendFile.md) and the name
without the `@#` prefix. For `"HELP"`, the first line beginning with `@#HELP`
starts the section. Matching is case-sensitive and also finds `@#HELPERS`.
Output begins after the marker and ends before the next `@#` line or at EOF.

Use distinct prefixes. When OpenDoors uses separate local and remote
variants, keep their line layouts aligned. Files may contain interpreted
terminal commands.

## Return value

Nil when the section was found and displayed. A stop key can end transmission successfully.

## Errors

Use a nonempty path and a name of 1–253 CP437 bytes without CR, LF or NUL. Invalid arguments give `ErrInvalidParameter`. Encoding failures give `ErrEncoding`. File or section lookup failures can give `ErrNative`. Use native path bytes on Unix and ASCII paths on Windows. Embedded NULs give `ErrInvalidParameter` and non-ASCII Windows paths give `ErrEncoding`.

## Example

Use `d` from [Config.Run](Config-Run.md). The enclosing function returns `error`.

```go
return d.SendFileSection("HELP", "SEARCH")
```

## See also

[`Door.SendFile`](Door-SendFile.md),
[`Door.ListFiles`](Door-ListFiles.md),
[`od_send_file_section`](../api/od_send_file_section.md),
[Session ownership](index.md#session-ownership),
[Go errors](index.md#errors)
