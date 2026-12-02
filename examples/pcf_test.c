#include "pcf8574.h"
#include <stdio.h>
#include <unistd.h>
#include <errno.h>
#include <linux/limits.h>

#define ADDRESS_I2C 0x27
#define PATH_I2C "/dev/i2c-1"
#define BACKLIGHT_ON 0x08
#define BACKLIGHT_OFF 0x00

int main(int argc, char **argv)
{
    pcf8574_t handle;
    handle.fd = -1;

    int result = pcf8574_open(&handle, PATH_I2C, ADDRESS_I2C);
    if (result == -1)
    {
        perror("pcf8574_open");
        return -1;
    }
    if (result == 0)
    {
        for (int i = 0; i < 10; i++)
        {

            pcf8574_write(&handle, BACKLIGHT_OFF);
            sleep(1);
            pcf8574_write(&handle, BACKLIGHT_ON);
            sleep(1);

        }
    }
    return 0;
}