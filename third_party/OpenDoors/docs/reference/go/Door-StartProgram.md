# `Door.StartProgram` (Go)

Request asynchronous execution of a trusted child.

## Synopsis

```go
func (d *Door) StartProgram(p Program) error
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

The door does not wait for completion. Unix launches through an intermediate
process. The native Windows result cannot serve as a portable process handle.
Use `RunProgram` if the next operation depends on the child’s result.

## Return value

Nil when launch succeeds. The API provides no process ID, wait handle or final status.

## Errors

Empty executable names, embedded NULs and missing environment names or equals signs give `ErrInvalidParameter`. Non-ASCII Windows paths give `ErrEncoding`. Launch failure can give `ErrNative`. Finish any partial decoded character and consume any replayed key first. Switching with either pending returns `ErrUnsupported`. [ClearInput](Door-ClearInput.md) also discards queued input.

## Example

Import `github.com/RealDeuce/OpenDoors/v6/go/opendoors` as `od`.
Assume an installed indexing tool on the Unix host. The directory name is one argument.

```go
return d.StartProgram(od.Program{
    Path: "/usr/local/bin/rebuild-index",
    Args: []string{"public files"},
})
```

## See also

[`Door.RunProgram`](Door-RunProgram.md),
[`Door.RunCommand`](Door-RunCommand.md),
[`od_spawnvpe`](../api/od_spawnvpe.md),
[Session ownership](index.md#session-ownership),
[Go errors](index.md#errors)
