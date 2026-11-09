/* ========================================================================== */
/*                  Exp12_1.c : AT24C16 Read/Write using TWI                  */
/* ========================================================================== */
/*                         Designed and programmed by Duck-Yong Yoon in 2005. */

#include <stdbool.h>

#include <ok128.h>

static uint8_t AT24C16_READ(uint16_t address) /* read a byte */
{
    uint8_t byte;

    TWCR = 0xA4; // START condition
    while (((TWCR & 0x80) == 0x00) || ((TWSR & 0xF8) != 0x08)) {
        ; // START complete ?
    }

    TWDR = (uint8_t)(0xA0 + ((address >> 7) & 0x000E)); // SLA+W
    TWCR = 0x84;
    while (((TWCR & 0x80) == 0x00) || ((TWSR & 0xF8) != 0x18)) {
        ; // SLA+W complete ?
    }

    TWDR = (uint8_t)(address & 0x00FF); // word address
    TWCR = 0x84;
    while (((TWCR & 0x80) == 0x00) || ((TWSR & 0xF8) != 0x28)) {
        ; // address complete ?
    }

    TWCR = 0xA4; // REPEATED START condition
    while (((TWCR & 0x80) == 0x00) || ((TWSR & 0xF8) != 0x10)) {
        ; // START complete ?
    }

    TWDR = (uint8_t)(0xA0 + ((address >> 7) & 0x000E) + 0x01); // SLA+R
    TWCR = 0x84;
    while (((TWCR & 0x80) == 0x00) || ((TWSR & 0xF8) != 0x40)) {
        ; // SLA+R complete ?
    }

    TWCR = 0x84; // read data with no acknowledge
    while (((TWCR & 0x80) == 0x00) || ((TWSR & 0xF8) != 0x58)) {
        ; // data complete ?
    }

    byte = TWDR; // read data

    TWCR = 0x94; // STOP condition
    while ((TWCR & (1 << TWSTO)) != 0) {
        ; // wait until STOP completes before next START
    }

    return byte;
}

static void AT24C16_WRITE(uint16_t address, uint8_t byte) /* write a byte */
{
    TWCR = 0xA4; // START condition
    while (((TWCR & 0x80) == 0x00) || ((TWSR & 0xF8) != 0x08)) {
        ; // START complete ?
    }

    TWDR = (uint8_t)(0xA0 + ((address >> 7) & 0x000E)); // SLA+W
    TWCR = 0x84;
    while (((TWCR & 0x80) == 0x00) || ((TWSR & 0xF8) != 0x18)) {
        ; // SLA+W complete ?
    }

    TWDR = (uint8_t)(address & 0x00FF); // word address
    TWCR = 0x84;
    while (((TWCR & 0x80) == 0x00) || ((TWSR & 0xF8) != 0x28)) {
        ; // address complete ?
    }

    TWDR = byte; // write data
    TWCR = 0x84;
    while (((TWCR & 0x80) == 0x00) || ((TWSR & 0xF8) != 0x28)) {
        ; // data complete ?
    }

    TWCR = 0x94; // STOP condition
    while ((TWCR & (1 << TWSTO)) != 0) {
        ; // wait until STOP completes
    }

    Delay_ms(5); // delay 5 ms for twr time
}

int main(void)
{
    uint8_t byte;
    uint16_t address;

    Kit_initialize(); // initialize OK-128 kit
    Delay_ms(50);     // wait for system stabilization
    LCD_initialize(); // initialize text LCD module

    LCD_string(0x80, " AT24C16 EEPROM "); // display title
    LCD_string(0xC0, "0x0000=0x00/0x00");
    Beep();

    TWBR = 12; // 400kHz(TWBR=12, TWPS=0)
    TWSR = 0x00;

    for (address = 0x0000; address <= 0x07FF; address++) {
        LCD_command(0xC2); // display address
        LCD_04hex(address);

        LCD_command(0xC9); // display write data
        LCD_02hex(0x55);
        AT24C16_WRITE(address, 0x55); // write 0x55
        byte = AT24C16_READ(address);
        LCD_command(0xCE); // display read data
        LCD_02hex(byte);
        Delay_ms(500);
        if (byte != 0x55) { // if error, beep
            Beep();
            Delay_ms(2000);
        }

        LCD_command(0xC9); // display write data
        LCD_02hex(0xAA);
        AT24C16_WRITE(address, 0xAA); // write 0xAA
        byte = AT24C16_READ(address);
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
