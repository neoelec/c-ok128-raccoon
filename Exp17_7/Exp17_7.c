/* ========================================================================== */
/*                    Exp17_7.c : Change printf() Function                    */
/* ========================================================================== */
/*                         Designed and programmed by Duck-Yong Yoon in 2005. */

#include <stdbool.h>
#include <stdio.h>

#include <ok128.h>

static int LCD_putchar(char c, FILE *stream) /* print a character to LCD */
{
    uint8_t uc = (uint8_t)c;

    (void)stream;
    if ((uc < 0x20U) || (uc > 0x7EU)) { // check printable ASCII 0x20..0x7E
        return 0;
    }

    LCD_data(uc);
    return 0;
}

static void USART0_initialize(void) /* initialize USART0 */
{
    UBRR0H = 0; // 19200 baud
    UBRR0L = 51;
    UCSR0A = 0x00; // asynchronous normal mode
    UCSR0B = 0x18; // Rx/Tx enable, 8 data
    UCSR0C = 0x06; // no parity, 1 stop, 8 data
}

static int USART0_putchar(char c,
                          FILE *stream) /* print a character to USART0 */
{
    if (c == '\n') { // process CR(carriage return)
        USART0_putchar('\r', stream);
    }

    loop_until_bit_is_set(UCSR0A, UDRE0); // Tx ready ?
    UDR0 = (uint8_t)c;                    // if yes, print
    return 0;
}

static FILE lcd_stream =
    FDEV_SETUP_STREAM(LCD_putchar, NULL, _FDEV_SETUP_WRITE);
static FILE usart0_stream =
    FDEV_SETUP_STREAM(USART0_putchar, NULL, _FDEV_SETUP_WRITE);

int main(void)
{
    uint8_t i = 1;
    double x = 0.001;

    Kit_initialize(); // initialize OK-128 kit
    Delay_ms(50);     // wait for system stabilization
    LCD_initialize(); // initialize text LCD module

    LCD_string(0x80, "SW1=LCD, SW4=232"); // display title
    LCD_string(0xC0, "                ");
    Beep();

    USART0_initialize(); // initialize USART0

    while (true) {
        switch (Key_input()) { // key input
        case 0xE0:
            PORTB = 0x10; // SW1 -> LCD
            stdout = &lcd_stream;
            LCD_command(0xC0);
            printf(" i=%03d  x=%5.3f ", i++, x);
            x += 0.001;
            break;
        case 0x70:
            PORTB = 0x80; // SW4 -> RS-232C
            stdout = &usart0_stream;
            printf(" i=%03d  x=%5.3f\n", i++, x);
            x += 0.001;
            break;
        default:
            break;
        }
    }
}
