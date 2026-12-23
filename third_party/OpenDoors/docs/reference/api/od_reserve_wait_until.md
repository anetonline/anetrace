# `od_reserve_wait_until()`

Waits for a named reservation until an absolute session-time deadline.

## Synopsis

```c
tODReserveResult od_reserve_wait_until(DWORD dwSeconds,
    WORD wMilliseconds);
```

## Description

The deadline uses the same zero-based session clock returned by
[`od_get_time()`](od_get_time.md); `wMilliseconds` must be from 0 through 999.
An acquired request returns `OD_RESERVE_ACQUIRED` even if the deadline
has passed. For a pending request, reaching the deadline returns
`OD_RESERVE_PENDING` without another scan or loss of queue position.
An invalid millisecond value or a missing active request returns
`OD_RESERVE_ERROR` and sets [`ERR_PARAMETER`](../constants/errors.md#err_parameter).

The acquired, pending, and error states have the same meanings as for
[`od_reserve_wait()`](od_reserve_wait.md).

## See also

[`od_reserve_request()`](od_reserve_request.md),
[`od_reserve_end()`](od_reserve_end.md),
[`od_get_time()`](od_get_time.md)
