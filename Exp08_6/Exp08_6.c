/* ========================================================================== */
/*                Exp08_6.c : Analog Comparator - VR1 vs 1.23V                */
/* ========================================================================== */
/*                         Designed and programmed by Duck-Yong Yoon in 2005. */

#include <stdbool.h>

#include <ok128.h>

int main(void)
{
    Kit_initialize(); // initialize OK-128 kit
    Delay_ms(50);     // wait for system stabilization
    LCD_initialize(); // initialize text LCD module

    LCD_string(0x80, "  Analog Comp.  "); // display title
    LCD_string(0xC0, "  VR1 < 1.23V   ");
    Beep();

    ACSR = 0x43;   // + input = 1.23V
    SFIOR = 0x08;  // use ADC input pin
    ADCSRA = 0x00; // ADEN = 0
    ADMUX = 0x03;  // - input = ADC3

    while (true) {
        if ((ACSR & 0x20) == 0x20) { // if ACO=1, ADC3 < 1.23V
            PORTB = 0x10;            //   LED1 on
            LCD_command(0xC6);       //   display "<"
            LCD_data('<');
        } else {               // if ACO=0, ADC3 > 1.23V
            PORTB = 0x80;      //   LED4 on
            LCD_command(0xC6); //   display ">"
            LCD_data('>');
        }

        Delay_ms(100); // delay 100 ms
    }
}
