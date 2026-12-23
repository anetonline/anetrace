# `AsyncDoor`

Use OpenDoors from an asyncio application. The extension includes the
Rust worker in every wheel. No additional Python dependencies are needed.

## Synopsis

```python
async with AsyncDoor(**options) as door:
    await door.println("Your name?")
    name = await door.read_line(40)
```

## Description

`AsyncDoor` takes the [startup keywords](startup.md) of [`Door`](Door.md).
`AsyncDoor.from_args(argv=None, **options)` parses launch options just like
[`Door.from_args`](Door-from_args.md). Both configure the session without
starting a worker. Enter the context once on a running asyncio event loop.
Alternatively, `door = await AsyncDoor.open(**options)` opens the session
directly. In that case use `try` and `finally` to await `door.close()`.

The worker owns a synchronous door. It polls the kernel when idle, so
native timeouts and notifications continue during unrelated awaits.
The first idle error is raised on the next ordinary call or shutdown.
Keep the handle on the same process and event loop. Multiple tasks may
submit operations. Each operation holds exclusive access through its
waits. Finish or cancel pending tasks before leaving the context.

On Unix `host_managed_sighup` defaults to `True` for async sessions.
Arrange signal delivery in the host. Call `AsyncDoor.notify_hangup()`
directly from a listener, even while the worker is waiting for input.
See the [asyncio example](../../guides/python.md#asyncio).

### Awaitable operations

Use `await` for every entry in this table. Durations are `datetime.timedelta`.

| Method | Result and behavior |
| --- | --- |
| `user()`, `system()`, `terminal()` | Copy a `User`, `SystemInfo` or `Terminal` snapshot. |
| `connection()`, `time_remaining()`, `inactivity()` | Read the corresponding [caller and clock values](index.md#caller-and-clock). |
| `elapsed()`, `reset_inactivity()` | Read the session clock or restart its idle timer. |
| `poll()`, `sleep(duration)` | Service the kernel now or delay while the worker continues polling. |
| `drain_notifications()` | Take queued notifications. The application displays intercepted warnings. |
| `print(text)`, `println(text="")`, `clear_screen()` | Display literal text, display a line or clear the screen. |
| `read_event(timeout=None)`, `read_key(timeout=None)` | Wait for an `InputEvent` or `Key`. A finite timeout can return `None`. |
| `read_event_timeout(timeout)`, `read_event_until(deadline)` | Use a relative wait or an absolute deadline measured by `elapsed()`. |
| `poll_event()` | Poll with zero initial wait. Native escape translation can still wait up to 250 ms between bytes. |
| `read_line(max_bytes)` | Read and echo an edited line using the same byte limit and encoding as [`Door.read_line`](Door-read_line.md). |
| `clear_input()` | Discard native type-ahead, partial characters and retained input. |
| `call(work)` | Run `work(sync_door)` on the worker and return its result. |
| `close()`, `finish()`, `hangup()`, `shutdown(code=0, *, hangup=False)` | Return to the BBS or request disconnection. Repeated cleanup is harmless. |

### Cancellation and callbacks

Cancelling a key or event read stops new waits. One native slice may
still finish. The next async read picks up any uncollected event. Waiting
reads use slices of at most 25 requested milliseconds. Cancelling a line
read abandons the partial line and leaves echoed edits on screen.

Use `call` for other synchronous operations. Pass a regular function
that finishes its work on the worker, including any resource scopes.
Return copied data. Keep the synchronous owner and guards on the worker.
A started function runs to completion after cancellation. Use async reads
consistently so a retained event is delivered before later input.

Callbacks run on the worker under the usual [callback rules](startup.md).
Use `loop.call_soon_threadsafe` to signal an asyncio task. Reentering the
door or waiting for another operation on it from a callback can deadlock.

## Return value

Async context entry returns the active `AsyncDoor`. Context exit closes
the session. Commands without a result return `None`.

## Errors

The usual [session errors](index.md#ownership-and-errors) apply. A body
exception and a shutdown failure are preserved in a `BaseExceptionGroup`.
A native timeout returns `None` for timed reads. An asyncio timeout raises
`TimeoutError` and cancels the pending await.

## Example

This coroutine runs a synchronous operation on the worker.

```python
async def report_position(door):
    row, column = await door.call(lambda d: d.cursor)
    await door.println(f"Row {row}, column {column}")
```

## See also

[Asyncio guide](../../guides/python.md#asyncio), [Python API reference](index.md)
