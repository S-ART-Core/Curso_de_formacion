# B3/examples/ch04_pico/ex01_pico_blink/CMakeLists.txt
cmake_minimum_required(VERSION 3.16)
include($ENV{PICO_SDK_PATH}/external/pico_sdk_import.cmake)

project(ex01_pico_blink C CXX ASM)
set(CMAKE_C_STANDARD 11)
pico_sdk_init()

add_executable(ex01_pico_blink main.c)
target_link_libraries(ex01_pico_blink pico_stdlib)
pico_enable_stdio_usb(ex01_pico_blink 1)
pico_enable_stdio_uart(ex01_pico_blink 0)
pico_add_extra_outputs(ex01_pico_blink) # Genera .elf, .bin y .uf2
