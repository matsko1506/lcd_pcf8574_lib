#include "lcd.h"
#include "pcf8574.h"
#include <stdlib.h>
#include <unistd.h>
#include <time.h>
#include <errno.h>

/**
 * @name Register Select (RS) mode values
 * Passed as the 'mode' argument through byte_send_local() / nibble_send_local()
 * to select the HD44780's Register Select PIN state
 * @{
 */
#define LCD_MODE_COMMAND                 (0x00) ///< RS = 0: instruction register
#define LCD_MODE_DATA                    (0x01) ///< RS = 1: data register
/** @} */

/**
 * @name PCF8574 pin bit masks
 * Bit position of each data signal on the I2C expander as wired by
 * this backpack. See:
 * https://circuitdigest.com/article/16x2-lcd-display-module-pinout-datasheet
 * @{
 */
#define LCD_PIN_REGISTER_SELECT          (0x01) ///< RS: 0x00 for command, 0x01 for data mode
#define LCD_PIN_READ_WRITE               (0x02) ///< RW: 0x00 - write operation, 0x01 - read operation (always write here)
#define LCD_PIN_ENABLE                   (0x04) ///< E: must be held high, then low, to latch a read/write operation
#define LCD_PIN_BACKLIGHT                (0x08) ///< Backlight transistor control
/** @} */

/**
 * @name Function Set Flags
 * Combine with LCD_COMMAND_FUNCTION_SET using bitwise OR
 *@{
 */
#define LCD_FUNCTION_8BIT                (0x10) ///< DL flag: 1 = 8-bit interface, 0 = 4bit
#define LCD_FUNCTION_2LINE               (0x08) ///< N flag: 1 = 2 lines, 0 = 1 line
#define LCD_FUNCTION_5X10                (0x04) ///< F flag: 1 = 5x1- font, 0 = 5x8 font
/** @} */

/**
 * @name Entry Mode Set Flags
 * Combine with LCD_COMMAND_ENTRY_MODE_SET using bitwise OR
 * @{
 */
#define LCD_ENTRY_INCREMENT              (0x02) ///< I/D flag: 1 = cursor moves right each write
#define LCD_ENTRY_SHIFT                  (0x01) ///< S flag: 1 = shift display on each write
/** @} */

/**
 * @name Wake up nibbles
 *
 * @{
 */
#define LCD_INIT_WAKE_NIBBLE             (0x03) /// sent 3x during wake-up, per flowchart
#define LCD_INIT_4BIT_MODE_NIBBLE        (0x02) /// switches controller to 4-bit mode
/** @} */

/**
 * @name HD44780 instruction set
 * Base command values from the controller's instruction table
 * Combine with the matching flag group below using bitwise OR operation
 * @{
 */
#define LCD_COMMAND_FUNCTION_SET         (0x20)
#define LCD_COMMAND_CLEAR_DISPLAY        (0x01)
#define LCD_COMMAND_ENTRY_MODE_SET       (0x04)
#define LCD_COMMAND_DISPLAY_CONTROL      (0x08)
#define LCD_COMMAND_SHIFT                (0x10)
#define LCD_COMMAND_SET_CGRAM_ADDRESS    (0x40)
#define LCD_COMMAND_SET_DDRAM_ADDRESS    (0x80)
/** @} */

/**
 * @name Display Control flags
 * Combine with LCD_COMMAND_DISPLAY_CONTROL using bitwise OR
 * @{
 */
#define LCD_DISPLAY_ON                   (0x04) ///< D flag: display on
#define LCD_CURSOR_ON                    (0x02) ///< C flag: cursor visible
#define LCD_BLINK_ON                     (0x01) ///< B flag: cursor blinks
/** @} */

/**
 * @name Cursor and Display Shift flags
 * Combine with LCD_COMMAND_SHIFT using bitwise OR
 * @{
 */
#define LCD_SHIFT_DISPLAY                (0x08) ///< S/C flag: shift the whole display
#define LCD_SHIFT_CURSOR                 (0x00) ///< S/C flag: shift the cursor only
#define LCD_SHIFT_RIGHT                  (0x04) ///< R/L flag: shift right
#define LCD_SHIFT_LEFT                   (0x00) ///< R/L flag: shift left
/** @} */

