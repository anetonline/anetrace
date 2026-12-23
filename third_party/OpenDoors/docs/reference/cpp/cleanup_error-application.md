# `cleanup_error::application` (C++20)

Recover the original exception.

## Synopsis

```cpp
std::exception_ptr application() const noexcept;
```

## Description

The wrapper throws `cleanup_error` when an operation and its cleanup both fail.
`application()` records the primary failure. `cleanup()` records the failure while
finishing a session, releasing a reservation or restoring output. Store the exception
pointers if reporting must wait.

## Return value

A `std::exception_ptr` for the primary failure.

## Errors

This accessor is `noexcept`. `std::rethrow_exception` rethrows the stored exception
with its original type.

## Example

```cpp
try {
    opendoors::door::builder().run([](opendoors::door& d) { d.poll(); });
} catch (const opendoors::cleanup_error& e) {
    std::rethrow_exception(e.application());
}
```

## See also

[`cleanup_error::cleanup`](cleanup_error-cleanup.md),
[`door_builder::run`](door_builder-run.md),
[`reservation::release`](reservation-release.md),
[`output_guard::restore`](output_guard-restore.md),
[C++ exceptions](index.md#errors)
