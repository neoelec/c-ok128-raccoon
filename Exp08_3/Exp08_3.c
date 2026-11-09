/* ========================================================================== */
/*              Exp08_3.c : A/D Converter ADC2 Input for LM35DZ               */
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

    LCD_string(0x80, "  ADC2(LM35DZ)  "); // display title
    LCD_string(0xC0, " 0000H = 00.0");
    LCD_data(0xDF);
    LCD_data('C');
    LCD_data(' ');
    Beep();

    ADMUX = 0x02;  // select ADC2 with external AREF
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
        LCD_command(0xC9); // display in temperature(XX.X)
        LCD_2dec1((float)sum * 100.0f / 1024.0f); // Temp = sum*100/1024

        Delay_ms(1000); // delay 1 sec
    }
}
