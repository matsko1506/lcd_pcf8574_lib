cmake_minimum_required(VERSION 3.16)
project(lcd_pcf8574_lib LANGUAGES C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

add_library(lcd src/lcd.c src/pcf8574.h)
target_include_directories(lcd
        PUBLIC include
        PRIVATE src)
target_compile_options(lcd PRIVATE -Wall -Wextra)

add_executable(hello examples/hello.c)
target_link_libraries(hello PRIVATE lcd)
target_compile_options(hello PRIVATE -Wall -Wextra)

add_executable(pcf_test examples/pcf_test.c src/pcf8574.c) #TEST
target_include_directories(pcf_test PRIVATE src)           #TEST
target_compile_options(pcf_test PRIVATE -Wall -Wextra)     #TEST