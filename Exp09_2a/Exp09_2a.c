/* ========================================================================== */
/*          Exp09_2a.c : D/A Converter Sine Wave Output by Function           */
/* ========================================================================== */
/*                         Designed and programmed by Duck-Yong Yoon in 2005. */

#include <math.h>
#include <stdbool.h>

#include <ok128.h>

int main(void)
{
    uint8_t i;
    float x;

    Kit_initialize(); // initialize OK-128 kit
    Delay_ms(50);     // wait for system stabilization
    LCD_initialize(); // initialize text LCD module

    LCD_string(0x80, "  DAC0800 D/A   "); // display title
    LCD_string(0xC0, "   Sine Wave    ");

    while (true) {
        for (i = 0; i < 100; i++) { // output D/A
            x = 360.0f * (float)i / 100.0f;
            PORTB = (uint8_t)(128.0f + 127.0f * sinf((float)M_PI * x / 180.0f) +
                              0.5f);
        }
    }
}
