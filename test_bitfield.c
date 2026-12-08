#include <assert.h>

#include "bitfield.h"

static void test_set_clear_toggle(void) {
  uint32_t reg = 0xA;
  set_bits(&reg, 0x5);
  assert(reg == 0xF);

  clear_bits(&reg, 0x2);
  assert(reg == 0xD);

  toggle_bits(&reg, 0x3);
  assert(reg == 0xE);
}

static void test_read_field(void) {
  uint32_t reg = 0xFFFFAFFF;
  assert(read_field(&reg, 12, 4) == 0xA);

  reg = 0x12345678;
  assert(read_field(&reg, 0, 8) == 0x78);
  assert(read_field(&reg, 28, 4) == 0x1);
  assert(read_field(&reg, 0, 32) == 0x12345678);
}

static void test_write_field(void) {
  uint32_t reg = 0xFFFFFFFF;
  write_field(&reg, 12, 4, 0xA);
  assert(reg == 0xFFFFAFFF);

  reg = 0x0000F000;
  write_field(&reg, 12, 4, 0x5);
  assert(reg == 0x00005000);

  reg = 0x12345678;
  write_field(&reg, 28, 4, 0xF);
  assert(reg == 0xF2345678);

  reg = 0x12345678;
  write_field(&reg, 0, 32, 0xDEADBEEF);
  assert(reg == 0xDEADBEEF);
}

int main(void) {
  test_set_clear_toggle();
  test_read_field();
  test_write_field();
  return 0;
}
