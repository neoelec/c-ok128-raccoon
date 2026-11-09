/* ========================================================================== */
/*                Exp08_1.c : A/D Converter ADC3 Input for VR1                */
/* ========================================================================== */
/*                         Designed and programmed by Duck-Yong Yoon in 2005. */

#include <stdbool.h>

#include <ok128.h>

int main(void)
{
    uint8_t i;
    uint16_t sum;

    Kit_initialize(); // initialize OK-128 kit
    Delay_ms(50);     // wait for system stabilization
    LCD_initialize(); // initialize text LCD module

    LCD_string(0x80, "   ADC3 (VR1)   "); // display title
    LCD_string(0xC0, " 0000H = 0.0[V] ");
    Beep();

    ADMUX = 0x03;  // select ADC3 with external AREF
    ADCSRA = 0x87; // ADC enable, 125kHz
    Delay_us(200);

    while (true) {
        sum = 0;
        for (i = 0; i < 16; i++) { // read ADC by 16 times
            ADCSRA = 0xD7;         // ADC start
            while ((ADCSRA & 0x10) != 0x10) {
            }

            sum += ADC; // 16-bit read (ADCL before ADCH)
            Delay_ms(1);
        }

        sum = sum >> 4; // divide sum by 16

        LCD_command(0xC1); // display in HEX
        LCD_04hex(sum);
        LCD_command(0xC9);                      // display in voltage(X.X)
        LCD_1dec1((float)sum * 5.0f / 1024.0f); // Volt = sum*5/1024

        Delay_ms(200); // delay 200 ms
    }
}
