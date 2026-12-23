# `output_guard::restore` (C++20)

Finish a suppression scope and report restoration failures.

## Synopsis

```cpp
void restore(std::exception_ptr primary = {});
```

## Description

Call before the door goes out of scope. Only the last active guard
restores the previous setting. Repeated restoration has no effect. If the session has
already ended, no native restore is needed. Passing `std::current_exception()` from a
handler lets the guard retain a primary failure alongside a restoration failure.

## Return value

Returns `void` on success.

## Errors

Re-enabling output runs the kernel and can throw `error`. When a primary exception is
supplied, a second failure produces `cleanup_error`. A successful restore does not
rethrow the primary exception.

## Example

Keep both failures available when cleanup follows an exception.

```cpp
auto quiet = door.suppress_unsolicited_output();
try {
    door.poll();
} catch (...) {
    quiet.restore(std::current_exception());
    throw;
}
quiet.restore();
```

## See also

[`door::suppress_unsolicited_output`](door-suppress_unsolicited_output.md),
[`cleanup_error::application`](cleanup_error-application.md),
[`cleanup_error::cleanup`](cleanup_error-cleanup.md),
[`od_enable_unsolicited_output`](../api/od_enable_unsolicited_output.md),
[C++ exceptions](index.md#errors)
