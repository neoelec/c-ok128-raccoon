/* -------------------------------------------------------------------------- */
/*  ok128.c : User Functions for OK-128 V2.2 Training Kit                     */
/* -------------------------------------------------------------------------- */

#include <math.h>
#include <stdbool.h>

#include <ok128.h>

void Kit_initialize(void) /* initialize OK-128 kit */
{
    MCUCR = 0x80; // enable external memory and I/O
    XMCRA = 0x44; // 0x1100-0x7FFF=1 wait, 0x8000-0xFFFF=0 wait
    XMCRB = 0x80; // enable bus keeper, use PC0-PC7 as address

    DDRB = 0xFF; // PORTB = output (D/A, LED1-4, matrix LED)
    PORTB = 0x00;
    DDRD = 0xFF; // PORTD = output (matrix LED)
    PORTD = 0x00;
    DDRE = 0x0C; // PORTE = output for PE3, PE2
    PORTE = 0x00;
    DDRF = 0x00; // PORTF = input (KEY1-4)

    DIG_SELECT = 0x00; // clear 7-segment LED
}

void Delay_us(uint8_t time_us) /* time delay for us */
{
    uint8_t i;

    for (i = 0; i < time_us; i++) { // 4 cycle +
        asm volatile("push r0");    // 2 cycle +
        asm volatile("pop r0");     // 2 cycle +
        asm volatile("push r0");    // 2 cycle +
        asm volatile("pop r0");     // 2 cycle +
        asm volatile("push r0");    // 2 cycle +
        asm volatile("pop r0");     // 2 cycle = 16 cycle = 1 us for 16MHz
    }
}

void Delay_ms(uint16_t time_ms) /* time delay for ms */
{
    uint16_t i;

    for (i = 0; i < time_ms; i++) {
        Delay_us(250);
        Delay_us(250);
        Delay_us(250);
        Delay_us(250);
    }
}

void Beep(void) /* beep for 50 ms */
{
    PORTE |= _BV(2);  // buzzer on
    Delay_ms(50);     // delay 50 ms
    PORTE &= ~_BV(2); // buzzer off
}

uint8_t Key_input(void) /* input key SW1 - SW4 */
{
    static bool key_flag = false;
    uint8_t key;

    key = PINF & 0xF0U; // any key pressed ?
    if (key == 0xF0U) { // if no key, check key off
        if (!key_flag) {
            return key;
        }

        Delay_ms(20);
        key_flag = false;
        return key;
    }

    if (key_flag) { // if continuous key, treat as no key input
        return 0xF0U;
    }

    Beep(); // if new key, beep and debounce
    key_flag = true;

    return key;
}

void LCD_command(uint8_t command) /* write a command(instruction) to text LCD */
{
    LCD_CONTROL = 0x00;      // E = 0, Rs = 0
    LCD_DATABUS = command;   // output command
    LCD_CONTROL = 0x01;      // E = 1
    asm volatile("push r0"); // delay for about 250 ns
    asm volatile("pop r0");
    LCD_CONTROL = 0x00; // E = 0
    Delay_us(50);
}

void LCD_data(uint8_t data) /* display a character on text LCD */
{
    LCD_CONTROL = 0x02;      // E = 0, Rs = 1
    LCD_DATABUS = data;      // output data
    LCD_CONTROL = 0x03;      // E = 1
    asm volatile("push r0"); // delay for about 250 ns
    asm volatile("pop r0");
    LCD_CONTROL = 0x02; // E = 0
    Delay_us(50);
}

void LCD_string(uint8_t command,
                const char *string) /* display a string on LCD */
{
    LCD_command(command); // start position of string
    while (*string != '\0') {
        LCD_data((uint8_t)*string);
        string++;
    }
}

void LCD_initialize(void) /* initialize text LCD module */
{
    LCD_CONTROL = 0x03; // E = 1, Rs = 1 (dummy write)
    LCD_CONTROL = 0x02; // E = 0, Rs = 1
    Delay_ms(2);

    LCD_command(0x38); // function set(8 bit, 2 line, 5x7 dot)
    LCD_command(0x0C); // display control(display ON, cursor OFF)
    LCD_command(0x06); // entry mode set(increment, not shift)
    LCD_command(0x01); // clear display
    Delay_ms(2);
}

void LCD_2dec(uint8_t number) /* display 2-digit decimal number */
{
    uint8_t i;

    i = number / 10; // 10^1
    if (i == 0) {
        LCD_data(' ');
    } else {
        LCD_data(i + '0');
    }

    LCD_data((number % 10) + '0'); // 10^0
}

void LCD_3dec(uint16_t number) /* display 3-digit decimal number */
{
    uint8_t i, flag;

    flag = 0;
    i = number / 100; // 10^2
    if (i == 0) {
        LCD_data(' ');
    } else {
        LCD_data(i + '0');
        flag = 1;
    }

    number %= 100; // 10^1
    i = number / 10;
    if ((i == 0) && (flag == 0)) {
        LCD_data(' ');
    } else {
        LCD_data(i + '0');
    }

    LCD_data((number % 10) + '0'); // 10^0
}

