# `od_reset_inactivity()`

Starts a fresh caller inactivity interval.

## Synopsis

```c
BOOL od_reset_inactivity(void);
```

## Description

Call [`od_reset_inactivity()`](od_reset_inactivity.md) **before** clearing
[`od_control.od_disable_inactivity`](../control/customization.md#od_disable_inactivity)
after a long operation. The function records the current time as the last
activity and rearms the inactivity warning. It works while inactivity checks
are enabled or disabled and leaves that choice to the door.

The reset keeps the configured
[`od_inactivity`](../control/customization.md#od_inactivity) and
[`od_inactive_warning`](../control/runtime.md#od_inactive_warning) intervals.
It leaves queued input, the caller's remaining session time, and any pending
I/O deadline unchanged. Resetting from an inactivity warning callback starts
a new interval. Once the kernel has begun inactivity shutdown, a reset cannot
cancel it.

## Return value

Returns [`TRUE`](../constants/general.md#true) on success. OpenDoors
initializes automatically if needed. If the session or its input queue is
unavailable, the function returns [`FALSE`](../constants/general.md#false)
and sets [`od_control.od_error`](../control/runtime.md#od_error) to
[`ERR_GENERALFAILURE`](../constants/errors.md#err_generalfailure).

## Example

Save the original setting so the operation respects an existing suspension.

```c
BOOL was_disabled = od_control.od_disable_inactivity;

od_control.od_disable_inactivity = TRUE;
perform_long_operation();
if (!was_disabled && !od_reset_inactivity())
    return FALSE;
od_control.od_disable_inactivity = was_disabled;
```

## See also

[`od_kernel()`](od_kernel.md), [`od_send()`](od_send.md)
