/* ========================================================================== */
/*         Exp06_2.c : Digital Clock on LCD Module and 7-Segment LED          */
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
    uint8_t h, m, s, ap;
    bool update;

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
        ATOMIC_BLOCK(ATOMIC_RESTORESTATE)
        {
            h = hour;
            m = minute;
            s = second;
            ap = ampm;
            update = tick_flag;
            tick_flag = false;
        }

        if (update) {
            DIG_SELECT = 0x00; // blank 7-segment before sharing LCD_DATABUS
            LCD_command(0xC2);
            LCD_02dec(h);
            LCD_command(0xC5);
            LCD_02dec(m);
            LCD_command(0xC8);
            LCD_02dec(s);
            LCD_command(0xCB);
            LCD_data(ap);
        }

        LCD_DATABUS = Bin2LED(h / 10); // display hour on 7-segment LED
        DIG_SELECT = 0x80;
        Delay_ms(1);
        LCD_DATABUS = Bin2LED(h % 10);
        DIG_SELECT = 0x40;
        Delay_ms(1);
        LCD_DATABUS = Bin2LED('-');
        DIG_SELECT = 0x20;
        Delay_ms(1);
        LCD_DATABUS = Bin2LED(m / 10); // display minute on 7-segment LED
        DIG_SELECT = 0x10;
        Delay_ms(1);
        LCD_DATABUS = Bin2LED(m % 10);
        DIG_SELECT = 0x08;
        Delay_ms(1);
        LCD_DATABUS = Bin2LED('-');
        DIG_SELECT = 0x04;
        Delay_ms(1);
        LCD_DATABUS = Bin2LED(s / 10); // display second on 7-segment LED
        DIG_SELECT = 0x02;
        Delay_ms(1);
        LCD_DATABUS = Bin2LED(s % 10);
        DIG_SELECT = 0x01;
        Delay_ms(1);
    }
}