void LCD_4dec(uint16_t number) /* display 4-digit decimal number */
{
    uint16_t i;
    bool flag = false;

    i = number / 1000; // 10^3
    if (i == 0) {
        LCD_data(' ');
    } else {
        LCD_data((uint8_t)(i + '0'));
        flag = true;
    }

    number = number % 1000; // 10^2
    i = number / 100;
    if ((i == 0) && !flag) {
        LCD_data(' ');
    } else {
        LCD_data((uint8_t)(i + '0'));
        flag = true;
    }

    number = number % 100; // 10^1
    i = number / 10;
    if ((i == 0) && !flag) {
        LCD_data(' ');
    } else {
        LCD_data((uint8_t)(i + '0'));
    }

    i = number % 10; // 10^0
    LCD_data((uint8_t)(i + '0'));
}

void LCD_5dec(uint16_t number) /* display 5-digit decimal number */
{
    uint8_t i, flag;

    flag = 0;
    i = number / 10000; // 10^4
    if (i == 0) {
        LCD_data(' ');
    } else {
        LCD_data(i + '0');
        flag = 1;
    }

    number %= 10000; // 10^3
    i = number / 1000;
    if ((i == 0) && (flag == 0)) {
        LCD_data(' ');
    } else {
        LCD_data(i + '0');
        flag = 1;
    }

    number %= 1000; // 10^2
    i = number / 100;
    if ((i == 0) && (flag == 0)) {
        LCD_data(' ');
    } else {
        LCD_data(i + '0');
        flag = 1;
    }

    number %= 100; // 10^1
    i = number / 10;
    if ((i == 0) && (flag == 0)) {
        LCD_data(' ');
    } else {
        LCD_data(i + '0');
    }

    LCD_data((number % 10) + '0'); // 10^0
}

void LCD_s3dec(int16_t number) /* display signed 3-digit decimal number +xxx */
{
    uint16_t mag;

    if (number >= 0) {
        LCD_data('+');
        mag = (uint16_t)number;
    } else {
        LCD_data('-');
        mag = 0U - (uint16_t)number;
    }

    LCD_3dec(mag);
}

void LCD_02dec(uint8_t number) /* display zero-padded 2-digit number */
{
    LCD_data((number / 10) + '0'); // 10^1
    LCD_data((number % 10) + '0'); // 10^0
}

void LCD_03dec(uint8_t number) /* display 3-digit decimal number */
{
    uint8_t rem;

    LCD_data(number / 100 + '0'); // 10^2
    rem = number % 100;
    LCD_data(rem / 10 + '0'); // 10^1
    LCD_data(rem % 10 + '0'); // 10^0
}

void LCD_02hex(uint8_t number) /* display 2-digit hex number */
{
    uint8_t i;

    i = (number >> 4) & 0x0F; // 16^1
    LCD_data((i <= 9) ? (i + '0') : (i - 10 + 'A'));

    i = number & 0x0F; // 16^0
    LCD_data((i <= 9) ? (i + '0') : (i - 10 + 'A'));
}

void LCD_04hex(uint16_t number) /* display 4-digit hex number */
{
    LCD_02hex((uint8_t)(number >> 8));
    LCD_02hex((uint8_t)(number & 0xFF));
}

void LCD_08bin(uint8_t number) /* display 8-bit binary number */
{
    uint8_t mask;

    for (mask = 0x80; mask != 0; mask >>= 1) {
        LCD_data((number & mask) ? '1' : '0');
    }
}

void LCD_1dec1(float number) /* display real number x.x */
{
    uint16_t j;

    j = (uint16_t)(number * 10.0f + 0.5f);
    LCD_data((j / 10) + '0'); // 10^0
    LCD_data('.');
    LCD_data((j % 10) + '0'); // 10^-1
}

void LCD_1dec2(float number) /* display real number x.xx */
{
    uint16_t j;

    j = (uint16_t)(number * 100.0f + 0.5f);
    LCD_data((j / 100) + '0'); // 10^0
    LCD_data('.');
    LCD_02dec((uint8_t)(j % 100)); // 10^-1..10^-2
}

void LCD_1dec3(float number) /* display real number x.xxx */
{
    uint16_t j;

    j = (uint16_t)(number * 1000.0f + 0.5f);
    LCD_data((j / 1000) + '0'); // 10^0
    LCD_data('.');
    j %= 1000;
    LCD_data((j / 100) + '0');     // 10^-1
    LCD_02dec((uint8_t)(j % 100)); // 10^-2..10^-3
}

void LCD_2dec0(float number) /* display real number xx. */
{
    LCD_2dec((uint8_t)number);
    LCD_data('.');
}

