#ifndef PICO_DFROBOT_RGBLCD1602_H
#define PICO_DFROBOT_RGBLCD1602_H

#include <stdbool.h>
#include <stdint.h>

#include "hardware/i2c.h"

#ifdef __cplusplus
extern "C" {
#endif

#define RGBLCD1602_LCD_ADDRESS (0x7c >> 1)
#define RGBLCD1602_DEFAULT_COLUMNS 16
#define RGBLCD1602_DEFAULT_ROWS 2

typedef struct rgblcd1602 {
  i2c_inst_t *i2c;
  uint8_t rgb_address;
  uint8_t lcd_address;
  uint8_t columns;
  uint8_t rows;
  bool initialized;
} rgblcd1602_t;

extern rgblcd1602_t rgblcd1602_state;

bool rgblcd1602_init(
    rgblcd1602_t *self,
    i2c_inst_t *i2c,
    uint8_t rgb_address,
    uint8_t lcd_address,
    uint8_t columns,
    uint8_t rows);

void rgblcd1602_deinit(rgblcd1602_t *self);

#ifdef __cplusplus
}
#endif

#endif
