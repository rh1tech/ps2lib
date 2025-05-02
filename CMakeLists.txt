# == DO NOT EDIT THE FOLLOWING LINES for the Raspberry Pi Pico VS Code Extension to work ==
if(WIN32)
    set(USERHOME $ENV{USERPROFILE})
else()
    set(USERHOME $ENV{HOME})
endif()
set(sdkVersion 2.1.1)
set(toolchainVersion 14_2_Rel1)
set(picotoolVersion 2.1.1)
set(picoVscode ${USERHOME}/.pico-sdk/cmake/pico-vscode.cmake)
if (EXISTS ${picoVscode})
    include(${picoVscode})
endif()
# ====================================================================================
cmake_minimum_required(VERSION 3.13)
set(CMAKE_C_STANDARD 11)
set(CMAKE_CXX_STANDARD 17)

set(PICO_BOARD pico)
include(pico_sdk_import.cmake)

project(ps2lib C CXX ASM)
pico_sdk_init()

# Core source files (keyboard functionality)
add_executable(ps2lib
    src/main.c
    src/ps2lib.c
)

# Generate PIO headers
pico_generate_pio_header(ps2lib ${CMAKE_CURRENT_LIST_DIR}/src/ps2lib.pio)

# Compiler flags
target_compile_options(ps2lib PRIVATE -Wall -Wextra)

# GPIO configuration
add_compile_definitions(
    KBOUT=20 # Keyboard data pin
    PICO_PANIC_FUNCTION=reset
)

# Essential hardware libraries
target_link_libraries(ps2lib
    pico_stdlib
    hardware_gpio
    hardware_pio
    hardware_adc
    hardware_irq
    hardware_sync
    pico_stdio_usb
)

pico_enable_stdio_uart(ps2lib 1)
pico_add_extra_outputs(ps2lib)
