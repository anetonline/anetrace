# `Door.RunProgram` (Go)

Start a child with an argument vector and wait for its status.

## Synopsis

```go
func (d *Door) RunProgram(p Program) (int, error)
```

## Description

Use a trusted `od.Program`. Prefer an explicit executable path. On Unix,
a bare name searches the current directory before PATH. Windows uses the
native runtime’s executable lookup.

| Field | Meaning |
| --- | --- |
| `Path` | Nonempty executable name or path. Use ASCII on Windows. |
| `Argv0` | Child’s argument zero. Empty uses `Path`. |
| `Args` | Remaining raw arguments, one string per value. Leave spaces unquoted. |
| `Env` | Nil inherits the environment. An empty non-nil slice clears it. Otherwise supply the entire replacement as `name=value` strings. |

OpenDoors manages suspension and resumption around the waited launch.
Pending input may be cleared. Consult [the native platform notes](../api/od_spawnvpe.md#platform-notes)
for command-line conversion and screen handling.

## Return value

The native signed 16-bit exit status widened to `int` and an error. A nonzero status normally describes the child’s result. Native narrowing can lose high bits and `-1` is reserved for launch failure.

## Errors

Empty executable names, embedded NULs and missing environment names or equals signs give `ErrInvalidParameter`. Non-ASCII Windows paths give `ErrEncoding`. Launch failure can give `ErrNative`. Finish any partial decoded character and consume any replayed key first. Switching with either pending returns `ErrUnsupported`. [ClearInput](Door-ClearInput.md) also discards queued input.

## Example

Import `github.com/RealDeuce/OpenDoors/v6/go/opendoors` as `od`.
Use `d` inside the callback on a Unix host with `/usr/bin/true`.

```go
status, err := d.RunProgram(od.Program{
    Path: "/usr/bin/true",
    Env: []string{"LANG=C"},
})
if err != nil {
    return err
}
return d.Printf("Child exited with %d", status)
```

## See also

[`Door.StartProgram`](Door-StartProgram.md),
[`Door.RunCommand`](Door-RunCommand.md),
[`od_spawnvpe`](../api/od_spawnvpe.md),
[Session ownership](index.md#session-ownership),
[Go errors](index.md#errors)
