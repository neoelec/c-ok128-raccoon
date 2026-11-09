/* ========================================================================== */
/*             Exp03_4.c : Floating Point Number Display Program              */
/* ========================================================================== */
/*                         Designed and programmed by Duck-Yong Yoon in 2005. */

#include <stdbool.h>

#include <ok128.h>

int main(void)
{
    uint8_t i, j;
    float x, y;

    Kit_initialize(); // initialize OK-128 kit
    Delay_ms(50);     // wait for system stabilization
    LCD_initialize(); // initialize text LCD module

    while (true) {
        LCD_string(0x80, " FLOAT MULTIPLY "); // display title
        LCD_string(0xC0, "0.0 x 0.0 =00.00");
        Beep();
        Delay_ms(1000);

        x = 0.0f; // initial floating-point number

        for (i = 1; i <= 9; i++) {
            x += 1.1f;
            y = 0.0f;
            for (j = 1; j <= 9; j++) {
                y += 1.1f;
                LCD_command(0xC0);
                LCD_1dec1(x); // display multiplicand
                LCD_command(0xC6);
                LCD_1dec1(y); // display multiplier
                LCD_command(0xCB);
                LCD_2dec2(x * y); // display multiplication
                Delay_ms(1000);
            }
        }
    }
}
