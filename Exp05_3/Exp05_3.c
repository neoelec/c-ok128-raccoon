/* ========================================================================== */
/*             Exp05_3.c : Variable-Frequency, Variable-Duty PWM              */
/* ========================================================================== */
/*                         Designed and programmed by Duck-Yong Yoon in 2005. */

#include <stdbool.h>

#include <ok128.h>

int main(void)
{
    uint16_t period, duty;

    Kit_initialize(); // initialize OK-128 kit
    Delay_ms(50);     // wait for system stabilization
    LCD_initialize(); // initialize text LCD module

    LCD_string(0x80, "Period =  1250*2"); // display title
    LCD_string(0xC0, "Duty   =   125*2");

    TCCR1A = 0x21; // Phase and Frequency Correct PWM mode(9)
    TCCR1B = 0x13; // use OC1B
    TCCR1C = 0x00;
    period = 1250; // f(PWM) = 16MHz/64/2/1250 = 100Hz
    OCR1A = period;
    duty = 125; // D(PWM) = 125/1250
    OCR1B = duty;

    while (true) {
        switch (Key_input()) { // key input
        case 0xE0:
            if (duty >= 125) { // if SW1, decrement duty ratio
                duty -= 125;
                OCR1B = duty;
                LCD_command(0xCA);
                LCD_4dec(duty);
            }

            break;
        case 0xD0:
            if (duty < period) { // if SW2, increment duty ratio
                duty += 125;
                OCR1B = duty;
                LCD_command(0xCA);
                LCD_4dec(duty);
            }

            break;
        case 0xB0:
            if (period > 125) { // if SW3, decrement period
                period -= 125;
                OCR1A = period;
                LCD_command(0x8A);
                LCD_4dec(period);
                if (duty > period) { // clamp duty within period
                    duty = period;
                    OCR1B = duty;
                    LCD_command(0xCA);
                    LCD_4dec(duty);
                }
            }

            break;
        case 0x70:
            if (period < 1250) { // if SW4, increment period
                period += 125;
                OCR1A = period;
                LCD_command(0x8A);
                LCD_4dec(period);
            }

            break;
        default:
            break;
        }
    }
}
