# `Config.Run` (Go)

Open the session, call the application and return to the BBS.

## Synopsis

```go
func (cfg Config) Run(fn func(*Door) error) error
```

## Description

For native launcher options, advanced settings and callbacks, use
[Config.RunWith](Config-RunWith.md).

Use one session per process. Validation precedes the native initialization claim.
After that claim, even failed startup uses the only attempt. Some fatal V6 startup
errors exit the process directly. Goroutines may share the supplied door,
writers and streams during `fn`. Calls serialize, including blocking waits.
Join workers before returning. All door copies share state and expire together. Return errors to `Run`. A panic unwinds through cleanup, but `os.Exit` and
`log.Fatal` skip deferred functions.

### Local encoding

On Unix, `Config.Local` with `DefaultEncoding` uses the first nonempty value
of `LC_ALL`, `LC_CTYPE` and `LANG`, in that order. A codeset of `UTF-8` or
`UTF8` selects UTF-8 regardless of case. A trailing locale modifier such as
`@euro` is ignored. Other codesets and an empty environment leave the default
at CP437. For example, `LC_ALL=C` takes precedence over `LANG=en_US.UTF-8`.

Set `Config.Encoding` to `CP437` or `UTF8` to override detection. Check
[`Door.Terminal`](Door-Terminal.md) for the effective encoding. The
[display cells](terminal.md#text-and-files) still use CP437. The locale
check leaves the process locale unchanged and does not apply to Windows
or to sessions launched through drop files.

## Return value

`nil` when startup, the callback and shutdown succeed. Unless already closed, `Run`
returns the caller to the BBS. Use `Hangup` inside the callback to disconnect.

## Errors

A nil callback gives `ErrInvalidParameter`. A used claim gives
`ErrAlreadyInitialized`. Setup failures after the claim and before the callback match
`ErrInitialization` and their cause. Application and cleanup errors can be joined. Use
`errors.Is` and `errors.As` rather than comparing the returned error directly.

## Example

Use this in a function returning `error`.

```go
cfg := opendoors.Config{Program: "Quiz", Local: true, Silent: true}
return cfg.Run(func(d *opendoors.Door) error {
    user, err := d.User()
    if err != nil {
        return err
    }
    return d.Printf("Welcome, %s!\n", user.Name)
})
```

## See also

[`Config.Validate`](Config-Validate.md),
[`Door.Hangup`](Door-Hangup.md),
[`Door.Poll`](Door-Poll.md),
[`OpError.Unwrap`](OpError-Unwrap.md),
[`od_init`](../api/od_init.md),
[`od_exit`](../api/od_exit.md),
[Go errors](index.md#errors)
