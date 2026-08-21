#include <stdio.h>

#include "hardware/i2c.h"
#include "pico/stdlib.h"

#include "rgblcd1602.h"

#define LCD_I2C_PORT i2c0
#define LCD_I2C_BAUDRATE 400000
#define LCD_RGB_ADDRESS 0x6b

static const uint8_t LCD_SDA_PIN = PICO_DEFAULT_I2C_SDA_PIN;
static const uint8_t LCD_SCL_PIN = PICO_DEFAULT_I2C_SCL_PIN;

int main(void) {
    stdio_init_all();
    sleep_ms(1500);

    i2c_init(LCD_I2C_PORT, LCD_I2C_BAUDRATE);
    gpio_set_function(LCD_SDA_PIN, GPIO_FUNC_I2C);
    gpio_set_function(LCD_SCL_PIN, GPIO_FUNC_I2C);
    gpio_pull_up(LCD_SDA_PIN);
    gpio_pull_up(LCD_SCL_PIN);

    if (!rgblcd1602_init(
            &rgblcd1602_state,
            LCD_I2C_PORT,
            LCD_RGB_ADDRESS,
            RGBLCD1602_LCD_ADDRESS,
            RGBLCD1602_DEFAULT_COLUMNS,
            RGBLCD1602_DEFAULT_ROWS)) {
        printf("DFRobot RGB LCD1602 init failed\n");
        while (true) {
            tight_loop_contents();
        }
    }

    rgblcd1602_clear(&rgblcd1602_state);
    rgblcd1602_set_backlight(&rgblcd1602_state, true);
    rgblcd1602_set_color(&rgblcd1602_state, RGBLCD1602_GREEN);

    rgblcd1602_set_cursor(&rgblcd1602_state, 0, 0);
    rgblcd1602_write_string(&rgblcd1602_state, "RGB LCD1602");
    rgblcd1602_set_cursor(&rgblcd1602_state, 0, 1);
    rgblcd1602_write_buffer(&rgblcd1602_state, "Pico C API", 10);

    for (int i = 0; i < 10; ++i) {
        sleep_ms(1000);
    }

    rgblcd1602_deinit(&rgblcd1602_state);
    return 0;
}
