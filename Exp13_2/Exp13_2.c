/* ========================================================================== */
/*         Exp13_2.c : Display Different Characters on 7-Segment LED          */
/* ========================================================================== */
/*                         Designed and programmed by Duck-Yong Yoon in 2005. */

#include <stdbool.h>

#include <ok128.h>

int main(void)
{
    uint8_t i, j, k, digit;

    Kit_initialize(); // initialize OK-128 kit
    Delay_ms(50);     // wait for system stabilization
    LCD_initialize(); // initialize text LCD module

    LCD_string(0x80, " 7-SEGMENT LED  "); // display title
    LCD_string(0xC0, "                ");

    while (true) {
        Beep();

        for (i = 0; i < 250; i++) {                  // display for 2 sec
            for (j = 0, digit = 0x80; j <= 7; j++) { // display from 0 to 7
                LCD_DATABUS = Bin2LED(j);
                DIG_SELECT = digit;
                digit = digit >> 1;
                Delay_ms(1);
            }
        }

        for (i = 0; i < 250; i++) {                   // display for 2 sec
            for (j = 8, digit = 0x80; j <= 15; j++) { // display from 8 to F
                LCD_DATABUS = Bin2LED(j);
                DIG_SELECT = digit;
                Delay_ms(1);
                digit = digit >> 1;
            }
        }

        for (k = 0; k <= 8; k++) {      // display shift left
            for (i = 0; i < 125; i++) { // display for 1 sec
                for (j = 0, digit = 0x80; j <= 7; j++) {
                    LCD_DATABUS = (uint8_t)(Bin2LED((uint8_t)(k + j)) | 0x01U);
                    DIG_SELECT = digit;
                    Delay_ms(1);
                    digit = digit >> 1;
                }
            }
        }

        DIG_SELECT = 0x00; // clear 7-segment LED
    }
}
