#include "pcf8574_h"
#include <fcntl.h>
#include <unistd.h>
#include "sys/ioctl.h"
#include "linux/i2c-dev.h"
#include <errno.h>

