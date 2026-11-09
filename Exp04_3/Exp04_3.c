/* ========================================================================== */
/*                 Exp04_3.c : Timer/Counter1 and 3 Interrupt                 */
/* ========================================================================== */
/*                         Designed and programmed by Duck-Yong Yoon in 2005. */

#include <avr/interrupt.h>
#include <stdbool.h>
#include <util/atomic.h>

#include <ok128.h>

static volatile uint16_t OC1A_count, OC3A_count; // interrupt counter

ISR(TIMER1_COMPA_vect)
{                  /* OC1A interrupt function */
    PORTB ^= 0x80; // toggle LED4
    OC1A_count++;  // increment OC1A interrupt count
}

ISR(TIMER3_COMPA_vect)
{                  /* OC3A interrupt function */
    PORTB ^= 0x40; // toggle LED3
    OC3A_count++;  // increment OC3A interrupt count
}

int main(void)
{
    uint16_t c1, c3;

    Kit_initialize(); // initialize OK-128 kit
    Delay_ms(50);     // wait for system stabilization
    LCD_initialize(); // initialize text LCD module

    LCD_string(0x80, "OC1A(1Hz) =00000"); // display title
    LCD_string(0xC0, "OC3A(5Hz) =00000");
    Beep();

    PORTB = 0xC0;   // LED4 and 3 on
    OC1A_count = 0; // initialize counters before enabling interrupts
    OC3A_count = 0;

    TCCR1A = 0x00; // CTC mode(4), don't output OC1A
    TCCR1B = 0x0C; // 16MHz/256/(1+62499) = 1Hz
    TCCR1C = 0x00;
    OCR1A = 62499;
    TCNT1 = 0x0000; // clear Timer/Counter1

    TCCR3A = 0x00; // CTC mode(4), don't output OC3A
    TCCR3B = 0x0C; // 16MHz/256/(1+12499) = 5Hz
    TCCR3C = 0x00;
    OCR3A = 12499;
    TCNT3 = 0x0000; // clear Timer/Counter3

    TIFR = 0xFF; // clear pending interrupt flags (write-1-to-clear)
    ETIFR = 0xFF;
    TIMSK = 0x10;  // enable OC1A interrupt
    ETIMSK = 0x10; // enable OC3A interrupt
    sei();         // global interrupt enable

    while (true) {
        ATOMIC_BLOCK(ATOMIC_RESTORESTATE)
        {
            c1 = OC1A_count;
            c3 = OC3A_count;
        }
        LCD_command(0x8B); // display OC1A interrupt count
        LCD_5dec(c1);
        LCD_command(0xCB); // display OC3A interrupt count
        LCD_5dec(c3);
    }
}
