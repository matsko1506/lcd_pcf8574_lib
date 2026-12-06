# lcd_pcf8574_lib

This is minimal, dependency free C11 library for driving a 16x2 HD44780 LCD through a PCF8574T I2C expander backpack. Library was written for Linux. Library was implemented for my homelab Raspberry Pi cluster.

> **Status:** early release ('v0.1.0').
>  The API works and has been tested on Raspberry Pi 4b, but will change in future.
> See [known limitations](#known-limitations).

## API
| Function | Purpose |
|---|---|
| `lcd_init(bus_path, address)` | Open the bus and run the HD44780 init sequence |
| `lcd_print_string(lcd, string)`| Print a string at the current cursor position |
| `lcd_set_cursor(lcd, column, row)` | Move the cursor to a specific cell |
| `lcd_clear_display(lcd)` | Clear the screen and return cursor home | 
| `lcd_close(lcd)` | Close the bus and release the handle | 

Full documentation is in [`include/lcd.h`](include/lcd.h) (Doxygen style comments).

## Hardware

- 16x2 HD44780 LCD display
- PCF8574T I2C backpack soldered or attached to LCD display
- Raspberry Pi 4B with I2C enabled

### Pin mapping

| PCF8574 pin | Bit | LCD signal |
|---|---|---|
| P0 | 0x01 | RS (register select) |
| P1 | 0x02 | RW (kept low - write only) |
| P2 | 0x04 | E (enable) |
| P3 | 0x08 | Backlight control |
| P4-P7 | 0x10-0x80 | D4-D7 (4-bit data bus) |

**Verify this against your own board** before use - some backpacks wire differently. A multimeter in continuity mode between the PCF8574 and the LCD is reliable way to check it.

### I2C address

Most of PCF8574T backpacks default to `0x27`. Confirm yours with:

```sh
i2cdetect -y 1
```
(see: https://forums.raspberrypi.com/viewtopic.php?t=343411)

## Building

Requires CMake 3.16+ and a C11 compiler. On Raspberry Pi OS:

```sh
sudo apt install build-essential cmake
```

```sh
cmake -S . -B build
cmake --build build
```
This produces the `lcd` static library and a `hello` example executable under `build/`.

### I2C permissions

Your user needs access to `/dev/i2c-1`:

```sh
sudo usermod -aG i2c $USER
```

Log out and back in for the group change to take effect.

## Usage
```c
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
    lcd_print_string(lcd, "lib_pcf8574_lib");

    sleep(3);
    lcd_clear_display(lcd);

    lcd_close(lcd);
    return 0;
}
```

Link against the `lcd` library target in your own `CMakeLists.txt`:

```cmake
target_link_libraries(your_target PRIVATE lcd)
```

### Example output

![LCD showing "Hello, world!" and the library name](images/demo.jpg)

## Known limitations

- `lcd_print_string` does not wrap text onto the second row, and does not truncate at the 16 column. Characters printed past those bounds are written to DDRAM but not shown
- The backlight is enabled by `lcd_init` and cannot be currently turned off or turned back on at runtime; there is no public backlight control function yet
- Only ASCII is supported. The HD44780 built-in character ROM doesn't map non-ASCII bytes (Polish diacritics for example).
- Not thread-safe: a given `lcd_t` must not be used from multiple threads concurrently without external synchronization
- Tested against the common PCF8574 backpack pin mapping only; other wirings will require adjusting the pin masks in `src/lcd.c`

## Project structure
```
lcd_pcf8574_lib/
├── CMakeLists.txt
├── images/             # images for README.md
├── include/
│   └── lcd.h           # public API
├── src/
│   ├── lcd.c           # HD44780 driver logic
│   ├── pcf8574.c       # PCF8574 I2C bus layer (internal)
│   └── pcf8574.h       # internal, not part of the public API
└── examples/
    └── hello.c         # usage example
```

## References

- [HD44780 datasheet](https://www.sparkfun.com/datasheets/LCD/HD44780.pdf)
- [PCF8574 pinout and datasheet](https://circuitdigest.com/article/16x2-lcd-display-module-pinout-datasheet)

## License

See [LICENSE](LICENSE).