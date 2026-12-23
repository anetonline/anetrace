# `od_send()`

Sends a counted block to the remote caller and reports progress.

## Synopsis

```c
tODSendResult od_send(const void *pBuffer, INT nSize, INT *pnSent,
    tODMilliSec TimeToWait);
```

## Return value

Always check the [result](../types.md#todsendresult) explicitly. The error
value is negative and tests as true in C.

| Result | Meaning |
| --- | --- |
| `OD_SEND_OK` | The transport accepted all `nSize` input bytes. |
| `OD_SEND_TIMEOUT` | The wait ended with part or all of the buffer still outstanding. Resume at `pBuffer + *pnSent` using byte arithmetic. |
| `OD_SEND_ERROR` | Stop sending and inspect [`od_control.od_error`](../control/runtime.md#od_error). |

`pnSent` is required. It receives the number of complete input bytes accepted
during **this call**, including on timeout or error. A count of zero is
possible. Acceptance can mean queuing in a driver or in the operating system.
Only the receiving application can confirm delivery.

## Description

Pass a nonnegative byte count and a buffer readable for that many bytes.
A zero count succeeds in a remote session and allows a null buffer. Split
large streams into blocks that fit in [`INT`](../types.md#int) on the target.

Supply bytes already encoded for the caller. Embedded nulls are allowed.
This is the only public remote output function that bypasses
[`od_cp437_to_utf8_out`](../control/connection.md#od_cp437_to_utf8_out)
conversion when enabled. There is no local echo, terminal emulation, or
formatting. See [Character translation](../../guides/terminal-screen.md#character-translation)
for the corresponding receive options.

On [Telnet connections](../../guides/terminal-screen.md#telnet-connections),
OpenDoors always doubles IAC. With transmit BINARY enabled, all other bytes
pass through unchanged. In NVT mode, a lone carriage return becomes CR NUL.
Keep CR LF together in the same input block in NVT mode.
After a timeout, pass the exact unsent suffix back to this function before
starting another stream. OpenDoors remembers a partially written Telnet
escape and counts its input byte only when the escape is complete.

`TimeToWait` is a single millisecond budget for the entire block. Partial
writes do not restart it. Zero requests one immediate attempt.
[`OD_NO_TIMEOUT`](../constants/general.md#od_no_timeout) allows indefinite
retries. OpenDoors continues to service carrier detection, inactivity, and
session time limits during retries. Normal shutdown rules still apply.
To keep OpenDoors warnings and operator chat or shell requests from
interrupting a protocol exchange, call
[`od_enable_unsolicited_output()`](od_enable_unsolicited_output.md) before
the first block. Restore the previous setting after sending the closing
sequence. Application callbacks can still produce output.

The timeout controls retries. Timer resolution (about 55 ms on DOS),
scheduling, callbacks, and a synchronous driver call can delay return.
On Unix and Windows, OpenDoors puts [inherited sockets](../../guides/terminal-screen.md#socket-output)
in nonblocking mode during initialization and leaves them in that mode
on exit. Windows serial writes temporarily use a one-millisecond driver
timeout. Unix stdio writes temporarily enable nonblocking mode where needed.

For Unix standard I/O, a broken pipe during the stdout flush or counted
write returns `OD_SEND_ERROR` with the number of bytes accepted from this
block. OpenDoors suppresses the new `SIGPIPE` and preserves any signal
already pending. It leaves the host's signal disposition and mask intact.

The C library may retain earlier buffered stdout data after a failed flush.
OpenDoors does not discard that data. The host should redirect or otherwise
recover stdout before flushing it again, including during process exit.
Such later flushes use the host's normal signal policy.

| Error | Cause |
| --- | --- |
| [`ERR_PARAMETER`](../constants/errors.md#err_parameter) | Missing count pointer, negative size, or missing nonempty buffer. |
| [`ERR_NOREMOTE`](../constants/errors.md#err_noremote) | Local session. |
| [`ERR_UNSUPPORTED`](../constants/errors.md#err_unsupported) | The transport lacks counted writes, including the legacy Door32 DLL. A socket passed through DOOR32.SYS supports this function. |
| [`ERR_GENERALFAILURE`](../constants/errors.md#err_generalfailure) | Session ended, transport failure, or invalid continuation of a split Telnet escape. |

## Example

This helper gives each attempt up to one second. The caller owns the offset
and can decide whether to continue after each timeout.

```c
tODSendResult send_block(const BYTE *block, INT size, INT *offset)
{
    INT sent;
    tODSendResult result;

    result = od_send(block + *offset, size - *offset, &sent, 1000);
    *offset += sent;
    return result;
}
```

Initialize `*offset` to zero for each new block. Keep the block unchanged
and call the helper again on `OD_SEND_TIMEOUT`. Advance to the next block
only on `OD_SEND_OK`.

## See also

[`od_disp()`](od_disp.md), [`od_get_input()`](od_get_input.md),
[`od_kernel()`](od_kernel.md)
