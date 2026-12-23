# `SplitCommandLine` (Go)

Split launcher argument text using the host’s OpenDoors grammar.

## Synopsis

```go
func SplitCommandLine(text string) ([]string, error)
```

## Description

This uses the same lock as door operations, including startup and
shutdown. Call it outside native hooks and settings edits to avoid `ErrBusy`.

Pass the text following the executable name. Windows honors quoted
whitespace, empty quoted arguments and its backslash rules. Unix splits at
whitespace and treats quotes literally. No command is executed. If you
already have `os.Args`, pass `os.Args[1:]` directly to `Setup.Arguments`.

## Return value

A Go-owned slice of argument strings. The native program-name slot is removed. Empty input gives an empty slice. At most 4095 arguments are returned. Extra words are dropped. No session is required.

## Errors

Embedded NUL gives `ErrInvalidParameter`. Native splitting failure gives `ErrNative`.

## Example

Import `github.com/RealDeuce/OpenDoors/v6/go/opendoors` as `od`.
Use this in a function returning `error`.

```go
args, err := od.SplitCommandLine("-N 2")
if err != nil {
    return err
}
return (od.Setup{Arguments: args}).Validate()
```

## See also

[`Setup.Validate`](Setup-Validate.md),
[`Config.RunWith`](Config-RunWith.md),
[`od_split_cmd_line`](../api/od_split_cmd_line.md),
[Go errors](index.md#errors)
