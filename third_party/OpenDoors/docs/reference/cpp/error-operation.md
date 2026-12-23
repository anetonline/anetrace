# `error::operation` (C++20)

Identify the failed operation.

## Synopsis

```cpp
std::string_view operation() const noexcept;
```

## Description

Catch `const opendoors::error&`. Use `code()` for portable decisions, `operation()`
for context and `native_code()` for a backend diagnostic when available. The textual
diagnostic returned by `what()` is for display. Avoid parsing it for control flow.

## Return value

A `std::string_view` borrowed from the exception. Copy it before the exception is
destroyed.

## Errors

This accessor is `noexcept`. It remains usable after the session has ended.

## Example

Use an active `opendoors::door& door`.

```cpp
try {
    door.poll();
} catch (const opendoors::error& e) {
    auto operation = std::string(e.operation());
    throw;
}
```

## See also

[`error::code`](error-code.md),
[`error::native_code`](error-native_code.md),
[`send_error::accepted`](send_error-accepted.md),
[C++ exceptions](index.md#errors)
