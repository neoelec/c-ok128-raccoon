/* ========================================================================== */
/*                      Exp07_3.c : 119 Ambulance Sound                       */
/* ========================================================================== */
/*                         Designed and programmed by Duck-Yong Yoon in 2005. */

#include <stdbool.h>

#include <ok128.h>

int main(void)
{
    uint8_t i;

    Kit_initialize(); // initialize OK-128 kit
    Delay_ms(50);     // wait for system stabilization
    LCD_initialize(); // initialize text LCD module

    LCD_string(0x80, "   * SOUND *    "); // display title
    LCD_string(0xC0, " 119 Ambulance  ");

    TCCR3A = 0x40; // CTC mode(12), use OC3A
    TCCR3B = 0x1A; // f(OC3A) = 16MHz/8/2/(1+N)
    TCCR3C = 0x00;
    TCNT3 = 0x0000; // clear Timer/Counter3

    while (true) {
        for (i = 0; i < 5; i++) {
            TCCR3B = 0x1A; // speaker on
            while (TCNT3 >= 2082) {
                ; // avoid CTC wrap-around glitch
            }

            ICR3 = 2082;   // 480 Hz
            Delay_ms(500); // delay for 500 ms

            while (TCNT3 >= 2777) {
                ; // avoid CTC wrap-around glitch
            }

            ICR3 = 2777;   // 360 Hz
            Delay_ms(500); // delay for 500 ms
        }

        TCCR3B = 0x18;  // speaker off
        Delay_ms(1000); // delay for 1 sec
    }
}
