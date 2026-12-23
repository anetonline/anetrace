# `Setup.Validate` (Go)

Check additional launcher options before starting a session.

## Synopsis

```go
func (o Setup) Validate() error
```

## Description

This check neither claims the process nor invokes callbacks, opens files
or interprets the native command line. Check [Config.Validate](Config-Validate.md)
separately for ordinary launch settings. `RunWith` calls both checks.

* `Arguments` and `GUICommandLine` are mutually exclusive and reject NUL.
* `ConfigFile` rejects NUL and requires ASCII on Windows.
* Supply at most 16 unique nonzero `HotKey.Key` codes with non-nil `Run` actions.
* Each of up to seven named personalities needs a 1–32 byte printable ASCII name, a non-nil `Draw`, and inclusive output rows `0 ≤ Top ≤ Bottom ≤ 24`.
* Use a defined built-in fallback through `Wildcat` or supply `DefaultDraw`. Do not select both.

## Return value

Nil when the option values pass these checks. Registration support and file access are checked later.

## Errors

Invalid values give `ErrInvalidParameter`. A GUI command line outside Windows gives `ErrUnsupported`. Non-ASCII Windows filenames give `ErrEncoding`.

## Example

Import `github.com/RealDeuce/OpenDoors/v6/go/opendoors` as `od`.
Use this in a function returning `error`.

```go
setup := od.Setup{ConfigFile: "library.cfg", Port: new(byte(0))}
return setup.Validate()
```

## See also

[`Config.RunWith`](Config-RunWith.md),
[`Config.Validate`](Config-Validate.md),
[Operator callbacks](callbacks.md),
[Go errors](index.md#errors)
