# `od_get_answer()`

Waits for the user to select one of a specified set of keys.

## Synopsis

```c
char od_get_answer(const char *pszOptions);
```

## Description

`pszOptions` points to a null-terminated string containing every acceptable
one-byte response. [`od_get_answer()`](od_get_answer.md) waits until the user
presses one of those keys and ignores all other input.

Matching is not case-sensitive, but the function returns the character in the
form in which it appears in `pszOptions`. For example:

```c
od_get_answer("YN");
```

returns `Y` for either `y` or `Y`, while:

```c
od_get_answer("yn");
```

returns `y` for either form. Include carriage return (`\r`) to accept Enter.
The key reader discards line feed (`\n`), so it can never match. This example
accepts the letters `A`, `B`, `C`, and `Z`, space, the digits 1 through 3, or Enter.

```c
od_get_answer("ABC 123\rZ");
```

Input is obtained through [`od_get_key()`](od_get_key.md), so remote input and
an enabled local keyboard are both accepted, and OpenDoors continues its normal
kernel processing while waiting.

`pszOptions` must be non-null and contain at least one byte other than line feed.

## Return value

The function returns the matching byte from `pszOptions`, or zero if the
session ends or Unix standard input ends without a matching key.
A null pointer, an empty string or a string of only line feeds
sets [`od_control.od_error`](../control/runtime.md#od_error) to
[`ERR_PARAMETER`](../constants/errors.md#err_parameter) and returns zero
without waiting for a key.

## See also

[`od_get_key()`](od_get_key.md), [`od_hotkey_menu()`](od_hotkey_menu.md)
