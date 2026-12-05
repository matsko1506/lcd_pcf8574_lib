#ifndef LCD_PCF8574_LIB_LCD_PCF8574_LIB_H
#define LCD_PCF8574_LIB_LCD_PCF8574_LIB_H
#include <stdint.h>

typedef struct lcd_t lcd_t;

lcd_t *lcd_init(const char *bus_path, uint8_t i2c_address);

int lcd_close(lcd_t *lcd);

int lcd_print_string(lcd_t *lcd, const char *string);

int lcd_clear_display(lcd_t *lcd);

int lcd_set_cursor(lcd_t *lcd, uint8_t column, uint8_t row);

#endif //LCD_PCF8574_LIB_LCD_PCF8574_LIB_H
