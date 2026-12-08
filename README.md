# bitfield-toolkit
A small C toolkit for manipulating hardware register bit fields.

Header-only: include `bitfield.h`. Every function takes a `volatile uint32_t *` to the register.

| Function | Effect |
|---|---|
| `set_bits(reg, mask)` | sets the bits in `mask` |
| `clear_bits(reg, mask)` | clears the bits in `mask` |
| `toggle_bits(reg, mask)` | flips the bits in `mask` |
| `read_field(reg, pos, width)` | returns the `width`-bit field starting at bit `pos` |
| `write_field(reg, pos, width, value)` | writes `value` into that field, leaving every other bit unchanged |

## Invalid arguments are rejected

`write_field` **rejects** a value too large for its field (for example `0x1F` into a 4-bit field) with `assert`; it does not mask it. Fields must also satisfy `1 <= width <= 32` and `pos + width <= 32`.

These checks are `assert`s, so they disappear when compiled with `-DNDEBUG`.

## Tests

```
make test
```
