#include <string.h>

#include "pico/stdlib.h"

#include "rgblcd1602.h"

rgblcd1602_t rgblcd1602_state;

static const uint8_t color_define[4][3] = {
    {255, 255, 255},
    {255, 0, 0},
    {0, 255, 0},
    {0, 0, 255},
};

static bool rgblcd1602_write_bytes(rgblcd1602_t *self, const uint8_t *data, size_t length) {
  if (self == NULL || !self->initialized || self->i2c == NULL || data == NULL || length == 0) {
    return false;
  }

  int written = i2c_write_blocking(self->i2c, self->lcd_address, data, length, false);
  return written == (int)length;
}

static bool rgblcd1602_set_reg(rgblcd1602_t *self, uint8_t addr, uint8_t value) {
  uint8_t data[2] = {addr, value};
  if (self == NULL || !self->initialized || self->i2c == NULL) {
    return false;
  }

  int written = i2c_write_blocking(self->i2c, self->rgb_address, data, sizeof(data), false);
  return written == (int)sizeof(data);
}

static void rgblcd1602_configure_rgb_registers(rgblcd1602_t *self) {
  self->reg_red = 0x06;
  self->reg_green = 0x05;
  self->reg_blue = 0x04;
  self->reg_only = 0x04;

  if (self->rgb_address == (0x60 >> 1)) {
    self->reg_red = 0x06;
    self->reg_green = 0x07;
    self->reg_blue = 0x08;
    self->reg_only = 0x08;
  } else if (self->rgb_address == 0x6B) {
    self->reg_red = 0x06;
    self->reg_green = 0x05;
    self->reg_blue = 0x04;
    self->reg_only = 0x04;
  } else if (self->rgb_address == 0x2D) {
    self->reg_red = 0x01;
    self->reg_green = 0x02;
    self->reg_blue = 0x03;
    self->reg_only = 0x01;
  }
}

static bool rgblcd1602_begin(rgblcd1602_t *self, uint8_t rows, uint8_t char_size) {
  if (self == NULL || !self->initialized) {
    return false;
  }

  if (rows > 1) {
    self->show_function |= RGBLCD1602_LCD_2LINE;
  } else {
    self->show_function &= (uint8_t)~RGBLCD1602_LCD_2LINE;
  }

  if ((char_size != 0) && (rows == 1)) {
    self->show_function |= RGBLCD1602_LCD_5X10DOTS;
  } else {
    self->show_function &= (uint8_t)~RGBLCD1602_LCD_5X10DOTS;
  }

  self->show_control = RGBLCD1602_LCD_DISPLAYON | RGBLCD1602_LCD_CURSOROFF | RGBLCD1602_LCD_BLINKOFF;
  self->show_mode = RGBLCD1602_LCD_ENTRYLEFT | RGBLCD1602_LCD_ENTRYSHIFTDECREMENT;

  sleep_ms(50);

  if (!rgblcd1602_command(self, RGBLCD1602_LCD_FUNCTIONSET | self->show_function)) {
    return false;
  }
  sleep_ms(5);

  if (!rgblcd1602_command(self, RGBLCD1602_LCD_FUNCTIONSET | self->show_function)) {
    return false;
  }
  sleep_ms(5);

  if (!rgblcd1602_command(self, RGBLCD1602_LCD_FUNCTIONSET | self->show_function)) {
    return false;
  }

  if (!rgblcd1602_display(self)) {
    return false;
  }

  if (!rgblcd1602_clear(self)) {
    return false;
  }

  if (!rgblcd1602_command(self, RGBLCD1602_LCD_ENTRYMODESET | self->show_mode)) {
    return false;
  }

  if (self->rgb_address == (0xC0 >> 1)) {
    if (!rgblcd1602_set_reg(self, 0x00, 0)) {
      return false;
    }
    if (!rgblcd1602_set_reg(self, 0x08, 0xFF)) {
      return false;
    }
    if (!rgblcd1602_set_reg(self, 0x01, 0x20)) {
      return false;
    }
  } else if (self->rgb_address == (0x60 >> 1)) {
    if (!rgblcd1602_set_reg(self, 0x01, 0x00)) {
      return false;
    }
    if (!rgblcd1602_set_reg(self, 0x02, 0xFF)) {
      return false;
    }
    if (!rgblcd1602_set_reg(self, 0x04, 0x15)) {
      return false;
    }
  } else if (self->rgb_address == 0x6B) {
    if (!rgblcd1602_set_reg(self, 0x2F, 0x00)) {
      return false;
    }
    if (!rgblcd1602_set_reg(self, 0x00, 0x20)) {
      return false;
    }
    if (!rgblcd1602_set_reg(self, 0x01, 0x00)) {
      return false;
    }
    if (!rgblcd1602_set_reg(self, 0x02, 0x01)) {
      return false;
    }
    if (!rgblcd1602_set_reg(self, 0x03, 4)) {
      return false;
    }
  }

  return rgblcd1602_set_color_white(self);
}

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
  rgblcd1602_configure_rgb_registers(self);
  self->show_function = RGBLCD1602_LCD_4BITMODE | RGBLCD1602_LCD_1LINE | RGBLCD1602_LCD_5X8DOTS;
  self->initialized = true;

  if (!rgblcd1602_begin(self, rows, 0)) {
    rgblcd1602_deinit(self);
    return false;
  }

  return true;
}

