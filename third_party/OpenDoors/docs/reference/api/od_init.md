# `od_init()`

To initialize OpenDoors activities

## Synopsis

```c
void od_init(void);
```

## Return value

N/A

## Description

This function initializes OpenDoors. It must be called explicitly if the
application needs caller or system information before calling another function
which performs initialization. Otherwise, most OpenDoors functions call
[`od_init()`](od_init.md) automatically when first used. A later explicit call returns
without repeating initialization while the session is active. Once shutdown
is pending or complete, another call sets
[`ERR_GENERALFAILURE`](../constants/errors.md#err_generalfailure) and returns.

The settings which control initialization must be assigned first. In
particular, call [`od_parse_cmd_line()`](od_parse_cmd_line.md) before
initialization, and register custom console personalities with
[`od_add_personality()`](od_add_personality.md) before initialization. The
pure command-line allocation helpers
[`od_split_cmd_line()`](od_split_cmd_line.md) and
[`od_free_split_cmd_line()`](od_free_split_cmd_line.md) may also be used at
that time. [`od_control_get()`](od_control_get.md) merely returns the address of
[`od_control`](../control/index.md) and does not initialize OpenDoors.

[`od_init()`](od_init.md) supplies defaults for unset program strings, color names,
configuration keywords, prompts, colors and other customization fields. It
then enables personality selection where supported and runs the selected
configuration component. Normal initialization allocates the input queue,
resolves the caller and connection settings, establishes communications,
prepares the screen and starts the cooperative kernel. Status personality
selection and automatic log opening follow. The individual
[`od_control`](../control/index.md) field descriptions identify which defaults
are unconditional, which preserve a value supplied by the application, and
which depend upon a particular door-information format.

The [`od_init()`](od_init.md) function searches for door information at the location in
[`od_control.info_path`](../control/connection.md#info_path). The value may
identify a directory to search or a recognized door-information filename. If
it is empty, OpenDoors searches the current directory and supported BBS
environment-variable directories. A door which runs with a
different working directory should accept the information path from the BBS
launch command or configuration rather than assuming that the BBS directory is
current.

If the `BBSDEV_DRP` environment variable is set while door-information reading
is enabled, its value is interpreted as the absolute path of a version 1
`BBSDEV.DRP` file. This explicit handoff takes precedence over both the
ordinary drop-file search and the local-mode override. OpenDoors rejects a malformed record or an unsupported
communication method instead of falling back. The input file is read-only.

For [DOORDROP.INI](../control/connection.md#doordropini-sessions), pass an
absolute `.ini` path or set `DOORDROP_INI`. OpenDoors checks the environment
after explicit file selection and before searching directories.

The bit flags in
[`od_control.od_disable`](../control/customization.md#od_disable) can suppress
selected initialization and runtime activities. For example,
[`DIS_INFOFILE`](../constants/session.md#dis_infofile) skips ordinary
drop-file selection after configuration processing. [`od_control.od_force_local`](../control/customization.md#od_force_local)
selects local operation when no explicit BBSDEV handoff applies. The complete meaning and timing of
each flag is given in the [session constants](../constants/session.md).

For the initial [node number](../control/connection.md#od_node), OpenDoors
checks `TASK`, then `SBBSNNUM`, then the configuration component's node
setting, then a nonzero value already set by the application or command
line. The default is 1. A drop file can replace this value.

Fatal initialization failures, such as inability to allocate required
storage or establish the selected communications method, display an
initialization error and terminate with the configured value in
[`od_control.od_errorlevel`](../control/customization.md#od_errorlevel).
Other failures can return to the application. Failure to initialize
synchronization or start the kernel sets
[`od_control.od_error`](../control/runtime.md#od_error) to
[`ERR_GENERALFAILURE`](../constants/errors.md#err_generalfailure).
Windows GUI initialization can also return with that error if publishing
the initial window state or starting the frame fails.

For a Windows console-subsystem application with local presentation enabled,
initialization uses an inherited console or allocates one when necessary. An
inability to obtain a usable console is fatal in local mode; a remote session
may fall back to silent operation. Silent mode performs no console allocation
or console state management.

Initialization is not reentrant. If an OpenDoors callback is currently active,
[`od_init()`](od_init.md) returns without doing anything. Applications must not use such a
return as evidence that initialization completed.

## Examples

A single executable can offer a maintenance mode that skips OpenDoors
initialization. This example recognizes `-M` or `/M` anywhere on the command
line. Otherwise the first argument, if present, supplies the drop-file path.

```c
#include <stdlib.h>
#include <string.h>
#include "OpenDoor.h"

static void door(void);
static void maint(void);

int main(int argc, char *argv[])
{
   int counter;

   for(counter = 1; counter < argc; ++counter)
   {
      if(strcmp(argv[counter], "/M") == 0
         || strcmp(argv[counter], "-M") == 0)
      {
         maint();
         return(20);
      }
   }

   /* This example accepts a bare information path as its first argument. */
   if(argc > 1)
   {
      strncpy(od_control.info_path, argv[1],
         sizeof(od_control.info_path) - 1);
      od_control.info_path[sizeof(od_control.info_path) - 1] = '\0';
   }

   od_init();
   door();
   od_exit(30, FALSE);
   return(30);                 /* od_exit() normally terminates first. */
}

static void maint(void)
{
   /* Carry out maintenance activities without initializing OpenDoors. */
}

static void door(void)
{
   /* Carry out the interactive door activities. */
}
```

## See also

[`od_parse_cmd_line()`](od_parse_cmd_line.md), [`od_kernel()`](od_kernel.md),
[`od_get_user_id()`](od_get_user_id.md), [`od_exit()`](od_exit.md), [Session
lifecycle](../../guides/session-lifecycle.md)
