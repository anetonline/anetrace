# `od_enable_unsolicited_output()`

Defers or resumes OpenDoors warnings and operator interruptions.

## Synopsis

```c
BOOL od_enable_unsolicited_output(BOOL bEnable);
```

## Return value

Returns the **previous setting**. Output is enabled by default. Save the
result and restore it on every path out of a transfer so nested operations
respect the outer caller's setting.

OpenDoors initializes automatically if needed. If the session is unavailable,
the function returns [`FALSE`](../constants/general.md#false) and sets
[`od_control.od_error`](../control/runtime.md#od_error) to
[`ERR_GENERALFAILURE`](../constants/errors.md#err_generalfailure).

## Description

Pass [`FALSE`](../constants/general.md#false) before opening a protocol
sequence. The door can still call [`od_send()`](od_send.md), display text,
and read input. Keep the setting in effect through the final byte of the
closing sequence, including retries and error cleanup.

Switching back to [`TRUE`](../constants/general.md#true) runs the
[`od_kernel()`](od_kernel.md) processing loop. Restoring a disabled setting
leaves pending work in place. If the kernel is already running, its usual
recursion guard applies.

| Event while output is disabled | What happens |
| --- | --- |
| Inactivity warning | OpenDoors checks again on resume. New input or a timer reset can make the warning unnecessary. |
| Session time warning | OpenDoors reports the current minutes remaining if the caller is still in the warning period. |
| Operator chat request | Chat waits until output resumes. A second toggle cancels a pending request. |
| Operator shell hotkey | Repeated requests result in one shell invocation on resume. |
| Carrier loss, forced exit, or timeout | Normal shutdown rules apply immediately. OpenDoors omits the expiration message while output is disabled. |

Resuming can enter chat or run a shell before the function returns.
Warnings use the current
[`od_control.od_time_msg_func`](../control/customization.md#od_time_msg_func)
callback when installed. Other application callbacks, including
[`od_control.od_ker_exec`](../control/customization.md#od_ker_exec), still
run and can write to the caller. The door is responsible for that output.

Inactivity checks remain enabled unless the door suspends them separately.
For long uploads, see [`od_reset_inactivity()`](od_reset_inactivity.md).

## Example

```c
BOOL saved = od_enable_unsolicited_output(FALSE);
int result = transfer_file();

/* Finish the protocol exchange even if the transfer failed. */
close_protocol_sequence();
od_enable_unsolicited_output(saved);
return result;
```
