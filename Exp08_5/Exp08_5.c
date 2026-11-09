/* ========================================================================== */
/*            Exp08_5.c : A/D Converter ADC3 vs ADC2 Bipolar Input            */
/* ========================================================================== */
/*                         Designed and programmed by Duck-Yong Yoon in 2005. */

#include <math.h>
#include <stdbool.h>

#include <ok128.h>

int main(void)
{
    uint8_t i;
    int16_t sum;

    Kit_initialize(); // initialize OK-128 kit
    Delay_ms(50);     // wait for system stabilization
    LCD_initialize(); // initialize text LCD module

    LCD_string(0x80, "  ADC3 vs ADC2  "); // display title
    LCD_string(0xC0, "    +0.00[V]    ");
    Beep();

    ADMUX = 0x3B;  // differential ADC3 vs ADC2 with gain 1 (left adjust, AREF)
    ADCSRA = 0x87; // ADC enable, 125kHz
    Delay_us(200);

    while (true) {
        sum = 0;
        for (i = 0; i < 16; i++) { // read ADC by 16 times
            ADCSRA = 0xD7;         // ADC start
            while ((ADCSRA & 0x10) != 0x10) {
            }

            sum += (int16_t)ADC /
                   64; // signed 10-bit result from left-adjusted ADC
            Delay_ms(1);
        }

        sum = sum / 16; // divide sum by 16

        LCD_command(0xC4);                      // display in voltage(+/-X.XX)
        LCD_s1dec2((float)sum * 5.0f / 512.0f); // Volt = sum*5/512

        Delay_ms(200); // delay 200 ms
    }
}
