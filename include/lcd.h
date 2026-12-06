#ifndef LCD_PCF8574_LIB_LCD_PCF8574_LIB_H
#define LCD_PCF8574_LIB_LCD_PCF8574_LIB_H
#include <stdint.h>

/**
 * @file lcd.h
 * @brief Public API for driving a 16x2 HD44780 character LCD through a
 * PCF8574 I2C GPIO expander, in 4-bit mode
 *
 * All functions take an lcd_t* obtained from lcd_init() function and return 0 on
 * success or -1 on error with errno set. None of the functions in this header are thread-safe;
 * a given lcd_t must not be currently used from multiple threads without external sync
 */
typedef struct lcd_t lcd_t;

/**
 * @brief Open the I2C bus, select the PCF8574 device and run the HD44780 initialization sequence
 * (4-bit mode, 2 lines, 5x8 font, display on, cursor home, display cleared)
 *
 * @param bus_path I2C bus device path, e.g. "/dev/i2c-1"
 * @param i2c_address 7-bit PCF8574 address, e.g. 0x27 (see i2cdetect -y 1)
 * @return Pointer to a new lcd_t on success. NULL on error, with errno set
 * (EINVAL for bad arguments, ENOMEM on allocation failure, or any errno set by
 * open(2)/ioctl(2) on the underlying bus)
 * The returned handle must be passed lcd_close()
 */
lcd_t *lcd_init(const char *bus_path, uint8_t i2c_address);

/**
 * @brief Close the I2C bus and release the handle
 *
 * Safe to call with lcd == NULL (returns 0). After this call, the pointer is invalid
 * and must not be used again or passed to lcd_close() a second time
 *
 * @param lcd Handle obtained from lcd_init()
 * @return 0 on success (including the NULL case), -1 on error with errno set if
 * the underlying close(2) failed
 */
int lcd_close(lcd_t *lcd);

/**
 * @brief Print a null-terminated string starting at current cursor position
 *
 * @param lcd Handle from lcd_init()
 * @param string Null-terminated string to print; must not be NULL
 * @return 0 on success, -1 on error (errno is set; EINVAL for NULL arguments, or any errno set
 * by the underlying I2C write function
 */
int lcd_print_string(lcd_t *lcd, const char *string);

/**
 * @brief Clear the display and return the cursor to the home position (row 0, column 0)
 *
 * @param lcd Handle from lcd_init()
 * @return 0 on success, -1 on error (errno is set)
 */
int lcd_clear_display(lcd_t *lcd);

/**
 * @brief Move the cursor to a specific row and column
 *
 * @param lcd Handle from lcd_init()
 * @param column Target column 0 to columns-1
 * @param row  Target row 0 to row-1
 * @return 0 on success, -1 if column or row is out of range for this display, or any underlying
 * I2C write function error (errno is set to EINVAL for the out-of-range case)
 */
int lcd_set_cursor(lcd_t *lcd, uint8_t column, uint8_t row);

#endif //LCD_PCF8574_LIB_LCD_PCF8574_LIB_H