/**
 * @name Display geometry
 * DDRAM row base addresses are dimesions of standard 16x2 LCD display.
 * Combine row address with a column offset and LCD_COMMAND_SET_DDRAM_ADDRESS to position cursor
 * @{
 */
#define LCD_ROW0_ADDRESS                 (0x00)  ///< DDRAM base address of row 0
#define LCD_ROW1_ADDRESS                 (0x40) ///< DDRAM base address of row 1
#define LCD_COLUMNS                      16     ///< visible columns per row
#define LCD_ROWS                         2      ///< visible rows
/** @} */


struct lcd_t
{
    pcf8574_t *expander;
    uint8_t backlight;
    uint8_t columns;
    uint8_t rows;
};

static void delay_us(uint32_t microseconds);
static void delay_ms(uint32_t miliseconds);
static int byte_send_local(lcd_t *lcd, uint8_t byte, uint8_t mode);
static int pulse_enable_local(lcd_t *lcd, uint8_t byte);
static int nibble_send_local(lcd_t *lcd, uint8_t nibble, uint8_t mode);
static int data_send_local(lcd_t *lcd, uint8_t byte);
static int command_send_local(lcd_t *lcd, uint8_t byte);

static void delay_ms(uint32_t miliseconds)
{
    struct timespec ts;
    ts.tv_sec = miliseconds / 1000UL;
    ts.tv_nsec = (miliseconds % 1000UL) * 1000000UL;
    while (nanosleep(&ts, &ts) == -1 && errno == EINTR);
}

static void delay_us(uint32_t microseconds)
{
    struct timespec ts;
    ts.tv_sec = microseconds / 1000000UL;
    ts.tv_nsec = (microseconds % 1000000UL) * 1000UL;
    while (nanosleep(&ts, &ts) == -1 && errno == EINTR);
}

static int byte_send_local(lcd_t *lcd, uint8_t byte, uint8_t mode)
{
    if (nibble_send_local(lcd, (byte >> 4), mode) == -1)
    {
        return -1;
    }
    if (nibble_send_local(lcd, (byte & 0x0F), mode) == -1)
    {
        return -1;
    }
    return 0;
}

static int command_send_local(lcd_t *lcd, uint8_t byte)
{
    return byte_send_local(lcd, byte, LCD_MODE_COMMAND);
}

static int data_send_local(lcd_t *lcd, uint8_t byte)
{
    return byte_send_local(lcd, byte, LCD_MODE_DATA);
}

