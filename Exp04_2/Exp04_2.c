/* ========================================================================== */
/*                Exp04_2.c : Timer/Counter0 Interrupt(250Hz)                 */
/* ========================================================================== */
/*                         Designed and programmed by Duck-Yong Yoon in 2005. */

#include <avr/interrupt.h>
#include <stdbool.h>

#include <ok128.h>

static volatile uint8_t interrupt_count; // interrupt counter

ISR(TIMER0_COMP_vect)
{                  /* OC0 interrupt function */
    PORTB ^= 0x80; // toggle LED4
    interrupt_count--;
    if (interrupt_count == 0) { // 250th interrupt ?
        interrupt_count = 250;  // if yes, toggle LED3
        PORTB ^= 0x40;
    }
}

int main(void)
{
    Kit_initialize(); // initialize OK-128 kit
    Delay_ms(50);     // wait for system stabilization
    LCD_initialize(); // initialize text LCD module

    LCD_string(0x80, "     Timer0     "); // display title
    LCD_string(0xC0, "250 Hz Interrupt");
    Beep();

    PORTB = 0xC0;          // LED4 and 3 on
    interrupt_count = 250; // initialize counter before enabling interrupts

    TCCR0 = 0x0E; // CTC mode(2), don't output OC0
    ASSR = 0x00;  // use internal clock
    OCR0 = 249;   // 16MHz/256/(1+249) = 250Hz
    TCNT0 = 0x00; // clear Timer/Counter0

    TIFR = 0xFF;  // clear pending interrupt flags (write-1-to-clear)
    TIMSK = 0x02; // enable OC0 interrupt
    sei();        // global interrupt enable

    while (true) {
        ; // wait interrupt
    }
}
