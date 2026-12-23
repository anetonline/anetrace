# `door_builder::callbacks` (C++20)

Install application callbacks for the session.

## Synopsis

```cpp
door_builder& callbacks(hooks value);
```

## Description

Supply a `hooks` value. Each member is a `std::function` with the signature below.
Leave unused members empty. Another call replaces the whole set. Keep referenced
captures alive through shutdown. Copy any byte views you need after a callback
returns.

| Member | Signature | When to use it |
| --- | --- | --- |
| `no_file` | `void(startup_fields&)` | Supply missing launcher data or select local operation. |
| `before_exit` | `void(exit_fields&)` | Inspect or amend the record before writeback. |
| `config`, `command` | `void(std::string_view, std::string_view)` | Handle a keyword and its options. |
| `command_flag` | `bool(std::string_view)` | Return true for a flag without a value. |
| `command_help` | `void()` | Provide launcher help. |
| `before_chat`, `after_chat` | `void()` | Observe entry to or return from chat. |
| `before_shell`, `after_shell` | `void()` | Observe the operator shell. |
| `kernel` | `void()` | Do brief work during kernel processing. |
| `local_input` | `void(int)` | Observe an operator key code. |
| `time_message` | `void(std::string_view)` | Handle a CP437 warning in place of the normal display. |
| `configure`, `help` | `void()` | Signal work from the Windows frame thread. |

Avoid reentering the session. In particular, never touch the door or native state
from the frame thread. The startup and exit references are valid only during their
callbacks. Queued notifications can coexist with the hooks.

## Return value

Returns the same `door_builder&` for chaining.

## Errors

The binding catches exceptions before they cross the C boundary. It rethrows
the first pending exception when the application next checks session state,
usually as the native call returns. A native parser path that exits the process
cannot return an exception to the caller.

## Example

Use `opendoors` names before opening the door.

```cpp
hooks h;
h.no_file = [](startup_fields& record) {
    record.set(fields::force_local, true);
};
auto builder = door::builder().callbacks(h).notifications();
```

## See also

[`startup_fields::custom`](startup_fields-custom.md),
[`exit_fields::set`](exit_fields-set.md),
[`door_builder::hotkey`](door_builder-hotkey.md),
[`door_builder::notifications`](door_builder-notifications.md),
[C++ exceptions](index.md#errors)
