/* ========================================================================== */
/*                 Exp16_2.c : Integer Number Display Program                 */
/* ========================================================================== */
/*                         Designed and programmed by Duck-Yong Yoon in 2005. */

#include <stdbool.h>

#include <glcd128.h>

static void GLCD_2dec(uint8_t number) /* display 2-digit decimal number */
{
    uint8_t i;

    i = number / 10; // 10^1
    if (i == 0) {
        GLCD_English(' ');
    } else {
        GLCD_English(i + '0');
    }

    i = number % 10; // 10^0
    GLCD_English(i + '0');
}

static void GLCD_3dec(uint16_t number) /* display 3-digit decimal number */
{
    uint16_t i;
    bool flag = false;

    i = number / 100; // 10^2
    if (i == 0) {
        GLCD_English(' ');
    } else {
        GLCD_English((uint8_t)(i + '0'));
        flag = true;
    }

    number = number % 100; // 10^1
    i = number / 10;
    if ((i == 0) && !flag) {
        GLCD_English(' ');
    } else {
        GLCD_English((uint8_t)(i + '0'));
    }

    i = number % 10; // 10^0
    GLCD_English((uint8_t)(i + '0'));
}

static void GLCD_4dec(uint16_t number) /* display 4-digit decimal number */
{
    uint16_t i;
    bool flag = false;

    i = number / 1000; // 10^3
    if (i == 0) {
        GLCD_English(' ');
    } else {
        GLCD_English((uint8_t)(i + '0'));
        flag = true;
    }

    number = number % 1000; // 10^2
    i = number / 100;
    if ((i == 0) && !flag) {
        GLCD_English(' ');
    } else {
        GLCD_English((uint8_t)(i + '0'));
        flag = true;
    }

    number = number % 100; // 10^1
    i = number / 10;
    if ((i == 0) && !flag) {
        GLCD_English(' ');
    } else {
        GLCD_English((uint8_t)(i + '0'));
    }

    i = number % 10; // 10^0
    GLCD_English((uint8_t)(i + '0'));
}

static void GLCD_08bin(uint8_t number) /* display 8-bit binary number */
{
    int8_t bit;

    for (bit = 7; bit >= 0; bit--) {
        GLCD_English((uint8_t)(((number >> bit) & 0x01) + '0'));
    }
}

int main(void)
{
    uint8_t i, j;

    Kit_initialize(); // initialize OK-128 kit
    Delay_ms(50);     // wait for system stabilization
    LCD_initialize(); // initialize text LCD module

    GLCD_clear();        // initialize GLCD screen
    cursor_flag = false; // cursor off

    LCD_string(0x80, "Graphic LCD Test"); // display title
    LCD_string(0xC0, " Display Number ");

    while (true) {
        GLCD_string(0, 0, " ** 숫자표시 ** "); // display 8-bit integer
        GLCD_string(1, 0, "16진수= 0x00    ");
        GLCD_string(2, 0, "10진수= 000     ");
        GLCD_string(3, 0, " 2진수= 00000000");
        Beep();

        for (i = 1; i > 0; i++) { // integer number from 1 to 255
            GLCD_xy(1, 10);       // hexadecimal number
            GLCD_02hex(i);
            GLCD_xy(2, 8); // decimal number
            GLCD_3dec((uint16_t)i);
            GLCD_xy(3, 8); // binary number
            GLCD_08bin(i);
            Delay_ms(500);
        }

        GLCD_string(0, 0,
                    " **  구구단  ** "); // display multiplication table(1)
        GLCD_string(1, 0, "                ");
        GLCD_string(2, 0, "   0 x 0 = 00   ");
        GLCD_string(3, 0, "                ");
        Beep();

        for (i = 2; i <= 9; i++) {
            for (j = 1; j <= 9; j++) {
                GLCD_xy(2, 3); // display multiplicand
                GLCD_English(i + '0');
                GLCD_xy(2, 7); // display multiplier
                GLCD_English(j + '0');
                GLCD_xy(2, 11); // display multiplication
                GLCD_2dec(i * j);
                Delay_ms(1000);
            }
        }

        GLCD_string(0, 0,
                    "** 2자리 곱셈 **"); // display multiplication table(2)
        GLCD_string(1, 0, "                ");
        GLCD_string(2, 0, " 00 x 00 = 0000 ");
        GLCD_string(3, 0, "                ");
        Beep();

        for (i = 10; i <= 90; i += 10) {
            for (j = 10; j <= 90; j += 10) {
                GLCD_xy(2, 1); // display multiplicand
                GLCD_2dec(i);
                GLCD_xy(2, 6); // display multiplier
                GLCD_2dec(j);
                GLCD_xy(2, 11); // display multiplication
                GLCD_4dec((uint16_t)i * j);
                Delay_ms(1000);
            }
        }
    }
}