void rgblcd1602_deinit(rgblcd1602_t *self) {
  if (self == NULL) {
    return;
  }

  memset(self, 0, sizeof(*self));
}

bool rgblcd1602_command(rgblcd1602_t *self, uint8_t value) {
  if (self == NULL || !self->initialized) {
    return false;
  }

  uint8_t data[2] = {0x80, value};
  return rgblcd1602_write_bytes(self, data, sizeof(data));
}

bool rgblcd1602_write_char(rgblcd1602_t *self, uint8_t value) {
  if (self == NULL || !self->initialized) {
    return false;
  }

  uint8_t data[2] = {0x40, value};
  return rgblcd1602_write_bytes(self, data, sizeof(data));
}

bool rgblcd1602_write_buffer(rgblcd1602_t *self, const char *data, size_t length) {
  if (self == NULL || data == NULL) {
    return false;
  }

  for (size_t i = 0; i < length; ++i) {
    if (!rgblcd1602_write_char(self, (uint8_t)data[i])) {
      return false;
    }
  }

  return true;
}

bool rgblcd1602_write_string(rgblcd1602_t *self, const char *data) {
  if (data == NULL) {
    return false;
  }

  return rgblcd1602_write_buffer(self, data, strlen(data));
}

bool rgblcd1602_clear(rgblcd1602_t *self) {
  if (self == NULL || !self->initialized) {
    return false;
  }

  if (!rgblcd1602_command(self, RGBLCD1602_LCD_CLEARDISPLAY)) {
    return false;
  }

  sleep_us(2000);
  return true;
}

bool rgblcd1602_home(rgblcd1602_t *self) {
  if (self == NULL || !self->initialized) {
    return false;
  }

  if (!rgblcd1602_command(self, RGBLCD1602_LCD_RETURNHOME)) {
    return false;
  }

  sleep_us(2000);
  return true;
}

bool rgblcd1602_display(rgblcd1602_t *self) {
  if (self == NULL || !self->initialized) {
    return false;
  }

  self->show_control |= RGBLCD1602_LCD_DISPLAYON;
  return rgblcd1602_command(self, RGBLCD1602_LCD_DISPLAYCONTROL | self->show_control);
}

bool rgblcd1602_no_display(rgblcd1602_t *self) {
  if (self == NULL || !self->initialized) {
    return false;
  }

  self->show_control &= (uint8_t)~RGBLCD1602_LCD_DISPLAYON;
  return rgblcd1602_command(self, RGBLCD1602_LCD_DISPLAYCONTROL | self->show_control);
}

bool rgblcd1602_cursor(rgblcd1602_t *self) {
  if (self == NULL || !self->initialized) {
    return false;
  }

  self->show_control |= RGBLCD1602_LCD_CURSORON;
  return rgblcd1602_command(self, RGBLCD1602_LCD_DISPLAYCONTROL | self->show_control);
}

bool rgblcd1602_no_cursor(rgblcd1602_t *self) {
  if (self == NULL || !self->initialized) {
    return false;
  }

  self->show_control &= (uint8_t)~RGBLCD1602_LCD_CURSORON;
  return rgblcd1602_command(self, RGBLCD1602_LCD_DISPLAYCONTROL | self->show_control);
}

bool rgblcd1602_blink(rgblcd1602_t *self) {
  if (self == NULL || !self->initialized) {
    return false;
  }

  self->show_control |= RGBLCD1602_LCD_BLINKON;
  return rgblcd1602_command(self, RGBLCD1602_LCD_DISPLAYCONTROL | self->show_control);
}

bool rgblcd1602_no_blink(rgblcd1602_t *self) {
  if (self == NULL || !self->initialized) {
    return false;
  }

  self->show_control &= (uint8_t)~RGBLCD1602_LCD_BLINKON;
  return rgblcd1602_command(self, RGBLCD1602_LCD_DISPLAYCONTROL | self->show_control);
}

bool rgblcd1602_set_cursor(rgblcd1602_t *self, uint8_t col, uint8_t row) {
  if (self == NULL || !self->initialized) {
    return false;
  }

  uint8_t address = (row == 0) ? (uint8_t)(col | 0x80) : (uint8_t)(col | 0xC0);
  return rgblcd1602_write_bytes(self, (uint8_t[]){0x80, address}, 2);
}

