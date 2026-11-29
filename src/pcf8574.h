#ifndef LCD_PCF8574_LIB_PCF8574_H
#define LCD_PCF8574_LIB_PCF8574_H
#include <stdint.h>

typedef struct
{
    int fd;
    uint8_t address;
} pcf8574_t;

/**
 * Open the I2C bus and select the PCF8574 device
 * The handle must be initialized with fd = -1 beforehand
 * @param handle PCF8574 handle to fill in
 * @param bus_path Bus device path, e.g. "/dev/i2c-1"
 * @param i2c_address 7-bit device address, e.g. 0x27 (see i2cdetect -y 1)
 * @return 0 on success, -1 on error (errno is set) - EBUSY if the handle is already open and EINVAL for NULL arguments or an address above 0x7F
 */
int pcf8574_open(pcf8574_t *handle, const char *bus_path, uint8_t i2c_address);

/**
 * Write one byte to PCF8574 output pins
 * @param handle Opened PCF8574 handle
 * @param data One byte to write; bit 0 sets pin P0... bit 7 sets pin P7
 * @return 0 on success, -1 on error (errno is set)
 */
int pcf8574_write(pcf8574_t *handle, uint8_t data);

/**
 * Close the bus
 * Safe to call on NULL or an already closed handle (return 0)
 * @param handle PCF8574 handle
 * @return 0 on success, -1 on error (errno is set)
 */
int pcf8574_close(pcf8574_t *handle);

#endif //LCD_PCF8574_LIB_PCF8574_H
