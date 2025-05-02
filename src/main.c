#include <stdio.h>
#include "pico/stdlib.h"
#include "hardware/watchdog.h"
#include "ps2lib.h"
#include "scancodes.h"

int main()
{
    stdio_init_all();
    ps2lib_init();
    sleep_ms(1000);
    printf("PS/2 Keyboard Extended Test\n");

    while (1)
    {
        // Simple shift combination
        ps2lib_send_combo(PS2_KEY_LEFT_SHIFT, PS2_KEY_A);
        sleep_ms(1000);

        // Extended modifier example (Right Ctrl + B)
        ps2lib_send_extended_combo(PS2_KEY_RIGHT_CTRL, PS2_KEY_B);
        sleep_ms(1000);

        // Print Screen sequence
        ps2lib_send_byte(0xE0);
        ps2lib_send_byte(0x12);
        ps2lib_send_byte(0xE0);
        ps2lib_send_byte(PS2_KEY_PRINT_SCREEN);
        sleep_ms(1000);

        // Release Print Screen
        ps2lib_send_byte(0xE0);
        ps2lib_send_byte(0xF0);
        ps2lib_send_byte(PS2_KEY_PRINT_SCREEN);
        ps2lib_send_byte(0xE0);
        ps2lib_send_byte(0xF0);
        ps2lib_send_byte(0x12);
        sleep_ms(1000);

        // Arrow keys example
        ps2lib_press_extended(PS2_KEY_RIGHT_ARROW);
        ps2lib_release_extended(PS2_KEY_RIGHT_ARROW);
        sleep_ms(1000);

        // Complex combo: Ctrl+Alt+Delete
        ps2lib_press_key(PS2_KEY_LEFT_CTRL);
        ps2lib_press_key(PS2_KEY_LEFT_ALT);
        ps2lib_press_extended(PS2_KEY_DELETE);
        ps2lib_release_extended(PS2_KEY_DELETE);
        ps2lib_release_key(PS2_KEY_LEFT_ALT);
        ps2lib_release_key(PS2_KEY_LEFT_CTRL);
        sleep_ms(3000);
    }
}

void reset()
{
    watchdog_enable(100, false);
}
