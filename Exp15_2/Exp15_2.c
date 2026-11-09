/* ========================================================================== */
/*       Exp15_2.c : ASCII(English)-Only Display on Graphic LCD Module        */
/* ========================================================================== */
/*                         Designed and programmed by Duck-Yong Yoon in 2005. */

#include <stdbool.h>

#include <glcd5x7.h>

int main(void)
{
    uint8_t i;

    Kit_initialize(); // initialize OK-128 kit
    Delay_ms(50);     // wait for system stabilization
    LCD_initialize(); // initialize text LCD module

    GLCD_clear();                // initialize GLCD screen
    glcd5x7_cursor_flag = false; // cursor off

    LCD_string(0x80, "Graphic LCD Test"); // display title on text LCD
    LCD_string(0xC0, " ASCII(English) ");
    Beep();

    while (true) {
        GLCD5x7_string(0, 0, "  OK-128 Kit  V2.2  "); // display screen 1
        GLCD5x7_string(1, 0, "     03/01/2005     ");
        GLCD5x7_string(2, 0, "                    ");
        GLCD5x7_string(3, 0, "     Designed by    ");
        GLCD5x7_string(4, 0, "   Duck-Yong Yoon.  ");
        GLCD5x7_string(5, 0, "                    ");
        GLCD5x7_string(6, 0, "      Made by       ");
        GLCD5x7_string(7, 0, " Ohm Publishing Co. ");
        Delay_ms(5000);

        GLCD5x7_string(0, 0, "     Hyundai LCD    "); // display screen 2
        GLCD5x7_string(1, 0, "    HG12605NY-LY    ");
        GLCD5x7_string(2, 0, "                    ");
        GLCD5x7_string(3, 0, "    Yellow/Green    ");
        GLCD5x7_string(4, 0, " LED Backlight Type ");
        GLCD5x7_string(5, 0, "                    ");
        GLCD5x7_string(6, 0, "128 x 64 Graphic LCD");
        GLCD5x7_string(7, 0, " 6x8 Box, 5x7 ASCII ");
        Delay_ms(5000);

        GLCD5x7_string(0, 0, "===================="); // display screen 3
        GLCD5x7_string(1, 0, "  ASCII Characters  ");
        GLCD5x7_string(2, 0, "====================");
        GLCD5x7_string(7, 0, "                    ");

        GLCD5x7_xy(3, 0);
        for (i = 0x20; i < 0x7F; i++) { // from 0x20 to 0x7E
            GLCD5x7_character(i);
        }

        Delay_ms(5000);
    }
}