void LCD_2dec1(float number) /* display real number xx.x */
{
    uint16_t j;

    j = (uint16_t)(number * 10.0f + 0.5f);
    LCD_2dec((uint8_t)(j / 10)); // 10^1..10^0
    LCD_data('.');
    LCD_data((j % 10) + '0'); // 10^-1
}

void LCD_2dec2(float number) /* display real number xx.xx */
{
    uint16_t j;

    j = (uint16_t)(number * 100.0f + 0.5f);
    LCD_2dec((uint8_t)(j / 100)); // 10^1..10^0
    LCD_data('.');
    LCD_02dec((uint8_t)(j % 100)); // 10^-1..10^-2
}

void LCD_s1dec2(float number) /* floating-point number +/-x.xx */
{
    uint16_t i, j;

    if (number >= 0.0f) {
        LCD_data('+'); // sign +/-
    } else {
        LCD_data('-');
    }

    j = (uint16_t)(fabsf(number) * 100.0f + 0.5f);
    i = j / 100; // 10^0
    LCD_data((uint8_t)(i + '0'));
    LCD_data('.');

    j = j % 100; // 10^-1
    i = j / 10;
    LCD_data((uint8_t)(i + '0'));

    i = j % 10; // 10^-2
    LCD_data((uint8_t)(i + '0'));
}

void LCD_s1dec3(float number) /* display signed real number +x.xxx */
{
    if (number >= 0.0f) {
        LCD_data('+');
    } else {
        LCD_data('-');
        number = -number;
    }

    LCD_1dec3(number);
}

void LCD_s2dec1(uint8_t number) /* display signed real number +xx.x */
{
    if (number >= 0x80) { // positive
        number = number - 0x80;
        LCD_data('+');
    } else { // negative
        number = 0x80 - number;
        LCD_data('-');
    }

    LCD_2dec1((float)number * 10.0f / 128.0f);
}

uint8_t Bin2LED(uint8_t number) /* convert binary to LED pattern */
{
    static const uint8_t led_table[16] = {
        0xFC, 0x60, 0xDA, 0xF2, 0x66, 0xB6, 0xBE, 0xE4,
        0xFE, 0xF6, 0xEE, 0x3E, 0x9C, 0x7A, 0x9E, 0x8E,
    };

    if (number < 16) {
        return led_table[number];
    } else if (number == 'H') {
        return 0x6E;
    } else if (number == '-') {
        return 0x02;
    } else if (number == '.') {
        return 0x01;
    } else if (number == 0x27) {
        return 0x40;
    }

    return 0x00;
}

/* -------------------------------------------------------------------------- */
/*   Graphic LCD Module : Hyundai LCD,HG12605NY-LY,128x64 dot,LED backlight   */
/* -------------------------------------------------------------------------- */
void GLCD_command(uint8_t signal, uint8_t command) /* write a command */
{
    LCD_CONTROL = signal & 0xC0; // D/-I = 0
    asm volatile("push r0");     // delay for 500 ns
    asm volatile("pop r0");
    asm volatile("push r0");
    asm volatile("pop r0");
    LCD_DATABUS = command;                // write command
    LCD_CONTROL = (signal & 0xC0) | 0x20; // E = 1
    asm volatile("push r0");              // delay for 500 ns
    asm volatile("pop r0");
    asm volatile("push r0");
    asm volatile("pop r0");
    LCD_CONTROL = signal & 0xC0; // E = 0
    asm volatile(" NOP      ");
    LCD_CONTROL = 0x00; // clear all control signals
    Delay_us(10);       // wait for GLCD busy
}

void GLCD_data(uint8_t signal, uint8_t character) /* write a data */
{
    LCD_CONTROL = (signal & 0xC0) | 0x10; // D/-I = 1
    asm volatile("push r0");              // delay for 500 ns
    asm volatile("pop r0");
    asm volatile("push r0");
    asm volatile("pop r0");
    LCD_DATABUS = character;              // write data
    LCD_CONTROL = (signal & 0xC0) | 0x30; // E = 1
    asm volatile("push r0");              // delay for 500 ns
    asm volatile("pop r0");
    asm volatile("push r0");
    asm volatile("pop r0");
    LCD_CONTROL = (signal & 0xC0) | 0x10; // E = 0
    asm volatile(" NOP      ");
    LCD_CONTROL = 0x00; // clear all control signals
    Delay_us(10);       // wait GLCD busy
}

void GLCD_clear(void) /* clear GLCD screen */
{
    uint8_t i, j, x;

    LCD_CONTROL = 0x00;       // clear all control signals
    GLCD_command(0xC0, 0x3F); // CS1,CS2 display ON
    GLCD_command(0xC0, 0xC0); // CS1,CS2 display position

    x = 0xB8;
    for (i = 0; i <= 7; i++) {
        GLCD_command(0xC0, x);    // X start address
        GLCD_command(0xC0, 0x40); // Y start address
        for (j = 0; j <= 63; j++) {
            GLCD_data(0xC0, 0x00); // clear CS1 and CS2 screen
        }

        x++;
    }
}
