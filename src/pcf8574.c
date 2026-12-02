#include "pcf8574.h"
#include <fcntl.h>
#include <unistd.h>
#include <sys/ioctl.h>
#include <linux/i2c-dev.h>
#include <errno.h>


int pcf8574_open(pcf8574_t *handle, const char *bus_path, uint8_t i2c_address)
{
    if (handle == NULL || bus_path == NULL || i2c_address > 0x7F)
    {
        errno = EINVAL;
        return -1;
    }
    if (handle->fd >= 0)
    {
        errno = EBUSY;
        return -1;
    }
    int fd = open(bus_path, O_RDWR | O_CLOEXEC);
    if (fd < 0)
    {
        return -1;
    }
    if (ioctl(fd, I2C_SLAVE, i2c_address) < 0)
    {
        int saved_errno = errno;
        close(fd);
        errno = saved_errno;
        return -1;
    }
    handle->fd = fd;
    return 0;
}

int pcf8574_write(pcf8574_t *handle, uint8_t data)
{
    if (handle == NULL || handle->fd < 0)
    {
        errno = EINVAL;
        return -1;
    }

    if ( handle->fd <0 )
    {
        errno = EBADF;
        return -1;
    }
    ssize_t result = write(handle->fd, &data, 1);
    if (result == -1)
    {
        return -1;
    }
    if (result != 1)
    {
        errno = EIO;
        return -1;
    }
    return 0;
}

int pcf8574_close(pcf8574_t *handle)
{
    if (handle == NULL || handle->fd < 0)
    {
        return 0;
    }
    int result = close(handle->fd);
    handle->fd = -1;
    if (result == 0)
    {
        return 0;
    }
    else
    {
        return -1;
    }
}
