# `Door.RunCommand` (Go)

Execute trusted platform command text and wait for completion.

## Synopsis

```go
func (d *Door) RunCommand(line string) error
```

## Description

On Unix the text goes to the system shell. Shell metacharacters are active.
Never concatenate caller input into the command. On Windows the first space
separates the program name from the preformatted tail. Quoting cannot protect
spaces in the program path. For conventional arguments use `RunProgram`.

The Unix shell path ignores `Options.SpawnFreezeTime`.

## Return value

Nil for a successful launch, including most nonzero child exits. Use `RunProgram` when the exit status matters.

## Errors

Empty text or embedded NUL gives `ErrInvalidParameter`. A launch failure or Unix shell status 127 can give `ErrNative`. Finish any partial decoded character and consume any replayed key first. Switching with either pending returns `ErrUnsupported`. [ClearInput](Door-ClearInput.md) also discards queued input.

## Example

This example uses the Unix shell in a session callback.

```go
return d.RunCommand("exit 0")
```

## See also

[`Door.RunProgram`](Door-RunProgram.md),
[`Door.StartProgram`](Door-StartProgram.md),
[`od_spawn`](../api/od_spawn.md),
[Session ownership](index.md#session-ownership),
[Go errors](index.md#errors)
