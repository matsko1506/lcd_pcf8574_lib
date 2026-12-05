#include <stdio.h>
#include "lcd.h"
#include <stdlib.h>
#include <unistd.h>

int main(void)
{

    lcd_t *lcd = lcd_init("/dev/i2c-1", 0x27);
    if (lcd == NULL) { perror("lcd_init"); return 1; }
    char string[16];
    for (int i = 0; i < 69; i++)
    {
        snprintf(string, sizeof(string), "%d", i);
        lcd_print_string(lcd, string);
        sleep(1);
        lcd_clear_display(lcd);
    }

    lcd_close(lcd);
}