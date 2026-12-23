# `Door.SendFile` (Go)

Display a file selected for the caller’s terminal.

## Synopsis

```go
func (d *Door) SendFile(path string) error
```

## Description

Supply a nonempty path to a trusted file. Use native path bytes on Unix and ASCII
paths on Windows. Embedded NULs are invalid. A period in the last component selects an
explicit filename. Otherwise the native library tries `.rip`, `.avt`, `.ans` and
`.asc` in that order, skipping unsupported formats. For example, provide `WELCOME.ans`
and `WELCOME.asc` and request `WELCOME`. The automatic base path must fit in 1020
bytes.

The file can contain display and pause commands. To accept a selection before the file
finishes, use the hotkey menu method.

## Return value

Returns `nil` on success.

## Errors

Bad paths can report `ErrInvalidParameter` or `ErrEncoding`. Failure to open a file
normally reports `ErrNative`. A successful return does not guarantee delivery.

## Example

`d` is the `*opendoors.Door` passed to the `Run` callback.

```go
return d.SendFile("WELCOME")
```

## See also

[`Door.Menu`](Door-Menu.md),
[`Door.WriteEmulated`](Door-WriteEmulated.md),
[`Door.Terminal`](Door-Terminal.md),
[`od_send_file`](../api/od_send_file.md),
[Go errors](index.md#errors)
