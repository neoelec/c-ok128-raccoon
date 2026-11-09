/* ========================================================================== */
/*                     Exp05_1.c : PWM Output by OC0 Pin                      */
/* ========================================================================== */
/*                         Designed and programmed by Duck-Yong Yoon in 2005. */

#include <stdbool.h>

#include <ok128.h>

int main(void)
{
    uint8_t i, duty;

    Kit_initialize(); // initialize OK-128 kit
    Delay_ms(50);     // wait for system stabilization
    LCD_initialize(); // initialize text LCD module

    LCD_string(0x80, " Period = 255*2 "); // display title
    LCD_string(0xC0, " Duty   = 000*2 ");

    TCCR0 = 0x65; // Phase Correct PWM mode(1), f(PWM) = 16MHz/128/510 = 245Hz
    ASSR = 0x00;  // use internal clock

    while (true) {
        for (i = 0, duty = 0; i < 6; i++, duty += 51) {
            OCR0 = duty;       // set duty ratio = duty*2/510
            LCD_command(0xCA); // display duty
            LCD_3dec(duty);
            Beep();
            Delay_ms(5000);
        }
    }
}
