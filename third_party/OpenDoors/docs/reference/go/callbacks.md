# Go callbacks and operator displays

Install an `od.Hooks` value through [Config.RunWith](Config-RunWith.md).
This page uses `od` for `github.com/RealDeuce/OpenDoors/v6/go/opendoors`.
Each hook is optional. Leave a function nil to keep the ordinary behavior.
For queued observations that any goroutine can read,
enable `Config.Notifications` and use [Door.DrainNotifications](Door-DrainNotifications.md).

## Lifetime and errors

Native code calls the hook while it is processing an operation. Keep the
hook short. A `Door` call from the hook returns `ErrBusy`. Other goroutines
can queue calls, so waiting for them inside the hook can deadlock. Use the supplied
[HookContext.Settings](HookContext-Settings.md) or
[HookContext.UpdateSettings](HookContext-UpdateSettings.md) to inspect or edit
the suspended session. Hooks can run on different goroutines across
calls. Only use the supplied objects on the callback goroutine, during
that invocation. Copies of the context expire on return. Settings snapshots
remain usable subject to the usual [privacy and handle rules](settings.md).

Most hooks have no error result. Preserve any error in application-owned
state and report it after control returns. A panic caught
by the native callback bridge is re-raised after session cleanup. A panic
is unsuitable for requesting an immediate stop. Native help and fatal
launcher errors can exit the process directly.

## Launcher hooks

These hooks run during startup. Only `Flag`, `Argument`, `ConfigLine` and
`MissingFile` grant the startup editing rules through `*od.HookContext`.

| Hook | When called and what to return |
| --- | --- |
| `Flag(ctx, key) bool` | First chance at an unrecognized native option. The key retains its leading dash or slash. Return true to consume just that argument, false to pass it on. |
| `Argument(ctx, key, value)` | Unknown option after `Flag` declines. The parser joins following non-option words with spaces and keeps up to 79 bytes. |
| `Usage()` | Replaces native command-line help. The parser exits after displaying help. |
| `ConfigLine(ctx, key, value)` | For each nonblank configuration line, after handling any built-in setting. The keyword is uppercase and limited to 32 bytes. Comments are removed, values are trimmed and an absent value is empty. These arguments are decoded from CP437. |
| `MissingFile(ctx) bool` | When launcher discovery fails, return true for local mode. To supply your own record, populate the required connection and caller settings, set `Connection.InfoType` to `od.DropCustom` and return false. With insufficient information, native initialization can exit. |

To read a custom setting from `library.cfg`, capture it during startup and
use it when the door starts. This example belongs in a function returning
`error`.

```go
title := "Library"
setup := od.Setup{
    ConfigFile: "library.cfg",
    Hooks: od.Hooks{
        ConfigLine: func(_ *od.HookContext, key, value string) {
            if key == "LIBRARYTITLE" && value != "" {
                title = value
            }
        },
    },
}
return (od.Config{}).RunWith(setup, func(d *od.Door) error {
    return d.Println(title)
})
```

## Session hooks

| Hook | Behavior |
| --- | --- |
| `Kernel(ctx)` | Called during cooperative servicing, potentially many times in a single wait. Avoid blocking and recursive polling. |
| `LocalInput(ctx, key)` | Observes a local key before it enters the shared queue, after handling operator commands and hotkeys. `key` is a `uint16` IBM key code. |
| `TimeMessage(ctx, text)` | Replaces ordinary display of an inactivity or time-limit warning or expiry message. `text` is a formatted Go string. The kernel still manages expiration. |
| `BeforeChat(ctx) bool` | Return true to allow [Door.Chat](Door-Chat.md), false to cancel it. |
| `AfterChat(ctx)` | Called during chat cleanup after the closing message. |
| `BeforeShell(ctx)`, `AfterShell(ctx)` | Surround the operator’s local command shell. Use [Door.RunProgram](Door-RunProgram.md) to launch a specific program yourself. |
| `BeforeExit(ctx)` | Runs during native shutdown after time accounting, before supported drop-file rewrites and communications closure. Applies to native-initiated shutdown too. |

