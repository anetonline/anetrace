# `od_set_telnet_binary_fallback()`

Sets the initial BINARY directions for an inherited Telnet connection on
Windows and Unix-like systems.

## Synopsis

```c
BOOL od_set_telnet_binary_fallback(BOOL receive, BOOL transmit);
```

## Description

Call before [`od_init()`](od_init.md) or any operation that starts OpenDoors.
Set `receive` for binary data from the client and `transmit` for binary data
to the client. Both flags describe what the BBS has already negotiated.
This call leaves the transport selection and process environment unchanged.

The last successful call or valid `-TELNETBINARY` option wins. Either takes
precedence over `OPENDOORS_TELNET_BINARY`, even if both flags are false.
A valid peer STATUS report replaces the fallback in both directions.
See [Telnet connections](../../guides/terminal-screen.md#telnet-connections)
for framing rules.

## Return value

Returns [`TRUE`](../constants/general.md#true) if the setting was recorded.
After initialization starts, returns [`FALSE`](../constants/general.md#false),
sets [`ERR_GENERALFAILURE`](../constants/errors.md#err_generalfailure)
and leaves the setting unchanged.

## Example

```c
/* The BBS agreed to accept binary data from the client only. */
if(!od_set_telnet_binary_fallback(TRUE, FALSE))
   return 1;
od_init();
```

## See also

[`od_get_telnet_binary()`](od_get_telnet_binary.md),
[`od_parse_cmd_line()`](od_parse_cmd_line.md)
