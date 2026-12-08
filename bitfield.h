#ifndef BITFIELD_H
#define BITFIELD_H

#include <assert.h>
#include <stdint.h>

/* Shift all-ones right instead of 1u << width: shifting by 32 is undefined,
   and this way width 32 shifts by 0. Width 0 would shift by 32, so reject it. */
static inline uint32_t field_mask(uint32_t pos, uint32_t width) {
  assert(width >= 1 && width <= 32);
  assert(pos <= 32 - width); /* field must fit inside the register */
  return 0xFFFFFFFFu >> (32 - width);
}

static inline void set_bits(volatile uint32_t *reg, uint32_t mask) {
  *reg |= mask;
}

static inline void clear_bits(volatile uint32_t *reg, uint32_t mask) {
  *reg &= ~mask;
}

static inline void toggle_bits(volatile uint32_t *reg, uint32_t mask) {
  *reg ^= mask;
}

static inline uint32_t read_field(volatile uint32_t *reg, uint32_t pos,
                                  uint32_t width) {
  return (*reg >> pos) & field_mask(pos, width);
}

static inline void write_field(volatile uint32_t *reg, uint32_t pos,
                               uint32_t width, uint32_t value) {
  uint32_t width_mask = field_mask(pos, width);
  assert(value <= width_mask); /* too large for the field: rejected */
  *reg = (*reg & ~(width_mask << pos)) | (value << pos);
}

#endif
