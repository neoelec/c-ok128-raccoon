/* ========================================================================== */
/*               Exp10_1.c : RS-232C Communication using USART0               */
/* ========================================================================== */
/*                         Designed and programmed by Duck-Yong Yoon in 2005. */

#include <stdbool.h>

#include <ok128.h>

static uint8_t RX0_char_scan(void) /* receive a character by USART0 */
{
    if ((UCSR0A & 0x80) == 0x00) { // if data not received, return 0x00
        return 0x00;
    }

    return UDR0;
}

static void TX0_char(uint8_t data) /* transmit a character by USART0 */
{
    while ((UCSR0A & 0x20) == 0x00) {
        ; // data register empty ?
    }

    UDR0 = data;
}

static void TX0_string(const char *string) /* transmit a string by USART0 */
{
    while (*string != '\0') {
        TX0_char((uint8_t)*string);
        string++;
    }
}

int main(void)
{
    uint8_t ch, cursor;

    Kit_initialize(); // initialize OK-128 kit
    Delay_ms(50);     // wait for system stabilization
    LCD_initialize(); // initialize text LCD module

    UBRR0H = 0; // 19200 baud
    UBRR0L = 51;
    UCSR0A = 0x00; // asynchronous normal mode
    UCSR0B = 0x18; // Rx/Tx enable, 8 data
    UCSR0C = 0x06; // no parity, 1 stop, 8 data
    (void)UDR0;    // dummy read

    LCD_string(0x80, "RS-232C (USART0)"); // display title
    LCD_string(0xC0, "                ");
    Beep();

    LCD_command(0x0F); // cursor ON
    LCD_command(0xC0); // initial cursor position
    cursor = 0;

    while (true) {
        switch (Key_input()) { // key input
        case 0xE0:
            PORTB = 0x10;
            TX0_string("SW1 was pressed.\r\n");
            break;
        case 0xD0:
            PORTB = 0x20;
            TX0_string("SW2 was pressed.\r\n");
            break;
        case 0xB0:
            PORTB = 0x40;
            TX0_string("SW3 was pressed.\r\n");
            break;
        case 0x70:
            PORTB = 0x80;
            TX0_string("SW4 was pressed.\r\n");
            break;
        default:
            break;
        }

        ch = RX0_char_scan(); // receive data if any
        if (ch != 0x00) {
            LCD_data(ch); // display a character
            cursor++;
            if (cursor == 16) {
                LCD_command(0xC0); // go home
                cursor = 0;
                Beep();
            }
        }
    }
}
