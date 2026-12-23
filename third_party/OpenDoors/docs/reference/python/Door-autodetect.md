# `Door.autodetect` (Python)

Probe for terminal capabilities and return a fresh snapshot.

## Synopsis

```python
door.autodetect() -> Terminal
```

Related types · [`Terminal`](types.md#terminal)

## Description

Probe missing ANSI and RIP capabilities. Each probe can take 660 ms and discard
queued input. Silence leaves the previous flag unchanged. A zero-rate local session
enables ANSI immediately and skips RIP. AVATAR and the stored RIP version stay
unchanged.

## Return value

The current `Terminal` value.

## Errors

Finish any incomplete text character before probing. Pending decoder state raises
`Unsupported`. The caller can disconnect during the probe.

## Example

Inside an active `Door` context, with the session named `door`.

```python
terminal = door.autodetect()
if terminal.ansi:
    door.clear_screen()
```

## See also

[`Door.terminal`](Door-terminal.md),
[`Door.ansi`](Door-ansi.md),
[`Door.rip`](Door-rip.md),
[`od_autodetect`](../api/od_autodetect.md),
[Python operations](operations.md),
[Exceptions](index.md#ownership-and-errors)
