#include "lcd.h"
#include "pcf8574.h"
// https://circuitdigest.com/article/16x2-lcd-display-module-pinout-datasheet
#define LCD_MODE_COMMAND                 (0x00) //
#define LCD_MODE_DATA                    (0x01) //

// those codes here inform pcf8574 what pins should be high to trigger those.
// 0x01 -> 0x00000001 -> P0 (on PCF8574) -> Register Select (on LCD) for example
#define LCD_PIN_REGISTER_SELECT          (0x01) // Toggles between command and data register, 0x00 for command, 0x01 for data mode
#define LCD_PIN_READ_WRITE               (0x02) // 0x00 - write operation, 0x01 - read operation
#define LCD_PIN_ENABLE                   (0x04) // must be held high to perform read/write operation
#define LCD_PIN_BACKLIGHT                (0x08)

struct lcd_t
{
    pcf8574_t *expander;
    uint8_t backlight;
};


// first work on pulse enable, send nibble
// then on send byte, send command
static int send_byte_local(lcd_t *lcd, uint8_t byte, uint8_t mode) // send command calls this with LCD_COMMAND_MODE, same for send_data
{

}

static int send_command_local(lcd_t *lcd, uint8_t byte)
{

}

static int send_data_local(lcd_t *lcd, uint8_t byte)
{

}

static int pulse_enable_local(lcd_t *lcd, uint8_t byte)
{
    if ((pcf8574_write(lcd->expander, byte | LCD_PIN_ENABLE)) == -1 )
    {
        return -1;
    }
    if ((pcf8574_write(lcd->expander, byte & ~LCD_PIN_ENABLE)) == -1 )
    {
        return -1;
    }
    return 0;
}

static int send_nibble_local(lcd_t *lcd, uint8_t nibble, uint8_t mode)
{
    uint8_t byte = (uint8_t)((nibble & 0x0F) << 4) | mode | lcd->backlight;
    if ((pulse_enable_local(lcd, nibble)) == -1)
    {
        return -1;
    }
    return 0;
}

lcd_t *lcd_init(const char *bus_path, uint8_t i2c_address)
{
    // allocate the struct (malloc)
    // set expander file descriptor to -1
    // set backlight to LCD_PIN_BL
    // open the bus using pcf8574_open, if fails, free lcd_t struct and return NULL
    // wait >40ms for the controller to power up
    // send nibble 0x3 in command mode, wait >4ms
    // send nibble 0x3, wait >100us
    // send nibble 0x3
    // send nibble 0x2, switch controller to 4bit mode
    // fnction set: 0x28
    // display off 0x08
    // clear display 0x01
    // entry mode set 0x06
    // display on 0x0C
    // if any fails, close the bus, free the struct and return NULL
}
