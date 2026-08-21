#ifndef PICO_DFROBOT_RGBLCD1602_H
#define PICO_DFROBOT_RGBLCD1602_H

#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>

#include "hardware/i2c.h"

#ifdef __cplusplus
extern "C" {
#endif

#define RGBLCD1602_LCD_ADDRESS (0x7c >> 1)
#define RGBLCD1602_DEFAULT_COLUMNS 16
#define RGBLCD1602_DEFAULT_ROWS 2
#define RGBLCD1602_WHITE 0
#define RGBLCD1602_RED 1
#define RGBLCD1602_GREEN 2
#define RGBLCD1602_BLUE 3

#define RGBLCD1602_LCD_CLEARDISPLAY 0x01
#define RGBLCD1602_LCD_RETURNHOME 0x02
#define RGBLCD1602_LCD_ENTRYMODESET 0x04
#define RGBLCD1602_LCD_DISPLAYCONTROL 0x08
#define RGBLCD1602_LCD_CURSORSHIFT 0x10
#define RGBLCD1602_LCD_FUNCTIONSET 0x20
#define RGBLCD1602_LCD_SETCGRAMADDR 0x40
#define RGBLCD1602_LCD_SETDDRAMADDR 0x80

#define RGBLCD1602_LCD_ENTRYRIGHT 0x00
#define RGBLCD1602_LCD_ENTRYLEFT 0x02
#define RGBLCD1602_LCD_ENTRYSHIFTINCREMENT 0x01
#define RGBLCD1602_LCD_ENTRYSHIFTDECREMENT 0x00

#define RGBLCD1602_LCD_DISPLAYON 0x04
#define RGBLCD1602_LCD_DISPLAYOFF 0x00
#define RGBLCD1602_LCD_CURSORON 0x02
#define RGBLCD1602_LCD_CURSOROFF 0x00
#define RGBLCD1602_LCD_BLINKON 0x01
#define RGBLCD1602_LCD_BLINKOFF 0x00

#define RGBLCD1602_LCD_DISPLAYMOVE 0x08
#define RGBLCD1602_LCD_CURSORMOVE 0x00
#define RGBLCD1602_LCD_MOVERIGHT 0x04
#define RGBLCD1602_LCD_MOVELEFT 0x00

#define RGBLCD1602_LCD_8BITMODE 0x10
#define RGBLCD1602_LCD_4BITMODE 0x00
#define RGBLCD1602_LCD_2LINE 0x08
#define RGBLCD1602_LCD_1LINE 0x00
#define RGBLCD1602_LCD_5X10DOTS 0x04
#define RGBLCD1602_LCD_5X8DOTS 0x00

typedef struct rgblcd1602 {
  i2c_inst_t *i2c;
  uint8_t rgb_address;
  uint8_t lcd_address;
  uint8_t columns;
  uint8_t rows;
  uint8_t reg_red;
  uint8_t reg_green;
  uint8_t reg_blue;
  uint8_t reg_only;
  uint8_t show_control;
  uint8_t show_mode;
  uint8_t show_function;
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
bool rgblcd1602_command(rgblcd1602_t *self, uint8_t value);
bool rgblcd1602_write_char(rgblcd1602_t *self, uint8_t value);
bool rgblcd1602_write_buffer(rgblcd1602_t *self, const char *data, size_t length);
bool rgblcd1602_write_string(rgblcd1602_t *self, const char *data);
bool rgblcd1602_clear(rgblcd1602_t *self);
bool rgblcd1602_home(rgblcd1602_t *self);
bool rgblcd1602_display(rgblcd1602_t *self);
bool rgblcd1602_no_display(rgblcd1602_t *self);
bool rgblcd1602_cursor(rgblcd1602_t *self);
bool rgblcd1602_no_cursor(rgblcd1602_t *self);
bool rgblcd1602_blink(rgblcd1602_t *self);
bool rgblcd1602_no_blink(rgblcd1602_t *self);
bool rgblcd1602_set_cursor(rgblcd1602_t *self, uint8_t col, uint8_t row);
bool rgblcd1602_scroll_display_left(rgblcd1602_t *self);
bool rgblcd1602_scroll_display_right(rgblcd1602_t *self);
bool rgblcd1602_left_to_right(rgblcd1602_t *self);
bool rgblcd1602_right_to_left(rgblcd1602_t *self);
bool rgblcd1602_no_autoscroll(rgblcd1602_t *self);
bool rgblcd1602_autoscroll(rgblcd1602_t *self);
bool rgblcd1602_set_rgb(rgblcd1602_t *self, uint8_t red, uint8_t green, uint8_t blue);
bool rgblcd1602_set_color(rgblcd1602_t *self, uint8_t color);
bool rgblcd1602_close_backlight(rgblcd1602_t *self);
bool rgblcd1602_set_color_white(rgblcd1602_t *self);
bool rgblcd1602_set_backlight(rgblcd1602_t *self, bool mode);

#ifdef __cplusplus
}
#endif

#endif
