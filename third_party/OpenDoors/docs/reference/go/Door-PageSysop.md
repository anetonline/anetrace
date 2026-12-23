# `Door.PageSysop` (Go)

Prompt for a reason and request an operator page.

## Synopsis

```go
func (d *Door) PageSysop() error
```

## Description

The native dialog clears the screen and asks why the caller wants to chat. An empty
response cancels before the availability check. Otherwise the paging policy and hours
determine whether a page is permitted. An allowed request signals the operator, who
may enter chat later. Redraw the application menu when the dialog returns. Leave any
file reservation before prompting.

## Return value

Returns `nil` on success.

## Errors

Complete any partial character and consume any replayed key first. Otherwise the call
reports `ErrUnsupported`. Clearing input explicitly discards both and all queued
type-ahead. Cancellation and a refused page are normal dialog outcomes. Successful
completion cannot confirm that an operator answered. An operation that triggers native
shutdown reports `ErrSessionEnded`.

## Example

`d` is the `*opendoors.Door` passed to the `Run` callback.

```go
if err := d.Print("Page operator? [YN] "); err != nil {
    return err
}
choice, err := d.Answer("YN")
if err != nil {
    return err
}
if choice == 'Y' {
    return d.PageSysop()
}
return nil
```

## See also

[`Door.Answer`](Door-Answer.md),
[`Door.DrainNotifications`](Door-DrainNotifications.md),
[`Door.ClearInput`](Door-ClearInput.md),
[`od_page`](../api/od_page.md),
[Go errors](index.md#errors)
