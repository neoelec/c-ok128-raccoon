/* ========================================================================== */
/*               Exp09_5.c : Variable D/A Voltage by Key Input                */
/* ========================================================================== */
/*                         Designed and programmed by Duck-Yong Yoon in 2005. */

#include <stdbool.h>

#include <ok128.h>

static void Dsp_voltage(uint8_t number) /* display D/A voltage */
{
    uint8_t i;
    uint16_t j;

    LCD_command(0xC2); // display in HEX
    LCD_02hex(number);

    LCD_command(0xC7);    // display sign of voltage
    if (number >= 0x80) { //   and calculate absolute value
        LCD_data('+');
        i = number - 0x80;
    } else {
        LCD_data('-');
        i = 0x80 - number;
    }

    j = (uint16_t)i * 100U / 128U; // voltage = (absolute/128)*10
    i = (uint8_t)(j / 100U);
    if (i == 0) {
        LCD_data(' '); // 10^1
    } else {
        LCD_data(i + '0');
    }

    i = (uint8_t)(j % 100U);
    LCD_data(i / 10 + '0'); // 10^0
    LCD_data('.');
    LCD_data(i % 10 + '0'); // 10^-1
}

int main(void)
{
    uint8_t voltage;

    Kit_initialize(); // initialize OK-128 kit
    Delay_ms(50);     // wait for system stabilization
    LCD_initialize(); // initialize text LCD module

    LCD_string(0x80, "   D/A Output   "); // display title
    LCD_string(0xC0, "0x80 = + 0.0 [V]");
    Beep();

    voltage = 0x80;
    PORTB = voltage; // initial D/A output value

    while (true) {
        switch (Key_input()) { // key input
        case 0xE0:
            voltage--; // if SW1, decrement by 0x01
            PORTB = voltage;
            Dsp_voltage(voltage);
            break;
        case 0xD0:
            voltage++; // if SW2, increment by 0x01
            PORTB = voltage;
            Dsp_voltage(voltage);
            break;
        case 0xB0:
            voltage -= 0x10; // if SW3, decrement by 0x10
            PORTB = voltage;
            Dsp_voltage(voltage);
            break;
        case 0x70:
            voltage += 0x10; // if SW4, increment by 0x10
            PORTB = voltage;
            Dsp_voltage(voltage);
            break;
        default:
            break;
        }
    }
}
