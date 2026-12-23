# `Config.Validate` (Go)

Check a configuration without opening a session.

## Synopsis

```go
func (cfg Config) Validate() error
```

## Description

The zero value requests native discovery. See [all configuration
fields](index.md#config). Program and version each fit 39 encoded bytes. A version
requires a program name. The drop path is ignored in local mode. Otherwise it fits 59
bytes. Log paths fit 79. Use native path bytes on Unix and ASCII paths on Windows.
Embedded NULs are invalid. `MaxTime` is zero or whole minutes up to 24 hours.
`Inactivity` is optional. The check does not read the launcher file, test log
permissions or acquire registry locks.

## Return value

`nil` if the settings can be converted. `Run` repeats validation on its own copy
before claiming the process.

## Errors

Invalid enums, NULs, lengths or time ranges match `ErrInvalidParameter`.
Unrepresentable text in strict mode and non-ASCII Windows paths match `ErrEncoding`.
Use `errors.Is`. The caller can fix the configuration and retry.

## Example

Use this in a function returning `error`.

```go
cfg := opendoors.Config{Program: "Quiz", MaxTime: 30 * time.Minute}
if err := cfg.Validate(); err != nil {
    return fmt.Errorf("quiz configuration: %w", err)
}
return nil
```

## See also

[`Config.Run`](Config-Run.md),
[`Config.RegisterFlags`](Config-RegisterFlags.md),
[`Door.SetInactivity`](Door-SetInactivity.md),
[Go errors](index.md#errors)
