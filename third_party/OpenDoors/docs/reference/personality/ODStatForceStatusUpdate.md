# `ODStatForceStatusUpdate()`

Requests an immediate incremental update of the active personality display.

## Synopsis

```c
void ODStatForceStatusUpdate(void);
```

The helper sets an update flag and calls [`od_kernel()`](../api/od_kernel.md).
If the kernel is already active, the recursive call returns immediately.
The next status check consumes the flag and invokes the current
[`PEROP_UPDATE*`](../constants/components.md#personality-procedure-operations)
operation if the display is enabled and visible. A request made during
an update therefore waits for a later kernel pass.

Use [`od_control.od_update_status_now`](../control/runtime.md) when a complete
redraw is required because part of the status display may have been
overwritten.
