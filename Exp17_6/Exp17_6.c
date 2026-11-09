/* ========================================================================== */
/*              Exp17_6.c : printf() Function to Text LCD Module              */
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

static FILE lcd_stream =
    FDEV_SETUP_STREAM(LCD_putchar, NULL, _FDEV_SETUP_WRITE);

int main(void)
{
    uint8_t i = 1;
    double x = 0.001;

    Kit_initialize(); // initialize OK-128 kit
    Delay_ms(50);     // wait for system stabilization
    LCD_initialize(); // initialize text LCD module

    LCD_string(0x80, "  use printf()  "); // display title
    LCD_string(0xC0, "  to LCD module ");
    Beep();

    stdout = &lcd_stream;
    stderr = &lcd_stream;

    while (true) {
        switch (Key_input()) { // key input
        case 0xE0:
            PORTB = 0x10;
            LCD_command(0x80);
            printf("SW1 was pressed.");
            LCD_command(0xC0);
            printf(" i=%03d  x=%5.3f ", i++, x);
            x += 0.001;
            break;
        case 0xD0:
            PORTB = 0x20;
            LCD_command(0x80);
            printf("SW2 was pressed.");
            LCD_command(0xC0);
            printf(" i=%03d  x=%5.3f ", i++, x);
            x += 0.001;
            break;
        case 0xB0:
            PORTB = 0x40;
            LCD_command(0x80);
            printf("SW3 was pressed.");
            LCD_command(0xC0);
            printf(" i=%03d  x=%5.3f ", i++, x);
            x += 0.001;
            break;
        case 0x70:
            PORTB = 0x80;
            LCD_command(0x80);
            printf("SW4 was pressed.");
            LCD_command(0xC0);
            printf(" i=%03d  x=%5.3f ", i++, x);
            x += 0.001;
            break;
        default:
            break;
        }
    }
}
