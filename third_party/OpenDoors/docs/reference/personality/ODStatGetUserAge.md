# `ODStatGetUserAge()`

Formats the current caller's age for a personality display.

## Synopsis

```c
void ODStatGetUserAge(char *pszAge);
```

OpenDoors calculates age from [`od_control.user_birthday`](../control/caller.md#user_birthday)
for RemoteAccess 2.x `EXITINFO.BBS` and Wildcat `DOOR.SYS` records.
It uses the local date and a two-digit birth year. Other formats and
birthdays that fail the format checks produce `"?"`. The destination must have room for the result and its
terminating null byte.
