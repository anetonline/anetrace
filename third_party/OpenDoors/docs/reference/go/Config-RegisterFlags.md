# `Config.RegisterFlags` (Go)

Install launcher flags on an application flag set.

## Synopsis

```go
func (cfg *Config) RegisterFlags(fs *flag.FlagSet)
```

## Description

Call this once before parsing the [launcher
options](../../guides/go.md#session-and-configuration). The handlers write directly to
`cfg`. Keep the same address until parsing finishes. Setting local true clears
`DropFile`. A later drop path clears `Local`. `-local=false` clears the local flag
without restoring an earlier drop path. The parser accepts a separate argument or
`=value` for value flags.

## Return value

No result. The application calls `fs.Parse` and chooses the error policy.

## Errors

Pass a non-nil flag set with unused names. Duplicate registrations panic. Invalid
numbers, empty drop arguments and unknown binary mode strings are parsing errors.
Parsing can leave earlier flags applied.

## Example

Use `flag` from the standard library in a function returning `error`.

```go
var cfg opendoors.Config
fs := flag.NewFlagSet("quiz", flag.ContinueOnError)
cfg.RegisterFlags(fs)
if err := fs.Parse([]string{"--local", "--time", "30"}); err != nil {
    return err
}
return cfg.Validate()
```

## See also

[`Config.Validate`](Config-Validate.md),
[`Config.Run`](Config-Run.md),
[Go errors](index.md#errors)
