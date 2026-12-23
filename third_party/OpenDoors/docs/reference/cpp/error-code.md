# `error::code` (C++20)

Classify an OpenDoors exception.

## Synopsis

```cpp
errc code() const noexcept;
```

## Description

Catch `const opendoors::error&`. Use `code()` for portable decisions, `operation()`
for context and `native_code()` for a backend diagnostic when available. The textual
diagnostic returned by `what()` is for display. Avoid parsing it for control flow.

## Return value

An `errc` value. The category remains available even without a native diagnostic.

## Errors

This accessor is `noexcept`. It remains usable after the session has ended.

## Example

Use an active `opendoors::door& door`.

```cpp
try {
    door.poll();
} catch (const opendoors::error& e) {
    if (e.code() == opendoors::errc::session_ended) return;
    throw;
}
```

## See also

[`error::native_code`](error-native_code.md),
[`error::operation`](error-operation.md),
[`send_error::accepted`](send_error-accepted.md),
[C++ exceptions](index.md#errors)
