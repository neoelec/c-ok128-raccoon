/* ========================================================================== */
/*                Exp17_1.c : Read/Write ATmega128 EEPROM (1)                 */
/* ========================================================================== */
/*                         Designed and programmed by Duck-Yong Yoon in 2005. */

#include <stdbool.h>
#include <util/atomic.h>

#include <ok128.h>

static uint8_t EEPROM_read(uint16_t address) /* read from EEPROM */
{
    uint8_t val;

    while (EECR & (1 << EEWE)) {
        ; // if EEWE = 1, wait
    }

    ATOMIC_BLOCK(ATOMIC_RESTORESTATE)
    {
        EEAR = address;      // set EEPROM address
        EECR |= (1 << EERE); // EERE = 1
        val = EEDR;
    }
    return val;
}

static void EEPROM_write(uint16_t address, uint8_t byte) /* write to EEPROM */
{
    while (EECR & (1 << EEWE)) {
        ; // if EEWE = 1, wait
    }

    /* Guarantee the 4-cycle EEMWE -> EEWE hardware window across all opt levels */
    ATOMIC_BLOCK(ATOMIC_RESTORESTATE)
    {
        EEAR = address;
        EEDR = byte;
        asm volatile("sbi %0, %1\n\t"
                     "sbi %0, %2\n\t"
                     :
                     : "I"(_SFR_IO_ADDR(EECR)), "I"(EEMWE), "I"(EEWE));
    }
}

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
        EEPROM_write(address, 0x55);
        byte = EEPROM_read(address);
        LCD_command(0xCE); // display read data
        LCD_02hex(byte);
        Delay_ms(500);
        if (byte != 0x55) { // if error, beep
            Beep();
            Delay_ms(2000);
        }

        LCD_command(0xC9); // display write data
        LCD_02hex(0xAA);
        EEPROM_write(address, 0xAA);
        byte = EEPROM_read(address);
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
