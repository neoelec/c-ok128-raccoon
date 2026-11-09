/* ========================================================================== */
/*                      Exp01_1a.c : Basic C Program (1)                      */
/* ========================================================================== */
/*                         Designed and programmed by Duck-Yong Yoon in 2005. */

#include <stdbool.h>

#include <ok128.h>

int main(void)
{
    Kit_initialize(); // initialize OK-128 kit

    while (true) {
        PORTB = 0x50; // LED1, 3 on
        Delay_ms(500);
        PORTB = 0xA0; // LED2, 4 on
        Delay_ms(500);
    }
}
