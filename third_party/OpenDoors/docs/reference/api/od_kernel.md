# `od_kernel()`

Performs OpenDoors' periodic session processing.

## Synopsis

```c
void od_kernel(void);
```

## Description

OpenDoors services the kernel cooperatively on all platforms. Many functions
call [`od_kernel()`](od_kernel.md) internally. Call it directly during
computations, polling loops or waits that can run for more than about a
second without another OpenDoors call.

A recursive call while the kernel is active returns immediately. Otherwise,
the active session invokes [`od_control.od_ker_exec`](../control/customization.md#od_ker_exec)
if installed, before processing input and timers.

Periodic processing includes the following tasks when applicable.

- reading available remote bytes into the common input queue;
- checking carrier detect unless
  [`DIS_CARRIERDETECT`](../constants/session.md#dis_carrierdetect) is set;
- processing enabled local keyboard input, sysop command keys, custom hot
  keys, chat, and DOS shell requests;
- updating or redrawing the local personality status line as required;
- deducting elapsed minutes from
  [`od_control.user_timelimit`](../control/caller.md#user_timelimit), issuing
  time warnings, and enforcing the session time limit; and
- issuing inactivity warnings and enforcing the configured inactivity limit.

Carrier loss, a sysop termination key, an expired time limit, or an inactivity
timeout can cause the normal OpenDoors shutdown path to terminate the door from
inside this function. Delaying kernel calls therefore delays detection of those
conditions and the handling of local keys; it does not disable them.

The Windows GUI queues operator commands for the application to process.
Use [`od_enable_unsolicited_output()`](od_enable_unsolicited_output.md) to
defer warnings and operator chat or shell requests during a transfer.

## Return value

This function returns no value. It may terminate the session when an enabled
connection, time-limit, inactivity, or sysop policy requires shutdown.

## Example

The following structure services OpenDoors while a lengthy operation is split
into individual units:

```c
for(item = 0; item < item_count; ++item)
{
    process_one_item(item);
    od_kernel();
}
```

## See also

[`od_sleep()`](od_sleep.md), [`od_carrier()`](od_carrier.md),
[Session lifecycle](../../guides/session-lifecycle.md)
