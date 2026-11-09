/* ========================================================================== */
/*                     Exp02_2.c : Key Input Program (2)                      */
/* ========================================================================== */
/*                         Designed and programmed by Duck-Yong Yoon in 2005. */

#include <stdbool.h>

#include <ok128.h>

int main(void)
{
    uint8_t key;

    Kit_initialize(); // initialize OK-128 kit
    Delay_ms(50);     // wait for system stabilization
    LCD_initialize(); // initialize text LCD module

    LCD_string(0x80, "   KEY INPUT    "); // display title
    LCD_string(0xC0, "PORTF = 11110000");
    Beep();

    while (true) {
        key = Key_input(); // key input
        switch (key) {
        case 0xE0:
        case 0xD0:
        case 0xB0:
        case 0x70:
            PORTB = key ^ 0xF0;
            LCD_command(0xC8);
            LCD_08bin(key);
            break;
        default:
            break;
        }
    }
}
