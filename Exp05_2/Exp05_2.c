/* ========================================================================== */
/*                     Exp05_2.c : PWM Output by OC1A Pin                     */
/* ========================================================================== */
/*                         Designed and programmed by Duck-Yong Yoon in 2005. */

#include <stdbool.h>

#include <ok128.h>

int main(void)
{
    uint8_t i;
    uint16_t duty;

    Kit_initialize(); // initialize OK-128 kit
    Delay_ms(50);     // wait for system stabilization
    LCD_initialize(); // initialize text LCD module

    LCD_string(0x80, "Period =  1250*2"); // display title
    LCD_string(0xC0, "Duty   =  0000*2");

    TCCR1A = 0x82; // Phase Correct PWM mode(10)
    TCCR1B = 0x13;
    TCCR1C = 0x00;
    ICR1 = 1250; // f(PWM) = 16MHz/64/2/1250 = 100Hz

    while (true) {
        for (i = 0, duty = 0; i < 6; i++, duty += 250) {
            OCR1A = duty;      // set duty ratio = duty/1250
            LCD_command(0xCA); // display duty
            LCD_4dec(duty);
            Beep();
            Delay_ms(5000);
        }
    }
}
