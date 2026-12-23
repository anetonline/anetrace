# `error::native_code` (C++20)

Inspect the optional toolkit diagnostic.

## Synopsis

```cpp
std::optional<int> native_code() const noexcept;
```

## Description

Catch `const opendoors::error&`. Use `code()` for portable decisions, `operation()`
for context and `native_code()` for a backend diagnostic when available. Consult the
[native codes](../constants/errors.md) when investigating a failure. Validation can
fail before a native call.

## Return value

An optional integer. A present zero and a missing diagnostic are distinct.

## Errors

This accessor is `noexcept`. It remains usable after the session has ended.

## Example

Use an active `opendoors::door& door`. Include `<iostream>`.

```cpp
try {
    door.poll();
} catch (const opendoors::error& e) {
    if (auto value = e.native_code()) std::cerr << *value << "\n";
    throw;
}
```

## See also

[`error::code`](error-code.md),
[`error::operation`](error-operation.md),
[`send_error::accepted`](send_error-accepted.md),
[C++ exceptions](index.md#errors)
