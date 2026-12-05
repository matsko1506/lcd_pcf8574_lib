#include <stdio.h>
#include "lcd.h"
#include <unistd.h>

int main(void)
{
    lcd_t *lcd = lcd_init("/dev/i2c-1", 0x27);
    if (lcd == NULL)
    {
        perror("lcd_init");
        return 1;
    }

    if (lcd_print_string(lcd, "Row 0") == -1)
    {
        perror("lcd_print_string (row 0)");
    }

    if (lcd_set_cursor(lcd, 0, 1) == -1)   // check this matches your (column, row) order
    {
        perror("lcd_set_cursor");
    }

    if (lcd_print_string(lcd, "Row 1") == -1)
    {
        perror("lcd_print_string (row 1)");
    }

    sleep(3);

    if (lcd_clear_display(lcd) == -1)
    {
        perror("lcd_clear_display");
    }

    sleep(1);

    lcd_close(lcd);
    return 0;
}