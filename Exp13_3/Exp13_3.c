/* ========================================================================== */
/*              Exp13_3.c : Display Temperature on 7-Segment LED              */
/* ========================================================================== */
/*                         Designed and programmed by Duck-Yong Yoon in 2005. */

#include <stdbool.h>

#include <ok128.h>

static uint8_t digit1, digit2, digit3;

int main(void)
{
    uint8_t i;
    uint16_t AD_result;
    float temperature;

    Kit_initialize(); // initialize OK-128 kit
    Delay_ms(50);     // wait for system stabilization
    LCD_initialize(); // initialize text LCD module

    LCD_string(0x80, "  TEMPERATURE   "); // display title
    LCD_string(0xC0, " 0000H = 00.0");
    LCD_data(0xDF);
    LCD_data('C');
    LCD_data(' ');

    ADMUX = 0x09; // ADC1*10 with external AREF (differential input)
    Delay_us(200);

    while (true) {
        AD_result = 0;

        for (i = 0; i < 64; i++) { // read ADC by 64 times
            uint16_t raw;

            ADCSRA = 0xD7; // ADC start with 125 kHz
            while ((ADCSRA & 0x10) == 0x00) {
            }

            raw = ADC;
            if (raw >= 0x0200U) { // clamp negative 10-bit 2's complement offset
                raw = 0U;
            }

            AD_result += raw;
            Delay_us(10);
        }

        AD_result = AD_result / 64;
        LCD_command(0xC1); // display in HEX
        LCD_04hex(AD_result);

        temperature = (float)AD_result * 50.0f / 512.0f;
        LCD_command(0xC9);
        LCD_2dec1(temperature);

        for (i = 0; i < 100; i++) {        // display for 500 ms
            LCD_DATABUS = Bin2LED(digit1); // ?X.X 'C
            DIG_SELECT = 0x40;
            Delay_ms(1);
            LCD_DATABUS = (uint8_t)(Bin2LED(digit2) | 0x01U); // X?.X 'C
            DIG_SELECT = 0x20;
            Delay_ms(1);
            LCD_DATABUS = Bin2LED(digit3); // XX.? 'C
            DIG_SELECT = 0x10;
            Delay_ms(1);
            LCD_DATABUS = 0x40; // '
            DIG_SELECT = 0x08;
            Delay_ms(1);
            LCD_DATABUS = Bin2LED(0x0C); // C
            DIG_SELECT = 0x04;
            Delay_ms(1);
        }

        DIG_SELECT = 0x00; // clear 7-segment LED
    }
}