`Help()` and `Configure()` are Windows GUI commands. They run on the frame
thread and receive no session context. Do not touch the door, native state
or retained callback objects on that thread. Signal the owner and return
promptly. A buffered channel with a nonblocking send can coalesce repeated
requests.

## Operator keys

`Setup.HotKeys` accepts up to 16 `od.HotKey` entries. Supply a unique
nonzero `Key` and a `Run func(*od.HookContext)`. The upper byte is the IBM
scan code and the lower byte is ASCII. For example, Up Arrow is `0x4800`.
Choose codes that do not collide with built-in commands or personality
keys. The table is shared. See [local key bindings](settings.md#keys)
and the [native processing order](../control/customization.md#function-keys).

## Console personalities

On Windows console builds, `Setup.DefaultPersonality` takes an
`od.BuiltinPersonality`. Choose `od.Standard`, `od.OneRow`, `od.PCBoard`,
`od.RemoteAccess` or `od.Wildcat`.
Alternatively set `Setup.DefaultDraw` to an `od.PersonalityFunc` as the
fallback. This leaves seven slots for named `od.Personality` entries.
Each entry needs a printable ASCII `Name` of 1–32 bytes, a `Draw` function,
and zero-based inclusive `Top` and `Bottom` rows from 0 to 24. The rows
specify the region **available to ordinary output**. For example, 0–22
reserves the last two rows of a 25-row screen.

Register entries in `Setup.Personalities` before initialization. Registration
also enables selection by launcher option or configuration. To enable this
for just the built-ins, set `MultiplePersonalities`. To switch during a
call use [Door.SetPersonality](Door-SetPersonality.md) and
[Door.SetStatusLine](Door-SetStatusLine.md).

A `PersonalityFunc` receives `(*od.Console, od.PersonalityOperation)`.
The console expires when the function returns. Local drawing and key helpers
require the bundled Windows console build. Check for `od.ErrUnsupported`
on other builds.

| Operation | Handler responsibility |
| --- | --- |
| `od.InitializePersonality` | Install custom keys with [AddKey](Console-AddKey.md) and set [preferences](Console-UpdateSettings.md). |
| `od.DisplayStatus` through `od.DisplayStatus+7` | Draw the selected line. Subtract `od.DisplayStatus` to get its zero-based number. |
| `od.UpdateStatus` through `od.UpdateStatus+7` | Refresh variable fields. Subtract `od.UpdateStatus` for the number. |
| `od.PersonalityHotKey` | Read `Keys.LastHotKey` through [Settings](Console-Settings.md). Use [RequestUpdate](Console-RequestUpdate.md) when the display needs refreshing. |
| `od.FinalizePersonality` | [RemoveKey](Console-RemoveKey.md) for each registered key and release application state. |

This example implements a single status row on the bundled Windows console.
The callback checks the available drawing area and keeps the first error.
The session callback selects the personality before waiting for input.

```go
var drawErr error
status := od.Personality{
    Name: "Library", Top: 0, Bottom: 23,
    Draw: func(c *od.Console, op od.PersonalityOperation) {
        if drawErr != nil || (op != od.DisplayStatus && op != od.UpdateStatus) {
            return
        }
        bounds, err := c.Bounds()
        if err == nil {
            err = c.SetCursor(bounds.Bottom, 0)
        }
        if err == nil {
            err = c.SetAttribute(0x1f)
        }
        if err == nil {
            err = c.Printf("Library")
        }
        drawErr = err
    },
}
setup := od.Setup{Personalities: []od.Personality{status}}
return (od.Config{}).RunWith(setup, func(d *od.Door) error {
    if err := d.SetPersonality(status.Name); err != nil {
        return err
    }
    if drawErr != nil {
        return drawErr
    }
    _, err := d.ReadKey()
    if err != nil {
        return err
    }
    return drawErr
})
```

Use [Bounds](Console-Bounds.md), [SetCursor](Console-SetCursor.md),
[SetAttribute](Console-SetAttribute.md) and [Printf](Console-Printf.md) for
local text. [ReadCells](Console-ReadCells.md) and [WriteCells](Console-WriteCells.md)
handle blocks. [Age](Console-Age.md) formats a birthday. [StatusText](Console-StatusText.md)
and [SetStatusText](Console-SetStatusText.md) access shared scratch text.