bool rgblcd1602_scroll_display_left(rgblcd1602_t *self) {
  if (self == NULL || !self->initialized) {
    return false;
  }

  return rgblcd1602_command(self, RGBLCD1602_LCD_CURSORSHIFT | RGBLCD1602_LCD_DISPLAYMOVE | RGBLCD1602_LCD_MOVELEFT);
}

bool rgblcd1602_scroll_display_right(rgblcd1602_t *self) {
  if (self == NULL || !self->initialized) {
    return false;
  }

  return rgblcd1602_command(self, RGBLCD1602_LCD_CURSORSHIFT | RGBLCD1602_LCD_DISPLAYMOVE | RGBLCD1602_LCD_MOVERIGHT);
}

bool rgblcd1602_left_to_right(rgblcd1602_t *self) {
  if (self == NULL || !self->initialized) {
    return false;
  }

  self->show_mode |= RGBLCD1602_LCD_ENTRYLEFT;
  return rgblcd1602_command(self, RGBLCD1602_LCD_ENTRYMODESET | self->show_mode);
}

bool rgblcd1602_right_to_left(rgblcd1602_t *self) {
  if (self == NULL || !self->initialized) {
    return false;
  }

  self->show_mode &= (uint8_t)~RGBLCD1602_LCD_ENTRYLEFT;
  return rgblcd1602_command(self, RGBLCD1602_LCD_ENTRYMODESET | self->show_mode);
}

bool rgblcd1602_no_autoscroll(rgblcd1602_t *self) {
  if (self == NULL || !self->initialized) {
    return false;
  }

  self->show_mode &= (uint8_t)~RGBLCD1602_LCD_ENTRYSHIFTINCREMENT;
  return rgblcd1602_command(self, RGBLCD1602_LCD_ENTRYMODESET | self->show_mode);
}

bool rgblcd1602_autoscroll(rgblcd1602_t *self) {
  if (self == NULL || !self->initialized) {
    return false;
  }

  self->show_mode |= RGBLCD1602_LCD_ENTRYSHIFTINCREMENT;
  return rgblcd1602_command(self, RGBLCD1602_LCD_ENTRYMODESET | self->show_mode);
}

bool rgblcd1602_set_rgb(rgblcd1602_t *self, uint8_t red, uint8_t green, uint8_t blue) {
  if (self == NULL || !self->initialized) {
    return false;
  }

  if (self->rgb_address == (0x60 >> 1)) {
    uint8_t scaled_red = (uint8_t)((uint16_t)red * 192 / 255);
    uint8_t scaled_green = (uint8_t)((uint16_t)green * 192 / 255);
    uint8_t scaled_blue = (uint8_t)((uint16_t)blue * 192 / 255);
    if (!rgblcd1602_set_reg(self, self->reg_red, scaled_red)) {
      return false;
    }
    if (!rgblcd1602_set_reg(self, self->reg_green, scaled_green)) {
      return false;
    }
    return rgblcd1602_set_reg(self, self->reg_blue, scaled_blue);
  }

  if (!rgblcd1602_set_reg(self, self->reg_red, red)) {
    return false;
  }
  if (!rgblcd1602_set_reg(self, self->reg_green, green)) {
    return false;
  }
  if (!rgblcd1602_set_reg(self, self->reg_blue, blue)) {
    return false;
  }

  if (self->rgb_address == 0x6B) {
    if (!rgblcd1602_set_reg(self, 0x07, 0xFF)) {
      return false;
    }
  }

  return true;
}

bool rgblcd1602_set_color(rgblcd1602_t *self, uint8_t color) {
  if (self == NULL || !self->initialized) {
    return false;
  }

  if (color > RGBLCD1602_BLUE) {
    return false;
  }

  return rgblcd1602_set_rgb(self, color_define[color][0], color_define[color][1], color_define[color][2]);
}

bool rgblcd1602_close_backlight(rgblcd1602_t *self) {
  if (self == NULL || !self->initialized) {
    return false;
  }

  return rgblcd1602_set_rgb(self, 0, 0, 0);
}

bool rgblcd1602_set_color_white(rgblcd1602_t *self) {
  if (self == NULL || !self->initialized) {
    return false;
  }

  return rgblcd1602_set_rgb(self, 255, 255, 255);
}

bool rgblcd1602_set_backlight(rgblcd1602_t *self, bool mode) {
  if (self == NULL || !self->initialized) {
    return false;
  }

  if (mode) {
    return rgblcd1602_set_color_white(self);
  }

  return rgblcd1602_close_backlight(self);
}
