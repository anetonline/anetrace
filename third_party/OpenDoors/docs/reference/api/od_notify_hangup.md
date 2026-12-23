# `od_notify_hangup()`

Report a Unix standard I/O hangup from a signal handler or another thread.

## Synopsis

```c
void od_notify_hangup(void);
```

Available on Unix only.

## Description

This async-signal-safe function sets a lock-free flag. It can run before
initialization or while another thread is inside OpenDoors. Repeated calls
have the same effect. The flag stays set for the life of the process.

The next standard I/O [carrier check](od_carrier.md) reports disconnection
even if the peer has left the input descriptor open. This includes Unix
serial descriptors using the standard I/O method. A forced-local session
using standard I/O with a nonzero baud rate can also shut down on a hangup,
even though ordinary end of input leaves that session open for output.
Socket transports and local sessions with a zero baud rate are unaffected.

The call does not wake a blocked system call, invoke callbacks, or initiate
shutdown. Keep servicing the
[cooperative kernel](od_kernel.md). With automatic carrier detection enabled,
the kernel handles the loss. With
[`DIS_CARRIERDETECT`](../constants/session.md#dis_carrierdetect) set,
check [`od_carrier()`](od_carrier.md) yourself between bounded waits.

### Threaded applications

Set [`DIS_SIGHUP`](../constants/session.md#dis_sighup) in
[`od_control.od_disable`](../control/customization.md#od_disable) before
initialization. This leaves delivery to the host. The default single-threaded
path uses `sigprocmask` and `sigpending`. Serializing calls alone cannot
prevent another thread from receiving a process-directed signal.

Choose one delivery path before starting the door.

- Install a `sigaction` handler and leave `SIGHUP` unblocked on at least
  one thread. The handler should only report the hangup.
- Alternatively, block `SIGHUP` with `pthread_sigmask` before creating
  threads so they inherit the mask. Keep it blocked on every thread and
  have a listener call `sigwait`. On receipt, call this function directly.
- If the runtime manages signals, use its signal delivery facility and
  forward the notification from ordinary application code.

Never take the session lock to report a hangup. Continue to serialize all
other OpenDoors access. Stop forwarding signals before unloading the library.

## Return value

None.

## Example

Install the handler during startup, before creating worker threads. This
example assumes the initial thread has `SIGHUP` unblocked.

```c
#include <signal.h>
#include <OpenDoor.h>

static void on_hangup(int signo)
{
   (void)signo;
   od_notify_hangup();
}

int main(void)
{
   struct sigaction action = {0};
   action.sa_handler = on_hangup;
   sigemptyset(&action.sa_mask);
   if(sigaction(SIGHUP, &action, NULL) == -1)
      return 1;
   od_control.od_disable |= DIS_SIGHUP;
   od_init();
   /* Run the door and service the kernel here. */
   od_exit(0, FALSE);
   return 0;
}
```

## See also

[`od_carrier()`](od_carrier.md), [`od_kernel()`](od_kernel.md),
[Session lifecycle](../../guides/session-lifecycle.md)
