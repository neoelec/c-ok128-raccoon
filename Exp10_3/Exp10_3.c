/* ========================================================================== */
/*          Exp10_3.c : RS-232C Communication using USART0 Interrupt          */
/* ========================================================================== */
/*                         Designed and programmed by Duck-Yong Yoon in 2005. */

#include <avr/interrupt.h>
#include <stdbool.h>

#include <ok128.h>

#define RX_BUF_MASK 0x1FU

static volatile uint8_t rx_buf[32];
static volatile uint8_t rx_head, rx_tail;

ISR(USART0_RX_vect)
{ /* UART0 receive interrupt: thin ring-buffer push */
    uint8_t data = UDR0;
    uint8_t next = (uint8_t)((rx_head + 1U) & RX_BUF_MASK);

    if (next != rx_tail) {
        rx_buf[rx_head] = data;
        rx_head = next;
    }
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
    uint8_t cursor = 0;

    Kit_initialize(); // initialize OK-128 kit
    Delay_ms(50);     // wait for system stabilization
    LCD_initialize(); // initialize text LCD module

    LCD_string(0x80, "RS-232C (USART0)"); // display title
    LCD_string(0xC0, "                ");
    Beep();

    LCD_command(0x0F); // cursor ON
    LCD_command(0xC0); // initial cursor position

    rx_head = 0;
    rx_tail = 0;

    UBRR0H = 0; // 19200 baud
    UBRR0L = 51;
    UCSR0A = 0x00; // asynchronous normal mode
    UCSR0B = 0x98; // RXCIE0 + Rx/Tx enable, 8 data
    UCSR0C = 0x06; // no parity, 1 stop, 8 data
    (void)UDR0;    // dummy read
    sei();         // global interrupt enable

    while (true) {
        while (rx_tail != rx_head) {
            uint8_t ch = rx_buf[rx_tail];
            rx_tail = (uint8_t)((rx_tail + 1U) & RX_BUF_MASK);

            LCD_data(ch);
            cursor++;
            if (cursor == 16) {
                LCD_command(0xC0);
                cursor = 0;
                Beep();
            }
        }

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
    }
}
