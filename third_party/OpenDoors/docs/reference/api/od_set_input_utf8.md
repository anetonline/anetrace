# `od_set_input_utf8()`

Selects the encoding of remote keyboard input.

## Synopsis

```c
void od_set_input_utf8(BOOL enabled);
```

## Description

Enable UTF-8 decoding with [`TRUE`](../constants/general.md#true).
The default is CP437. BBSDEV.DRP sets this option from its terminal
encoding during [`od_init()`](od_init.md). Call this function after
initialization to override that selection. It can also be used before
initialization and does not start a session.

With UTF-8 enabled, [`od_get_key()`](od_get_key.md) and translated
[`od_get_input()`](od_get_input.md) reads skip malformed input and
characters without a CP437 mapping. [`GETIN_UNICODE`](../constants/input.md#getin_unicode)
preserves all Unicode scalar values. Raw byte reads are always available.
Changing this setting leaves output conversion and local keyboards alone.

## Return value

None.
