/* ========================================================================== */
/*            Exp13_1.c : Display Same Characters on 7-Segment LED            */
/* ========================================================================== */
/*                         Designed and programmed by Duck-Yong Yoon in 2005. */

#include <stdbool.h>

#include <ok128.h>

int main(void)
{
    static const uint8_t seg_seq[8] = { 0x04, 0x80, 0x40, 0x02,
                                        0x08, 0x10, 0x20, 0x02 };
    static const uint8_t dig_masks[3] = { 0xFF, 0xAA, 0x55 };
    uint8_t i, k;

    Kit_initialize(); // initialize OK-128 kit
    Delay_ms(50);     // wait for system stabilization
    LCD_initialize(); // initialize text LCD module

    LCD_string(0x80, " 7-SEGMENT LED  "); // display title
    LCD_string(0xC0, "                ");

    while (true) {
        Beep();
        DIG_SELECT = 0xFF; // select all digits

        for (i = 0; i <= 0x0F; i++) { // display from 0 to F
            LCD_DATABUS = Bin2LED(i);
            Delay_ms(1000);
        }

        LCD_DATABUS = Bin2LED('-'); // display "-"
        Delay_ms(1000);
        LCD_DATABUS = Bin2LED('.'); // display "."
        Delay_ms(1000);

        for (i = 0; i < 3; i++) { // display figure-8 segment pattern
            DIG_SELECT = dig_masks[i];
            for (k = 0; k < 8; k++) {
                LCD_DATABUS = seg_seq[k];
                Delay_ms(100);
            }
        }
    }
}
