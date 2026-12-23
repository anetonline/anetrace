# `Door.Chat` (Go)

Enter the built-in line-oriented chat with the operator.

## Synopsis

```go
func (d *Door) Chat() error
```

## Description

Ensure the operator can end the conversation. Chat echoes both parties,
uses `Colors.ChatSysop` and `Colors.ChatCaller`, and wraps near column 76.
The operator’s Escape ends chat. Remote Escape does not. A `BeforeChat`
hook can decline by returning false. After a normal chat, OpenDoors invokes
`AfterChat` and restores the previous display attribute.

## Return value

Nil on normal return, including cancellation by the hook. This result does not establish that any messages were exchanged.

## Errors

Session shutdown during chat can give `ErrSessionEnded`. Finish any partial decoded character and consume any replayed key first. Switching with either pending returns `ErrUnsupported`. [ClearInput](Door-ClearInput.md) also discards queued input.

## Example

Use `d` from [Config.Run](Config-Run.md). The enclosing function returns `error`.

```go
return d.Chat()
```

## See also

[`Door.PageSysop`](Door-PageSysop.md),
[`Door.DrainNotifications`](Door-DrainNotifications.md),
[Operator callbacks](callbacks.md),
[`od_chat`](../api/od_chat.md),
[Session ownership](index.md#session-ownership),
[Go errors](index.md#errors)
