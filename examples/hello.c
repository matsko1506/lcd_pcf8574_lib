#include "lcd.h"
#include <unistd.h>
#include <stdio.h>

int main(void)
{
    lcd_t *lcd = lcd_init("/dev/i2c-1", 0x27);
    if (lcd == NULL)
    {
        perror("lcd_init");
        return 1;
    }

    lcd_print_string(lcd, "Hello, world!");
    lcd_set_cursor(lcd, 0, 1);
    lcd_print_string(lcd, "lcd_pcf8547_lib");

    sleep(60);
    lcd_clear_display(lcd);

    lcd_close(lcd);
    return 0;
}