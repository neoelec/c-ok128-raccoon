/* ========================================================================== */
/*                Exp17_1a.c : Read/Write ATmega128 EEPROM (2)                */
/* ========================================================================== */
/*                         Designed and programmed by Duck-Yong Yoon in 2005. */

#include <avr/eeprom.h>
#include <stdbool.h>

#include <ok128.h>

int main(void)
{
    uint8_t byte;
    uint16_t address;

    Kit_initialize(); // initialize OK-128 kit
    Delay_ms(50);     // wait for system stabilization
    LCD_initialize(); // initialize text LCD module

    LCD_string(0x80, "ATmega128 EEPROM"); // display title
    LCD_string(0xC0, "0x0000=0x00/0x00");
    Beep();

    for (address = 0x0000; address <= 0x0FFF; address++) {
        LCD_command(0xC2); // display address
        LCD_04hex(address);

        LCD_command(0xC9); // display write data
        LCD_02hex(0x55);
        eeprom_busy_wait();
        eeprom_write_byte((uint8_t *)(uintptr_t)address, 0x55);
        eeprom_busy_wait();
        byte = eeprom_read_byte((const uint8_t *)(uintptr_t)address);
        LCD_command(0xCE); // display read data
        LCD_02hex(byte);
        Delay_ms(500);
        if (byte != 0x55) { // if error, beep
            Beep();
            Delay_ms(2000);
        }

        LCD_command(0xC9); // display write data
        LCD_02hex(0xAA);
        eeprom_busy_wait();
        eeprom_write_byte((uint8_t *)(uintptr_t)address, 0xAA);
        eeprom_busy_wait();
        byte = eeprom_read_byte((const uint8_t *)(uintptr_t)address);
        LCD_command(0xCE); // display read data
        LCD_02hex(byte);
        Delay_ms(500);
        if (byte != 0xAA) { // if error, beep
            Beep();
            Delay_ms(2000);
        }
    }

    Beep();
    while (true) {
    }
}
