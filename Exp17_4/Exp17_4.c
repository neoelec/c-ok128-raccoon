/* ========================================================================== */
/*                       Exp17_4.c : External Interrupt                       */
/* ========================================================================== */
/*                         Designed and programmed by Duck-Yong Yoon in 2005. */

#include <avr/interrupt.h>
#include <stdbool.h>
#include <util/atomic.h>

#include <ok128.h>

static volatile uint16_t INT6_count, INT7_count;
static volatile bool int6_flag, int7_flag;

ISR(INT6_vect)
{ /* INT6 interrupt function */
    INT6_count++;
    int6_flag = true;
}

ISR(INT7_vect)
{ /* INT7 interrupt function */
    INT7_count++;
    int7_flag = true;
}

int main(void)
{
    Kit_initialize(); // initialize OK-128 kit
    Delay_ms(50);     // wait for system stabilization
    LCD_initialize(); // initialize text LCD module

    LCD_string(0x80, "SW1 : INT6 = 000"); // display title
    LCD_string(0xC0, "SW4 : INT7 = 000");
    Beep();

    INT6_count = 0;
    INT7_count = 0;
    int6_flag = false;
    int7_flag = false;
    PORTB = 0x00; // turn off all LEDs

    DDRE |= 0xC0; // PORTE7-6 = output
    PORTE = 0x40; // initialize PE6=1, PE7=0

    EIMSK = 0x00; // mask INT7, INT6 before changing sense control
    EICRB = 0xB0; // INT7 = falling, INT6 = rising
    EIFR = 0xC0;  // clear spurious INTF7/INTF6 (write-1-to-clear)
    EIMSK = 0xC0; // enable INT7, INT6
    sei();        // global interrupt enable

    while (true) {
        if (int6_flag) {
            uint16_t c6;

            ATOMIC_BLOCK(ATOMIC_RESTORESTATE)
            {
                c6 = INT6_count;
                int6_flag = false;
            }
            LCD_command(0x8D);
            LCD_3dec(c6);
            PORTB = 0x10;
            Delay_ms(500);
            PORTB = 0x00;
        }

        if (int7_flag) {
            uint16_t c7;

            ATOMIC_BLOCK(ATOMIC_RESTORESTATE)
            {
                c7 = INT7_count;
                int7_flag = false;
            }
            LCD_command(0xCD);
            LCD_3dec(c7);
            PORTB = 0x80;
            Delay_ms(500);
            PORTB = 0x00;
        }

        switch (Key_input()) { // key input
        case 0xE0:
            PORTE &= 0xBF; // if SW1, generate INT6(rising edge)
            PORTE |= 0x40;
            break;
        case 0x70:
            PORTE |= 0x80; // if SW4, generate INT7(falling edge)
            PORTE &= 0x7F;
            break;
        default:
            break;
        }
    }
}
