# `bitmap::present` (C++20)

Display one indexed frame with its RGB palette.

## Synopsis

```cpp
void present(std::span<const unsigned char> pixels, std::span<const rgb> palette,
             unsigned stride = 0);
```

## Description

Each byte is a zero-based palette index. Supply exactly the configured number of
`rgb{red, green, blue}` triples, with byte components. The optional stride is the
distance in bytes between successive row starts. Zero means the logical width.
Include at least `(height - 1) * stride + width` bytes. Both spans are borrowed for
the call.

## Return value

Returns `void` on success.

## Errors

Short rows, a mismatched palette, insufficient data or a pixel span larger than
4,294,967,295 bytes reports `errc::invalid_argument`. Using a closed bitmap reports
`errc::invalid_argument`. An unavailable backend reports `errc::unsupported`.

## Example

Use `opendoors` names with an active `door& d`.

```cpp
auto image = d.open_bitmap({320, 200, 2});
std::vector<unsigned char> pixels(320 * 200);
const rgb palette[] = {{0, 0, 0}, {0, 180, 255}};
pixels[100 * 320 + 160] = 1;
image.present(pixels, palette);
```

## See also

[`door::open_bitmap`](door-open_bitmap.md),
[`bitmap::wait`](bitmap-wait.md),
[`od_local_bitmap_present`](../api/od_local_bitmap_present.md),
[C++ exceptions](index.md#errors)
