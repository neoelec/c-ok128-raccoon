/* ========================================================================== */
/*                  Exp04_4.c : Stop Watch by Timer/Counter1                  */
/* ========================================================================== */
/*                         Designed and programmed by Duck-Yong Yoon in 2005. */

#include <avr/interrupt.h>
#include <stdbool.h>
#include <util/atomic.h>

#include <ok128.h>

static volatile uint16_t second;
static volatile uint8_t minute, hour;
static volatile bool tick_flag;

static void Clear_time(void) /* clear time */
{
    second = 0; // clear time
    minute = 0;
    hour = 0;
    tick_flag = false;
    LCD_string(0xC0, "  00:00:00.00   "); // clear display
}

static void Set_timer1(void) /* initialize Timer1 and OC1A */
{
    TCCR1A = 0x00; // CTC mode(4), don't output OC1A
    TCCR1B = 0x0C; // 16MHz/256/(1+624) = 100Hz
    TCCR1C = 0x00;
    OCR1A = 624;
    TCNT1 = 0x0000; // clear Timer/Counter1

    TIFR = 0xFF; // clear pending interrupt flags (write-1-to-clear)
    ETIFR = 0xFF;
    TIMSK = 0x10; // enable OC1A interrupt
    ETIMSK = 0x00;
}

static void Display_time(uint8_t h, uint8_t m, uint16_t s) /* display time */
{
    LCD_command(0xC2); // display hour
    LCD_02dec(h);
    LCD_command(0xC5); // display minute
    LCD_02dec(m);
    LCD_command(0xC8); // display second
    LCD_02dec((uint8_t)(s / 100));
    LCD_command(0xCB); // display 1/100 second
    LCD_02dec((uint8_t)(s % 100));
}

ISR(TIMER1_COMPA_vect)
{                         /* OC1A interrupt function */
    second++;             // increment 1/100 second
    if (second == 6000) { // second = 60 ?
        second = 0;       // if yes, second = 0 and minute++
        minute++;
        if (minute == 60) { // minute = 60 ?
            minute = 0;     // if yes, minute = 0 and hour++
            hour++;
            if (hour == 100) { // hour = 100 ?
                hour = 0;      // if yes, hour = 0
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

    LCD_string(0x80, " AVR STOP WATCH "); // display title
    Clear_time();                         // clear time and display
    Set_timer1();                         // initialize Timer1 and OC1A

    while (true) {
        if (tick_flag) {
            uint16_t s;
            uint8_t m, h;

            ATOMIC_BLOCK(ATOMIC_RESTORESTATE)
            {
                s = second;
                m = minute;
                h = hour;
                tick_flag = false;
            }
            Display_time(h, m, s);
        }

        switch (Key_input()) { // key input
        case 0xE0:
            cli();
            PORTB = 0x10; // if SW1, start
            TCNT1 = 0x0000;
            TIFR = 0x10; // clear pending OCF1A
            sei();
            break;
        case 0xB0:
            cli(); // if SW3, reset
            PORTB = 0x40;
            Clear_time();
            break;
        case 0x70:
            cli(); // if SW4, stop
            PORTB = 0x80;
            break;
        default:
            break;
        }
    }
}
