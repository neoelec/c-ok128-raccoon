/* ========================================================================== */
/*                 Exp03_3.c : Integer Number Display Program                 */
/* ========================================================================== */
/*                         Designed and programmed by Duck-Yong Yoon in 2005. */

#include <stdbool.h>

#include <ok128.h>

int main(void)
{
    uint8_t i, j;

    Kit_initialize(); // initialize OK-128 kit
    Delay_ms(50);     // wait for system stabilization
    LCD_initialize(); // initialize text LCD module

    while (true) {
        LCD_string(0x80, " INTEGER = 000  "); // display 8-bit integer
        LCD_string(0xC0, "= 00H = 00000000");
        Beep();

        for (i = 1; i > 0; i++) { // integer number from 1 to 255
            LCD_command(0x8B);    // decimal number
            LCD_3dec((uint16_t)i);
            LCD_command(0xC2); // hexadecimal number
            LCD_02hex(i);
            LCD_command(0xC8); // binary number
            LCD_08bin(i);
            Delay_ms(500);
        }

        LCD_string(0x80, " MULTI TABLE(1) "); // display multiplication table(1)
        LCD_string(0xC0, "   0 x 0 = 00   ");
        Beep();

        for (i = 2; i <= 9; i++) {
            for (j = 1; j <= 9; j++) {
                LCD_command(0xC3);
                LCD_data(i + '0'); // display multiplicand
                LCD_command(0xC7);
                LCD_data(j + '0'); // display multiplier
                LCD_command(0xCB);
                LCD_4dec(i * j); // display multiplication
                Delay_ms(1000);
            }
        }

        LCD_string(0x80, " MULTI TABLE(2) "); // display multiplication table(2)
        LCD_string(0xC0, " 00 x 00 = 0000 ");
        Beep();

        for (i = 10; i <= 90; i += 10) {
            for (j = 10; j <= 90; j += 10) {
                LCD_command(0xC1);
                LCD_2dec(i); // display multiplicand
                LCD_command(0xC6);
                LCD_2dec(j); // display multiplier
                LCD_command(0xCB);
                LCD_4dec((uint16_t)i * j); // display multiplication
                Delay_ms(1000);
            }
        }
    }
}
