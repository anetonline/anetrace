# `ODScrnPrintf()`

Formats text on the local console screen.

## Synopsis

```c
INT ODScrnPrintf(char *pszFormat, ...);
```

Formatting follows `printf()` conventions. The result is displayed with the
current local attribute and is not sent to the remote caller. The function returns
the formatted length on success or `-1` if formatting or allocation fails.
