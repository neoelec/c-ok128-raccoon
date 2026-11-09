/* ========================================================================== */
/*              Exp09_4.c : Variable D/A Frequency by Key Input               */
/* ========================================================================== */
/*                         Designed and programmed by Duck-Yong Yoon in 2005. */

#include <avr/interrupt.h>
#include <avr/pgmspace.h>
#include <stdbool.h>
#include <util/atomic.h>

#include <ok128.h>

static volatile uint8_t sample_idx;

static const uint8_t sin_table[100] PROGMEM = {
    // sine wave data table
    0x80, 0x88, 0x90, 0x98, 0xA0, 0xA7, 0xAF, 0xB6, 0xBD, 0xC4, 0xCB, 0xD1,
    0xD7, 0xDD, 0xE2, 0xE7, 0xEB, 0xEF, 0xF3, 0xF6, 0xF9, 0xFB, 0xFD, 0xFE,
    0xFF, 0xFF, 0xFF, 0xFE, 0xFD, 0xFB, 0xF9, 0xF6, 0xF3, 0xEF, 0xEB, 0xE7,
    0xE2, 0xDD, 0xD7, 0xD1, 0xCB, 0xC4, 0xBD, 0xB6, 0xAF, 0xA7, 0xA0, 0x98,
    0x90, 0x88, 0x80, 0x78, 0x70, 0x68, 0x60, 0x59, 0x51, 0x4A, 0x43, 0x3C,
    0x35, 0x2F, 0x29, 0x23, 0x1E, 0x19, 0x15, 0x11, 0x0D, 0x0A, 0x07, 0x05,
    0x03, 0x02, 0x01, 0x01, 0x01, 0x02, 0x03, 0x05, 0x07, 0x0A, 0x0D, 0x11,
    0x15, 0x19, 0x1E, 0x23, 0x29, 0x2F, 0x35, 0x3C, 0x43, 0x4A, 0x51, 0x59,
    0x60, 0x68, 0x70, 0x78,
};

ISR(TIMER1_COMPA_vect)
{ /* OC1A interrupt function */
    uint8_t idx = sample_idx;

    PORTB = pgm_read_byte(&sin_table[idx]); // output data to D/A
    idx++;
    if (idx == 100) {
        idx = 0;
    }

    sample_idx = idx;
}

static void Set_timer1(uint8_t number) /* set Timer1 OCR1A */
{
    uint16_t top = (uint16_t)(number - 1U);

    ATOMIC_BLOCK(ATOMIC_RESTORESTATE)
    {
        OCR1A = top;
        if (TCNT1 >=
            top) { // prevent 65535 wrap-around when lowering OCR1A in CTC mode
            TCNT1 = 0;
        }
    }
    LCD_command(0xCA); // display div_ratio
    LCD_03dec(number);
}

int main(void)
{
    uint8_t div_ratio;

    Kit_initialize(); // initialize OK-128 kit
    Delay_ms(50);     // wait for system stabilization
    LCD_initialize(); // initialize text LCD module

    LCD_string(0x80, "   D/A Output   "); // display title
    LCD_string(0xC0, "16MHz/800/200 Hz");
    Beep();

    sample_idx = 0;
    div_ratio = 200; // initial division ratio

    TCCR1A = 0x00; // CTC mode(4), don't output OC1A
    TCCR1B = 0x0A; // 16MHz/8/(1+199) = 10kHz
    TCCR1C = 0x00;
    OCR1A = 199;
    TCNT1 = 0x0000; // clear Timer/Counter1

    TIFR = 0xFF;  // clear pending interrupt flags (write-1-to-clear)
    TIMSK = 0x10; // enable OC1A interrupt
    sei();        // global interrupt enable

    while (true) {
        switch (Key_input()) { // key input
        case 0xE0:
            if (div_ratio > 100) { // if SW1, decrement by 1
                div_ratio--;
            }

            Set_timer1(div_ratio);
            break;
        case 0xD0:
            if (div_ratio < 240) { // if SW2, increment by 1
                div_ratio++;
            }

            Set_timer1(div_ratio);
            break;
        case 0xB0:
            div_ratio = (div_ratio >= 110) ? (uint8_t)(div_ratio - 10) : 100;
            Set_timer1(div_ratio);
            break;
        case 0x70:
            div_ratio = (div_ratio <= 230) ? (uint8_t)(div_ratio + 10) : 240;
            Set_timer1(div_ratio);
            break;
        default:
            break;
        }
    }
}
