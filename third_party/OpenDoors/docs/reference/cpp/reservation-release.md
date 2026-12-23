# `reservation::release` (C++20)

Relinquish a ticket and check the release result.

## Synopsis

```cpp
void release(std::exception_ptr primary = {});
```

## Description

Flush and close protected files before calling this method. It invalidates the guard’s
claim. Repeating the call or destroying the released guard does not release a
subsequent ticket. If the session is already closed, native shutdown has taken over
cleanup. Use `std::current_exception()` during exception handling to preserve a
primary failure.

## Return value

Returns `void` on success.

## Errors

Native release failure throws `error`. A release failure
with a primary exception throws `cleanup_error` holding both. A successful release
leaves rethrowing the primary exception to the caller. The destructor alone suppresses
errors.

## Example

Include `<fstream>`. The stream goes out of scope before the handler releases the
lock. Time literals use `std::chrono_literals`.

```cpp
auto lock = door.reserve("Scores", 2s);
try {
    std::ofstream out;
    out.exceptions(std::ios::failbit | std::ios::badbit);
    out.open("scores.txt", std::ios::app);
    out << "42\n";
    out.close();
} catch (...) {
    lock.release(std::current_exception());
    throw;
}
lock.release();
```

## See also

[`door::reserve`](door-reserve.md),
[`cleanup_error::application`](cleanup_error-application.md),
[`cleanup_error::cleanup`](cleanup_error-cleanup.md),
[`od_reserve_end`](../api/od_reserve_end.md),
[C++ exceptions](index.md#errors)
