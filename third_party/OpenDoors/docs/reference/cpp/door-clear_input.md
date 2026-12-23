# `door::clear_input` (C++20)

Discard queued input and reset the decoder.

## Synopsis

```cpp
void clear_input();
```

## Description

Clears native type-ahead, any partial UTF-8 character, replayed input and the pending
CR LF pairing state. This affects both local and remote keys. Use it only when losing
already received data is acceptable. Raw reads can recover a saved UTF-8
prefix without clearing the queue.

## Return value

Returns `void` on success.

## Errors

A native queue failure can report `errc::native`. An operation that triggers native
shutdown reports `errc::session_ended`.

## Example

`door` is an active `opendoors::door&`.

```cpp
door.clear_input();
door.print("Press a new key");
door.read_key();
```

## See also

[`door::key_pending`](door-key_pending.md),
[`door::read_event`](door-read_event.md),
[`door::read_raw`](door-read_raw.md),
[`od_clear_keybuffer`](../api/od_clear_keybuffer.md),
[C++ exceptions](index.md#errors)
