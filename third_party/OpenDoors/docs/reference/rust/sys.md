# Raw Rust bindings

[Rust guide](../../guides/rust.md) · [Session and errors](index.md) · [Display and input](terminal.md) · [Binary I/O and services](services.md)

The `opendoors-sys` package exposes unsafe declarations under
`opendoors_sys`. Use it for direct integration with the 6.4 C ABI.
For application code with checked ownership and cleanup, see the
[safe crate](index.md).

## Finding a declaration

The crate selects the checked-in [Unix declarations](https://github.com/RealDeuce/OpenDoors/blob/master/rust/opendoors-sys/src/unix.rs)
or [Windows declarations](https://github.com/RealDeuce/OpenDoors/blob/master/rust/opendoors-sys/src/windows.rs)
for the target. Function names match the native exports. Use the
[C function index](../api/index.md) for parameters, side effects, error
codes and platform restrictions.

| Rust item | Native contract |
| --- | --- |
| [`od_init`](../api/od_init.md), [`od_kernel`](../api/od_kernel.md), [`od_exit`](../api/od_exit.md) | [Session lifecycle](../../guides/session-lifecycle.md). Some calls initialize automatically or terminate the process. |
| [`od_control_get`](../api/od_control_get.md) | Returns `*mut tODControl`. See [control fields](../control/index.md) and [error codes](../constants/errors.md). |
| [`od_parse_cmd_line`](../api/od_parse_cmd_line.md) | Unix takes an argument count and vector. Windows takes a command string and exports [`od_parse_cmd_line_cons`](../api/od_parse_cmd_line_cons.md) for console arguments. |
| [`BOOL`](../types.md) | Compare against zero. The alias is `c_char` on Unix and `c_int` on Windows. |
| [`DIRSEP`](../constants/general.md), [`DIRSEP_STR`](../constants/general.md) | Native separator byte and a reference to its two-byte NUL-terminated form. |

Built-in components and personalities use the C callback convention on all
Rust targets. Their function pointers can be assigned directly to the
matching control fields, including on 32-bit Windows.

## Windows console personalities

Bundled Windows builds and installed Windows SDKs selected with
`OPENDOORS_LINK=static` expose the [console personality SDK](../personality/index.md)
under `opendoors_sys`. The declarations in
[windows_console.rs](https://github.com/RealDeuce/OpenDoors/blob/master/rust/opendoors-sys/src/windows_console.rs)
include four status helpers, eight local screen functions and the shared
80-byte [`szStatusText`](../personality/szStatusText.md) buffer. Use the C calling convention for variadic
[`ODScrnPrintf`](../personality/ODScrnPrintf.md). The other eleven helpers
use the Windows system calling convention.

These declarations are absent from Unix and Windows DLL builds. An explicit
`OPENDOORS_PREFIX` alone selects shared linkage. Set the link mode explicitly
when using the installed static library.

## Safety obligations

Give one component exclusive responsibility for initialization and
shutdown. Serialize all calls, access to globals and use of returned
pointers. Hold the same lock throughout blocking calls. Follow the
[session lifecycle rules](../../guides/session-lifecycle.md) for thread
handoffs and Unix signal handling. Windows GUI Help and Config callbacks
run on the [frame thread](../../guides/windows.md#threads-and-serialized-api-access)
and must avoid all OpenDoors access. Never mix raw access with an active
safe `Door`.

Keep buffers and callback targets alive for as long as C uses them.
Respect native sizes, alignment and [calling conventions](../types.md).
Packed Windows fields can be unaligned. Use raw field addresses and
unaligned reads or writes where necessary. Never let a Rust panic unwind
through a C callback.

The [installed library instructions](../../guides/rust.md#installed-libraries)
also apply to `opendoors-sys`. Match the SDK to the target architecture
and runtime.

## Reading a control field

[`od_control_get`](../api/od_control_get.md) returns a borrowed pointer to
the library's global control structure. It does not initialize a session.
Read [`od_node`](../control/connection.md#od_node) after initialization to
get the node selected from the environment and caller record. The helper
copies the number without forming a reference to a potentially unaligned
field.

```rust
/// # Safety
/// Hold exclusive access to OpenDoors throughout the call.
unsafe fn current_node() -> Option<u16> {
    // SAFETY: The caller owns access to the loaded library.
    let control = unsafe { opendoors_sys::od_control_get() };
    if control.is_null() {
        return None;
    }
    // SAFETY: The field belongs to the live control structure.
    Some(unsafe { (&raw const (*control).od_node).read_unaligned() })
}
```

After shutdown the accessor returns a null pointer and sets
[`ERR_GENERALFAILURE`](../constants/errors.md#err_generalfailure).
Do not free the pointer or use it to start a second session. For the
equivalent safe call, see [`Door::system`](Door-system.md).
