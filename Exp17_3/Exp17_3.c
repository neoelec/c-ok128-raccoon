/* ========================================================================== */
/*                       Exp17_3.c : Watchdog Timer (2)                       */
/* ========================================================================== */
/*                         Designed and programmed by Duck-Yong Yoon in 2005. */

#include <stdbool.h>
#include <util/atomic.h>

#include <ok128.h>

/* Guarantee the 4-cycle WDCE|WDE -> WDTCR timed sequence at any optimization level */
static void WDT_write(uint8_t value)
{
    ATOMIC_BLOCK(ATOMIC_RESTORESTATE)
    {
        asm volatile("wdr\n\t"
                     "out %0, %1\n\t"
                     "out %0, %2\n\t"
                     :
                     : "I"(_SFR_IO_ADDR(WDTCR)),
                       "r"((uint8_t)((1 << WDCE) | (1 << WDE))), "r"(value));
    }
}

int main(void)
{
    uint8_t i;

    Kit_initialize(); // initialize OK-128 kit
    Delay_ms(50);     // wait for system stabilization
    LCD_initialize(); // initialize text LCD module

    LCD_string(0x80, "  OK-128  V2.2  "); // display title
    LCD_string(0xC0, " Watchdog Timer ");
    PORTE = 0x04; // buzzer on
    PORTB = 0x10; // LED1 on
    Delay_ms(200);
    PORTB = 0x20; // LED2 on
    Delay_ms(200);
    PORTB = 0x40; // LED3 on
    Delay_ms(200);
    PORTB = 0x80; // LED4 on
    Delay_ms(200);
    PORTB = 0x00; // all LED off
    PORTE = 0x00; // buzzer off
    Delay_ms(1000);

    WDT_write(0x0C); // enable Watchdog Timer (timeout = 0.22 sec)

    LCD_string(0x80, "Press  SW4/SW1 !"); // display command
    LCD_string(0xC0, "(SW3/SW2=ON/OFF)");
    PORTB = 0x40; // LED3 on

    while (true) {
        switch (Key_input()) { // key input
        case 0xE0:
            LCD_string(0x80, "                "); // SW1
            LCD_string(0xC0, "   Blink LED1   ");
            for (i = 0; i < 20; i++) {
                asm volatile(" WDR ");
                PORTB ^= 0x10;
                Delay_ms(100);
            }

            LCD_string(0x80, "Press  SW4/SW1 !");
            LCD_string(0xC0, "(SW3/SW2=ON/OFF)");
            break;
        case 0x70:
            LCD_string(0x80, "                "); // SW4
            LCD_string(0xC0, "   Blink LED4   ");
            for (i = 0; i < 10; i++) {
                asm volatile(" WDR ");
                PORTB ^= 0x80;
                Delay_ms(500);
            }

            LCD_string(0x80, "Press  SW4/SW1 !");
            LCD_string(0xC0, "(SW3/SW2=ON/OFF)");
            break;
        case 0xD0:
            WDT_write(0x00); // SW2: disable Watchdog Timer
            PORTB = 0x20;
            break;
        case 0xB0:
            WDT_write(0x0C); // SW3: enable Watchdog Timer (0.22 sec)
            PORTB = 0x40;
            break;
        default:
            asm volatile(" WDR ");
            break;
        }
    }
}
