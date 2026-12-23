# `DoorBuilder::add_personality` (Rust)

Register a custom Windows console personality.

## Synopsis

```rust
pub fn add_personality(
        mut self,
        name: impl Into<String>,
        output_rows: RangeInclusive<u8>,
        handler: impl Fn(PersonalityEvent, &mut PersonalityContext) -> Result<()> + 'static,
    ) -> Self
```

Related types · [`PersonalityContext`](types.md#personalitycontext) · [`PersonalityEvent`](types.md#personalityevent)

## Description

Register up to seven distinct ASCII names of 1 to 32 bytes. Comparison
ignores ASCII case and includes the five built-in names. The inclusive
zero-based range reserves rows for ordinary output. The example leaves
the bottom two rows for the status display.

The handler receives `Initialize`, `Display(StatusLine)`,
`Update(StatusLine)`, `Hotkey(OperatorKey)` and `Deinitialize`
operations. It runs on the calling thread and can capture an
`Rc<Cell<_>>`. A personality change can deinitialize the previous
selection. Release subscriptions there and let Rust drop captures at
shutdown. Use the borrowed context inside the callback.

## Errors

Initialization rejects invalid names, duplicate or excessive entries and ranges outside 0 through 24. Registration requires a Windows console. Handler errors are available through `Door::check_callbacks`.

## Example

```rust
let builder = opendoors::Door::builder().add_personality("Stats", 0..=22, |event, panel| {
    if let opendoors::PersonalityEvent::Display(_) = event {
        if opendoors::PersonalityContext::has_console_helpers() {
            panel.set_cursor(23, 0)?;
            panel.print("Ready")?;
        }
    }
    Ok(())
});
```

## See also

[`Door::set_personality`](Door-set_personality.md),
[`PersonalityContext::has_console_helpers`](PersonalityContext-has_console_helpers.md),
[`Door::check_callbacks`](Door-check_callbacks.md)
