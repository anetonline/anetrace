# `Door.bitmap` (Python)

Open indexed operator graphics until context exit.

## Synopsis

```python
door.bitmap(
    width: int, height: int, colors: int, *,
    aspect_ratio: tuple[int, int] | None = None
) -> AbstractContextManager[Bitmap]
```

Related types · [`Bitmap`](types.md#bitmap)

## Description

Enter local indexed graphics with one byte per logical pixel and 1–256 colors. Omit
the aspect ratio to preserve image proportions or pass two positive integers. The
remote caller stays in text mode. Supply complete frames with `present` and use
`wait` for local keys, pointer events or closure. Leaving the block restores the
pointer and text.

## Return value

A context manager yielding a `Bitmap`. Its methods are valid only while the block is
active.

## Errors

Zero dimensions, a pixel count above 4,294,967,295 or a color count outside
1–256 raise `ValueError`. Conversion to native integers can first raise
`OverflowError` if a dimension or aspect component is outside the unsigned
32-bit range or the color count is outside the unsigned 16-bit range.
A headless or incompatible display raises `Unsupported`. Only one bitmap can
be active.

## Example

Inside an active `Door` context, with the session named `door`.

```python
from datetime import timedelta
from opendoors import Unsupported

try:
    with door.bitmap(2, 2, 2) as image:
        image.present(bytes([0, 1, 1, 0]), 2, [(0, 0, 0), (255, 255, 255)])
        event = image.wait(timedelta(seconds=1))
except Unsupported:
    door.println("Graphics unavailable")
```

## See also

[`Door.terminal`](Door-terminal.md),
[`od_local_bitmap_open`](../api/od_local_bitmap_open.md),
[Python operations](operations.md),
[Exceptions](index.md#ownership-and-errors)
