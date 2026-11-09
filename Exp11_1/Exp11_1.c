/* ========================================================================== */
/*                  Exp11_1.c : AT93C56 Read/Write using SPI                  */
/* ========================================================================== */
/*                         Designed and programmed by Duck-Yong Yoon in 2005. */

#include <stdbool.h>

#include <ok128.h>

static uint8_t SPI_transfer(uint8_t data)
{
    SPDR = data;
    while ((SPSR & 0x80) == 0x00) {
        ; // transmit complete ?
    }

    return SPDR;
}

static void AT93C56_EWEN(void) /* write enable */
{
    PORTB = 0x01;             // CS = 1
    (void)SPI_transfer(0x09); // 0000 1001
    (void)SPI_transfer(0x80); // 1000 0000
    PORTB = 0x00;             // CS = 0
}

static void AT93C56_EWDS(void) /* write disable */
{
    PORTB = 0x01;             // CS = 1
    (void)SPI_transfer(0x08); // 0000 1000
    (void)SPI_transfer(0x00); // 0000 0000
    PORTB = 0x00;             // CS = 0
}

static uint8_t AT93C56_READ(uint8_t address) /* read a byte */
{
    uint8_t upper, lower;

    PORTB = 0x01;                // CS = 1
    (void)SPI_transfer(0x0C);    // 0000 1100
    (void)SPI_transfer(address); // A7 - A0
    upper = SPI_transfer(0x00);  // read upper byte
    lower = SPI_transfer(0x00);  // read lower byte
    PORTB = 0x00;                // CS = 0

    return (uint8_t)((upper << 1) | (lower >> 7));
}

static void AT93C56_WRITE(uint8_t address, uint8_t byte) /* write a byte */
{
    PORTB = 0x01;                // CS = 1
    (void)SPI_transfer(0x0A);    // 0000 1010
    (void)SPI_transfer(address); // A7 - A0
    (void)SPI_transfer(byte);    // D7 - D0
    PORTB = 0x00;                // CS = 0

    Delay_ms(5); // delay 5 ms for twp time
}

int main(void)
{
    uint8_t byte;
    uint16_t address;

    Kit_initialize(); // initialize OK-128 kit
    Delay_ms(50);     // wait for system stabilization
    LCD_initialize(); // initialize text LCD module

    LCD_string(0x80, " AT93C56 EEPROM "); // display title
    LCD_string(0xC0, "0x00 = 0x00/0x00");
    Beep();

    DDRB = 0x07;  // MISO=input, etc.=output
    PORTB = 0x00; // CS = 0
    SPCR = 0x5D;  // SPI mode 3, 1MHz
    SPSR = 0x00;  // SPI2X=0

    AT93C56_EWEN(); // AT93C56 write enable

    for (address = 0x00; address <= 0xFF; address++) {
        LCD_command(0xC2); // display address
        LCD_02hex((uint8_t)address);

        LCD_command(0xC9); // display write data
        LCD_02hex(0x55);
        AT93C56_WRITE((uint8_t)address, 0x55); // write 0x55
        byte = AT93C56_READ((uint8_t)address);
        LCD_command(0xCE); // display read data
        LCD_02hex(byte);
        Delay_ms(500);
        if (byte != 0x55) { // if error, beep
            Beep();
            Delay_ms(2000);
        }

        LCD_command(0xC9); // display write data
        LCD_02hex(0xAA);
        AT93C56_WRITE((uint8_t)address, 0xAA); // write 0xAA
        byte = AT93C56_READ((uint8_t)address);
        LCD_command(0xCE); // display read data
        LCD_02hex(byte);
        Delay_ms(500);
        if (byte != 0xAA) { // if error, beep
            Beep();
            Delay_ms(2000);
        }
    }

    AT93C56_EWDS(); // AT93C56 write disable
    Beep();
    while (true) {
    }
}
