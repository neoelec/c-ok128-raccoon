/* ========================================================================== */
/*                Exp06_1.c : Digital Clock on Text LCD Module                */
/* ========================================================================== */
/*                         Designed and programmed by Duck-Yong Yoon in 2005. */

#include <avr/interrupt.h>
#include <stdbool.h>
#include <util/atomic.h>

#include <ok128.h>

static volatile uint8_t second, minute, hour, ampm;
static volatile bool tick_flag;

ISR(TIMER1_COMPA_vect)
{                       /* OC1A interrupt function */
    second++;           // increment second
    if (second == 60) { // if second = 60, second = 0
        second = 0;
        minute++;           // increment minute
        if (minute == 60) { // if minute = 60, minute = 0
            minute = 0;
            hour++;           // increment hour
            if (hour == 13) { // if hour = 13, hour = 1
                hour = 1;
            }

            if (hour == 12) { // if hour = 12, adjust AM/PM
                ampm = (ampm == 'A') ? 'P' : 'A';
            }
        }
    }

    tick_flag = true;
}

int main(void)
{
    Kit_initialize(); // initialize OK-128 kit
    Delay_ms(50);     // wait for system stabilization
    LCD_initialize(); // initialize text LCD module

    LCD_string(0x80, " Digital Clock  "); // display title
    LCD_string(0xC0, "  12:00:00 AM   ");

    hour = 12; // initial time
    minute = 0;
    second = 0;
    ampm = 'A';
    tick_flag = false;

    TCCR1A = 0x00; // CTC mode(4), don't output OC1A
    TCCR1B = 0x0C; // 16MHz/256/(1+62499) = 1Hz
    TCCR1C = 0x00;
    OCR1A = 62499;
    TCNT1 = 0x0000;

    TIFR = 0xFF; // clear pending interrupt flags (write-1-to-clear)
    ETIFR = 0xFF;
    TIMSK = 0x10; // enable OC1A interrupt
    ETIMSK = 0x00;
    sei(); // global interrupt enable

    while (true) {
        if (tick_flag) {
            uint8_t h, m, s, ap;

            ATOMIC_BLOCK(ATOMIC_RESTORESTATE)
            {
                h = hour;
                m = minute;
                s = second;
                ap = ampm;
                tick_flag = false;
            }
            LCD_command(0xC2);
            LCD_02dec(h);
            LCD_command(0xC5);
            LCD_02dec(m);
            LCD_command(0xC8);
            LCD_02dec(s);
            LCD_command(0xCB);
            LCD_data(ap);
        }
    }
}
