# `Config.RunWith` (Go)

Start the one door session with native launcher options and Go callbacks.

## Synopsis

```go
func (cfg Config) RunWith(options Setup, fn func(*Door) error) (err error)
```

## Description

`cfg.RunWith(od.Setup{}, fn)` behaves like [Config.Run](Config-Run.md).
Use a keyed `od.Setup` value for additional services. Pass a non-nil `fn`.
Goroutines may share the door during `fn`. Each native callback has its
own [access rules](callbacks.md).

### Startup order

1. Validate `cfg` and `options`. Claim the one initialization attempt.
2. Apply `Config` defaults, the native configuration filename, explicit port and eight-bit preference.
3. Call `BeforeInit` on a detached [Settings](settings.md) value. Its changes are validated before use. Set [`DisableSIGHUP`](settings.md#disableflags) here if the application already manages Unix hangup signals.
4. Register hooks, hotkeys and personalities. Apply the selected native argument parser if requested.
5. On Unix, arrange [hangup delivery](NotifyHangup.md). Initialize OpenDoors, including configured file and launcher processing. Initialization replaces many prompts and display defaults.
6. Apply `Config.Inactivity` if supplied, check configured logging and invoke `fn`. Use [Door.UpdateSettings](Door-UpdateSettings.md) here for live overrides.

### Setup fields

| Field | Default and use |
| --- | --- |
| `Arguments []string` | Nil skips parsing. Supply arguments without the executable name. `os.Args[1:]` works for a console program using the [native option grammar](../api/od_parse_cmd_line.md). |
| `GUICommandLine *string` | Raw WinMain argument text without the executable, for a Windows GUI executable only. Mutually exclusive with a non-nil `Arguments`. |
| `ConfigFile string` | Explicit trusted native configuration filename. Setting it enables configuration processing. |
| `UseDefaultConfig bool` | Enable native configuration with the default `door.cfg` name if no name was given. |
| `EnableLog bool` | Enable the startup log component. `Config.LogFile` separately supports a checked named log. |
| `Port *byte` | Nil leaves selection to native discovery. `new(byte(0))` explicitly selects COM1 even when the drop file specifies another port. |
| `EightBit *bool` | Optional framing default. The drop file may override it. |
| `BeforeInit func(*Settings) error` | Optional startup edit. An error aborts initialization. |
| `Hooks`, `HotKeys` | Install [application callbacks](callbacks.md) and up to 16 operator key actions. |
| `DefaultPersonality`, `DefaultDraw` | Select a built-in or custom fallback. Leave both zero for the standard fallback. |
| `MultiplePersonalities`, `Personalities` | Enable named selection from native configuration and arguments. Registering custom entries also enables it. |

Native help, malformed options, a Windows subsystem mismatch and some fatal
startup failures can terminate the process. Use [Config.RegisterFlags](Config-RegisterFlags.md)
for the portable Go flag parser. Do not pass the same options through both parsers.

## Return value

The session callback error joined with any cleanup error. Cleanup runs on return or panic. Panics caught at native hook boundaries are propagated after session cleanup.

## Errors

Invalid arguments leave the attempt available. Reuse gives `ErrAlreadyInitialized`. After the claim, setup failures match `ErrInitialization` and the underlying cause through `errors.Is`. A failure at that point consumes the attempt.

## Example

Import `github.com/RealDeuce/OpenDoors/v6/go/opendoors` as `od`.
Use this in a function returning `error`.

```go
cfg := od.Config{Program: "Library", Local: true, Silent: true}
setup := od.Setup{
    BeforeInit: func(s *od.Settings) error {
        s.Options.Copyright = "Library BBS"
        return nil
    },
}
return cfg.RunWith(setup, func(d *od.Door) error {
    return d.Println("Welcome to the library")
})
```

## See also

[`Config.Run`](Config-Run.md),
[`Setup.Validate`](Setup-Validate.md),
[`SplitCommandLine`](SplitCommandLine.md),
[`Door.Finish`](Door-Finish.md),
[Operator callbacks](callbacks.md),
[Settings fields](settings.md),
[`od_init`](../api/od_init.md),
[Go errors](index.md#errors)
