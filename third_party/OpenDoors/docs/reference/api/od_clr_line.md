# `od_clr_line()`

Clears the rest of the current display line

## Synopsis

```c
void od_clr_line(void);
```

## Return value

N/A

## Description

Clear from the cursor to the end of the current line, leaving the cursor
in place. With AVATAR or ANSI enabled, OpenDoors clears the local line
using the current attribute and sends the corresponding erase sequence
to the remote terminal. AVATAR takes precedence when both are enabled.

In plain ASCII mode, OpenDoors sends spaces followed by the same number of
backspaces. It leaves the last column untouched to avoid wrapping or
scrolling. If the cursor is already there, nothing is erased.

## Examples

With ANSI or AVATAR, move to column one of the selected row and set the
colors before clearing. Rows start at one.

```c
void clear_line(char line_number, char foreground, char background)
{
   od_set_cursor(line_number,1);      /* move to correct line */
   od_set_color(foreground,background);          /* set color */
   od_clr_line();                        /* clear entire line */
}
```

## See also

[`od_clr_scr()`](od_clr_scr.md), [`od_scroll()`](od_scroll.md),
[`od_set_cursor()`](od_set_cursor.md)
