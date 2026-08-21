
#include <string.h>

#include "rgblcd1602.h"

rgblcd1602_t rgblcd1602_state;

bool rgblcd1602_init(
    rgblcd1602_t *self,
    i2c_inst_t *i2c,
    uint8_t rgb_address,
    uint8_t lcd_address,
    uint8_t columns,
    uint8_t rows) {
  if (self == NULL || i2c == NULL || columns == 0 || rows == 0) {
    return false;
  }

  memset(self, 0, sizeof(*self));
  self->i2c = i2c;
  self->rgb_address = rgb_address;
  self->lcd_address = lcd_address;
  self->columns = columns;
  self->rows = rows;
  self->initialized = true;

  return true;
}

void rgblcd1602_deinit(rgblcd1602_t *self) {
  if (self == NULL) {
    return;
  }

  memset(self, 0, sizeof(*self));
}
