# Python startup options and callbacks

[Door](Door.md) · [Door.from_args](Door-from_args.md) · [Types and fields](types.md) · [Operations](operations.md)

Pass the following keyword arguments directly to either constructor, in addition
to the [common settings](index.md#door-configuration). Omit settings you want the
launcher or toolkit to supply. Opening the context performs native validation.
Unknown options raise `TypeError`. Use a fresh process for every caller.

## Program and connection

| Keyword | Value and effect |
| --- | --- |
| `copyright` | Program notice up to 39 CP437 bytes. Read it back with [program_info](Door-program_info.md). |
| `legacy` | [LegacySettings](types.md#legacysettings) for registration, copyright, key latency and swapping. [Limits and compatibility](Door-legacy.md). |
| `window` | Windows [WindowOptions](types.md#windowoptions). Supply a show mode or command and an optional built-in icon, nonzero resource ID or nonempty resource name. Unix raises `Unsupported`. |
| `socket` | Connected TCP `socket.socket`. Start directly with 60 minutes and no drop file. |
| `serial_handle` | Open binary file with a duplex Unix descriptor or a Windows serial device. The Unix descriptor used by OpenDoors must be below 1024. |
| `serial` | [SerialOptions](types.md#serialoptions) with address, IRQ 0–14, flow, queue sizes, FIFO trigger and driver flags. Zero selects defaults. UART and FOSSIL hardware options are historical on Unix and Windows. |
| [`port`](../control/connection.md#port) | Explicit zero-based serial port, 0–255. Zero overrides the record with COM1. A number alone does not open a device. |
| [`baud`](../control/connection.md#baud) | Unsigned 32-bit locked rate. Zero leaves selection to V6. One is reserved for transports without a serial rate. |
| `connect_speed` | Initial peer rate in bits per second. Zero uses the line rate. A launcher record can override it. |
| `eight_bit` | Boolean framing default, independent of encoding and Telnet negotiation. |
| `disable_dtr_command` | Modem command of at most 39 CP437 bytes. Empty selects the startup default. |

Choose only one of `local=True`, `drop`, `socket` and `serial_handle`. The
extension duplicates an explicitly supplied endpoint at context entry and
closes the duplicate during cleanup. Keep the original open until entry
succeeds. Both descriptors share connection state, including disconnects.
Avoid simultaneous reads or buffered I/O on the original. Normal drop-file
launches still need an inherited handle.

```python
from opendoors import Door

# The hosting process has already accepted this caller.
with Door(socket=stream, silent=True, name="Welcome") as door:
    door.println("Welcome!")
```

## Configuration files

| Keyword | Value and effect |
| --- | --- |
| [`config_file`](../compatibility.md) | Off by default. True tries optional door.cfg. A path requires that file, with a second attempt using the basename. Supply 1–65,535 native bytes without NUL, ASCII on Windows. |
| `config_keywords` | Mapping from [ConfigKeyword](types.md#configkeyword) members to new built-in keyword spellings. |
| `custom_lines` | Mapping from [CustomLine](types.md#customline) members to new CustomFileLine value spellings. The configuration file determines record order. |
| `on_config_line` | Callable receiving two strings, the uppercased keyword and the remaining value, after built-in handling of each nonblank line. Comments and surrounding whitespace are removed. Keywords are truncated to 32 bytes. Text uses CP437. |

Use trusted [configuration files](../../guides/configuration.md). They can
change the working directory, drop format and transport. A missing required
file can terminate the process. Override names take up to 32 CP437 bytes.
Spaces, tabs, line breaks, semicolons and NUL are invalid. An empty override
restores the default. Choose distinct spellings because V6 processes every match.

```python
from opendoors import ConfigKeyword, Door

settings = {}
with Door.from_args(config_file=True, on_config_line=settings.__setitem__,
                    config_keywords={ConfigKeyword.SYSTEM_NAME: "Board"}) as door:
    door.println(settings.get("GREETING", "Welcome"))
```

## Native command lines

Use [from_args](Door-from_args.md) for portable switches. To opt into the
[full V6 parser](../api/od_parse_cmd_line.md#recognized-options), choose one
argument source below. Native processing follows startup defaults and precedes
configuration and drop-file processing. It can exit the process on help,
missing values and subsystem mismatches. Use trusted launch arguments. Omit
the executable name. Argument bytes cannot contain NUL.

| Keyword | Value and effect |
| --- | --- |
| `native_args` | Sequence of strings, native Unix or ASCII Windows console arguments. |
| `native_byte_args` | Sequence of pre-encoded narrow byte strings. |
| `win_main_args` | Original narrow Windows GUI command tail as bytes. Unsupported on Unix. Invoking this from a Windows console program can terminate it. |
| `on_native_flag` | Callable receiving an unknown CP437 option including its prefix. Return True to consume the flag without a value. |
| `on_native_option` | Callable receiving the unknown option and its joined value as CP437 strings. |
| `native_help` | Replacement CP437 help text. Native text help exits with status 1. |
| `on_native_help` | No-argument callback taking precedence over text help. V6 exits with status 0 on return, before deferred exceptions can be raised. |

Enable [`config_file`](../compatibility.md) for the native configuration switch to
load a file.
Use the direct endpoint keywords for existing transports. Native handle
overrides must match the library-owned duplicate and cannot adopt another
descriptor. For tokenization alone see
[split_command_line](resources.md#split_command_line).

```python
import sys
from opendoors import Door

options = {}
with Door(native_args=sys.argv[1:], on_native_option=options.__setitem__) as door:
    door.println(options.get("-greeting", "Hello"))
```

## Session and display

| Keyword | Value and effect |
| --- | --- |
| `inactivity` | [Inactivity](Door-inactivity.md) applied after initialization. Supply whole seconds. Set the desired warning explicitly. |
| `graphics` | [Graphics](types.md#graphics) with ANSI, AVATAR and RIP defaults for sessions without a record. |
| `session_policy` | [SessionPolicy](Door-session_policy.md) applied after startup, including paging, keyboard and display settings. |
| `exit_policy` | [ExitPolicy](Door-exit_policy.md) with optional exit levels. Automatic process termination bypasses Python cleanup. |
| `host_managed_sighup` | Set to `True` on Unix to receive `SIGHUP` yourself. Forward it with [`Door.notify_hangup`](Door-notify_hangup.md). Defaults to `False`. |
| `features` | Mapping from [Feature](types.md#feature) to Boolean. Startup allows all switches. Only a [subset](Door-set_feature_enabled.md) can change later. |
| `input_capacity` | Usable event count 1–65,534. Default 255. |
| `logging_enabled` | Boolean permission to log. Enabling alone does not open a file. |
| `deferred_log_file` | Log path up to 79 bytes, opened on [open_log](Door-open_log.md) or the first entry. Mutually exclusive with `log_file`. |
| `color_names` | Map [ColorWord](types.md#colorword) members to names up to 32 CP437 bytes for parsing and marked-up output. |
| `display_style` | [DisplayStyle](types.md#displaystyle) with built-in attributes and frame glyphs. |
| `prompts` | Map [message selectors](resources.md#prompt) to text. Use the [template rules](services.md#messages-and-templates), especially for startup log records. |

## Operator callbacks

Supply callables as keywords. A missing callback preserves native handling.
Callbacks run synchronously. Keep them short, avoid blocking and never call
the door from a native hook. Capture a [ChatControl](resources.md#chatcontrol)
before entering chat to stop it from a callback. Use a queue for work to
perform later. See [notifications](services.md#notifications) for queued
observation without Python hooks.

| Keyword | Arguments and return |
| --- | --- |
| `before_exit` | No arguments. Runs as shutdown starts. |
| `before_chat` | No arguments. Return `ChatDecision.ENTER` or `ChatDecision.CANCEL`. Failure cancels entry. |
| `after_chat` | No arguments. Also runs after cancellation. |
| `before_shell`, `after_shell` | No arguments. Run around the operator shell. |
| `kernel` | No arguments. Runs during cooperative processing. |
| `help`, `configure` | No arguments. Windows frame commands run on the frame thread when that interface is available. |
| `missing_file` | No arguments. Return `MissingFile.CONTINUE` for normal processing, `MissingFile.LOCAL` for local login or [CustomLogin](types.md#customlogin) for application data without native rewrite. A failure requests local startup and is raised at entry if startup returns. |
| `local_input` | One [OperatorKey](types.md#operatorkey) before ordinary delivery of unconsumed local input. |
| `time_message` | One formatted warning string. The application becomes responsible for displaying it. |
| `multiple_personalities` | Boolean enabling configured selection on Windows consoles. |
| [`default_personality`](../compatibility.md) | A [Personality](types.md#personality) or registered name as fallback. A successful configured selection wins. |
| `personalities` | Sequence of [ConsolePersonality](types.md#consolepersonality) definitions for a classic Windows console. |

Unless a result is specified, return `None`. The first exception is saved
until [check_callbacks](Door-check_callbacks.md), startup completion or
shutdown. Fatal native exits can prevent delivery. A failing menu callback
in [edit_multiline](Door-edit_multiline.md) follows that editor’s separate
rules.

Register up to seven distinct ASCII names, each 1–32 bytes. Case-insensitive
comparison includes built-in names. Reserve inclusive rows 0–24 for ordinary
output. Select the registered name after startup to apply its row limits.
Unix rejects personality registration and selection. The handler receives
`(event, value, panel)`. The value is a status line for DISPLAY and UPDATE,
a key for HOTKEY, and `None` for INITIALIZE and DEINITIALIZE. Only use
[panel methods](resources.md#personalitycontext) inside this call.

```python
from opendoors import ChatDecision, Door

messages = []
with Door.from_args(before_chat=lambda: ChatDecision.CANCEL,
                    after_chat=lambda: messages.append("Chat request handled")) as door:
    door.poll()
    door.check_callbacks()
    for message in messages:
        door.println(message)
```