static int pulse_enable_local(lcd_t *lcd, uint8_t byte)
{
    if ((pcf8574_write(lcd->expander, byte & ~LCD_PIN_ENABLE)) == -1 )
    {
        return -1;
    }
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

static int nibble_send_local(lcd_t *lcd, uint8_t nibble, uint8_t mode)
{
    if ((pulse_enable_local(lcd, (uint8_t)((nibble & 0x0F) << 4) | mode | lcd->backlight)) == -1)
    {
        return -1;
    }
    return 0;
}

lcd_t *lcd_init(const char *bus_path, uint8_t i2c_address)
{
    lcd_t *lcd = malloc(sizeof(lcd_t));
    if (lcd == NULL)
    {
        goto ERROR_EXIT_FREE_LCD;
    }
    lcd->expander = malloc(sizeof(pcf8574_t));
    if (lcd->expander == NULL)
    {
        goto ERROR_EXIT_FREE_EXPANDER;
    }
    lcd->expander->fd = -1;
    lcd->backlight = LCD_PIN_BACKLIGHT;
    lcd->rows = LCD_ROWS;
    lcd->columns = LCD_COLUMNS;
    if ((pcf8574_open(lcd->expander, bus_path, i2c_address)) == -1)
    {
        goto ERROR_EXIT_FREE_EXPANDER;
    }
    delay_ms(50);

    if (nibble_send_local(lcd, LCD_INIT_WAKE_NIBBLE,LCD_MODE_COMMAND) == -1)
    {
        goto ERROR_EXIT_CLOSE_BUS;
    }
    delay_ms(5);

    if (nibble_send_local(lcd, LCD_INIT_WAKE_NIBBLE,LCD_MODE_COMMAND) == -1)
    {
        goto ERROR_EXIT_CLOSE_BUS;
    }
    delay_us(100);

    if (nibble_send_local(lcd, LCD_INIT_WAKE_NIBBLE,LCD_MODE_COMMAND) == -1)
    {
        goto ERROR_EXIT_CLOSE_BUS;
    }
    delay_us(100);

    if (nibble_send_local(lcd, LCD_INIT_4BIT_MODE_NIBBLE, LCD_MODE_COMMAND) == -1)
    {
        goto ERROR_EXIT_CLOSE_BUS;
    }
    delay_us(100);

    if (command_send_local(lcd, LCD_COMMAND_FUNCTION_SET | LCD_FUNCTION_2LINE) == -1)
    {
        goto ERROR_EXIT_CLOSE_BUS;
    }
    delay_us(50);

    if (command_send_local(lcd, LCD_COMMAND_DISPLAY_CONTROL) == -1)
    {
        goto ERROR_EXIT_CLOSE_BUS;
    }
    delay_us(50);

    if (command_send_local(lcd, LCD_COMMAND_CLEAR_DISPLAY) == -1)
    {
        goto ERROR_EXIT_CLOSE_BUS;
    }
    delay_ms(2);

    if (command_send_local(lcd, LCD_COMMAND_ENTRY_MODE_SET | LCD_ENTRY_INCREMENT) == -1)
    {
        goto ERROR_EXIT_CLOSE_BUS;
    }
    delay_us(50);

    if (command_send_local(lcd, LCD_COMMAND_DISPLAY_CONTROL | LCD_DISPLAY_ON) == -1)
    {
        goto ERROR_EXIT_CLOSE_BUS;
    }
    delay_us(50);

    return lcd;

    ERROR_EXIT_FREE_LCD:
        free(lcd);
        return NULL;

    ERROR_EXIT_FREE_EXPANDER:
        free(lcd->expander);
        free(lcd);
        return NULL;

    ERROR_EXIT_CLOSE_BUS:
        pcf8574_close(lcd->expander);
        free(lcd->expander);
        free(lcd);
        return NULL;
}

int lcd_close(lcd_t *lcd)
{
    if (lcd == NULL || lcd->expander == NULL)
    {
        return 0;
    }
    int result = pcf8574_close(lcd->expander);
    free(lcd->expander);
    free(lcd);
    return result;
}

int lcd_print_string(lcd_t *lcd, const char *string)
{
    if (lcd == NULL || lcd->expander == NULL || string == NULL)
    {
        errno = EINVAL;
        return -1;
    }
    const char *string_ptr = string;
    for (string_ptr; *string_ptr != '\0'; string_ptr++)
    {
        if (data_send_local(lcd, (uint8_t)*string_ptr) == -1)
        {
            return -1;
        }
    }
    return 0;
}

int lcd_clear_display(lcd_t *lcd)
{
    if (lcd == NULL || lcd->expander == NULL)
    {
        errno = EINVAL;
        return -1;
    }
    if (command_send_local(lcd, LCD_COMMAND_CLEAR_DISPLAY) == -1)
    {
        return -1;
    }
    delay_ms(2);
    return 0;
}

int lcd_set_cursor(lcd_t *lcd, uint8_t column, uint8_t row)
{
    if (lcd == NULL || lcd->expander == NULL)
    {
        errno = EINVAL;
        return -1;
    }
    if (column >= lcd->columns || row >= lcd->rows)
    {
        errno = EINVAL;
        return -1;
    }

    uint8_t row_base_address;
    if (row == 0)
    {
        row_base_address = LCD_ROW0_ADDRESS;
    }
    else
    {
        row_base_address = LCD_ROW1_ADDRESS;
    }
    uint8_t final_address = row_base_address + column;
    if (command_send_local(lcd, LCD_COMMAND_SET_DDRAM_ADDRESS | final_address) == -1)
    {
        return -1;
    }
    delay_us(50);

    return 0;
}


