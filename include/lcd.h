#ifndef LCD_PCF8574_LIB_LCD_PCF8574_LIB_H
#define LCD_PCF8574_LIB_LCD_PCF8574_LIB_H
#include <stdint.h>

typedef struct lcd_t lcd_t;

lcd_t *lcd_init(const char *bus_path, uint8_t i2c_address);



#endif //LCD_PCF8574_LIB_LCD_PCF8574_LIB_H
