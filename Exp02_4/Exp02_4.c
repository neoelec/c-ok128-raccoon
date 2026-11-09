/* ========================================================================== */
/*                           Exp02_4.c : Bit Access                           */
/* ========================================================================== */
/*                         Designed and programmed by Duck-Yong Yoon in 2005. */

#include <stdbool.h>

#include <ok128.h>

int main(void)
{
    Kit_initialize(); // initialize OK-128 kit

    while (true) {
        PORTB = (1 << 6) | (1 << 4); // LED1, 3 on
        Delay_ms(500);
        PORTB = _BV(7) | _BV(5); // LED2, 4 on
        Delay_ms(500);
    }
}
