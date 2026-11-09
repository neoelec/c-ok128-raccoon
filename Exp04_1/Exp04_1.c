/* ========================================================================== */
/*                 Exp04_1.c : Timer/Counter1 Interrupt(1Hz)                  */
/* ========================================================================== */
/*                         Designed and programmed by Duck-Yong Yoon in 2005. */

#include <avr/interrupt.h>
#include <stdbool.h>

#include <ok128.h>

ISR(TIMER1_COMPA_vect)
{                  /* OC1A interrupt function */
    PORTB ^= 0x80; // toggle LED4
}

int main(void)
{
    Kit_initialize(); // initialize OK-128 kit
    Delay_ms(50);     // wait for system stabilization
    LCD_initialize(); // initialize text LCD module

    LCD_string(0x80, "     Timer1     "); // display title
    LCD_string(0xC0, " 1 Hz Interrupt ");
    Beep();

    PORTB = 0x80; // LED4 on

    TCCR1A = 0x00; // CTC mode(4), don't output OC1A
    TCCR1B = 0x0C; // 16MHz/256/(1+62499) = 1Hz
    TCCR1C = 0x00;
    OCR1A = 62499;
    TCNT1 = 0x0000; // clear Timer/Counter1

    TIFR = 0xFF; // clear pending interrupt flags (write-1-to-clear)
    ETIFR = 0xFF;
    TIMSK = 0x10; // enable OC1A interrupt
    ETIMSK = 0x00;
    sei(); // global interrupt enable

    while (true) {
        ; // wait interrupt
    }
}
