/* ========================================================================== */
/*         Exp15_3.c : Visiting Count on Graphic LCD by Random Number         */
/* ========================================================================== */
/*                         Designed and programmed by Duck-Yong Yoon in 2005. */

#include <stdbool.h>
#include <stdlib.h>

#include <glcd5x7.h>

static uint8_t table[8][20]; // visiting count variables

int main(void)
{
    bool visit_flag;
    uint8_t x, y, i, j, count;
    uint16_t seed, random;

    Kit_initialize(); // initialize OK-128 kit
    Delay_ms(50);     // wait for system stabilization
    LCD_initialize(); // initialize text LCD module

    GLCD_clear();                // initialize GLCD screen
    glcd5x7_cursor_flag = false; // cursor off

    LCD_string(0x80, "Graphic LCD Test"); // display title on text LCD
    LCD_string(0xC0, " Visiting Count ");
    Beep();

    for (i = 0; i <= 7; i++) { // clear visit room
        for (j = 0; j <= 19; j++) {
            table[i][j] = 0;
        }
    }

    visit_flag = false;
    x = 4; // starting position
    y = 10;

    seed = ((uint16_t)RTC_SECOND) << 8; // make seed of random number
    seed += (uint16_t)RTC_SECOND;
    seed *= (uint16_t)RTC_SECOND;
    seed -= (uint16_t)RTC_MINUTE;
    seed += (uint16_t)RTC_HOUR;
    srand(seed); // initialize random number

    while (!visit_flag) {
        bool moved = false;

        random = (uint16_t)rand(); // get random number (0..0x7FFF)

        if (random <= 0x1FFFU) { // 0x0000 - 0x1FFF
            if (y != 19) {
                y++;
                moved = true;
            }
        } else if (random <= 0x3FFFU) { // 0x2000 - 0x3FFF
            if (y != 0) {
                y--;
                moved = true;
            }
        } else if (random <= 0x5FFFU) { // 0x4000 - 0x5FFF
            if (x != 7) {
                x++;
                moved = true;
            }
        } else { // 0x6000 - 0x7FFF
            if (x != 0) {
                x--;
                moved = true;
            }
        }

        if (moved &&
            (table[x][y] < 255U)) { // saturate instead of wrapping to 0
            table[x][y]++;
        }

        for (i = 0; i <= 7; i++) { // display visiting count
            for (j = 0; j <= 19; j++) {
                count = table[i][j];
                if (count >= 62) {
                    count = '*';
                } else if (count >= 36) {
                    count = (uint8_t)(count - 36 + 'a');
                } else if (count >= 10) {
                    count = (uint8_t)(count - 10 + 'A');
                } else {
                    count = (uint8_t)(count + '0');
                }

                GLCD5x7_xy(i, j);
                GLCD5x7_character(count);
            }
        }

        Delay_ms(100);

        visit_flag = true; // check end
        for (i = 0; i <= 7; i++) {
            for (j = 0; j <= 19; j++) {
                if (table[i][j] == 0) {
                    visit_flag = false;
                }
            }
        }
    }

    Beep(); // complete sound
    while (true) {
    }
}
