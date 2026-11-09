/* ========================================================================== */
/*             Exp15_1.c : Graphic Display on Graphic LCD Module              */
/* ========================================================================== */
/*                         Designed and programmed by Duck-Yong Yoon in 2005. */

#include <math.h>
#include <stdbool.h>

#include <ok128.h>

static uint8_t screen[8][128]; // screen buffer

static void Axis_xy(uint8_t x, uint8_t y) /* set x, y axis position */
{
    GLCD_command(0xC0, 0xB8 + x); // X address(0 - 7)

    if (y <= 63) { // if y <= 63, CS1 Y address
        GLCD_command(0x40, 0x40 + y);
    } else { // if y >= 64, CS2 Y address
        GLCD_command(0x80, 0x40 + y - 64);
    }
}

static void Draw(void) /* draw screen with buffer data */
{
    uint8_t x, y;

    for (x = 0; x <= 7; x++) {
        Axis_xy(x, 0); // draw CS1 area
        for (y = 0; y <= 63; y++) {
            GLCD_data(0x40, screen[x][y]);
        }

        Axis_xy(x, 64); // draw CS2 area
        for (y = 64; y <= 127; y++) {
            GLCD_data(0x80, screen[x][y]);
        }
    }
}

static void Clear_screen(void) /* clear buffer and GLCD screen */
{
    uint8_t x, y;

    LCD_CONTROL = 0x00;       // clear all control signals
    GLCD_command(0xC0, 0x3F); // CS1,CS2 display ON
    GLCD_command(0xC0, 0xC0); // CS1,CS2 display position

    for (x = 0; x <= 7; x++) { // clear screen buffer
        for (y = 0; y <= 127; y++) {
            screen[x][y] = 0;
        }
    }

    Draw(); // clear screen
}

static void Dot(int16_t xx,
                int16_t y) /* draw a dot on GLCD with signed clipping */
{
    uint8_t page;

    if ((xx < 0) || (xx > 63) || (y < 0) || (y > 127)) {
        return;
    }

    page = (uint8_t)(xx >> 3);
    screen[page][y] |= (uint8_t)(1U << (xx & 7));

    Axis_xy(page, (uint8_t)y);
    GLCD_data((y <= 63) ? 0x40 : 0x80, screen[page][y]);
}

static void Line(uint8_t x1, uint8_t y1, uint8_t x2,
                 uint8_t y2) /* draw a straight line */
{
    int16_t x, y;

    if (y1 != y2) {
        if (y1 < y2) {
            for (y = y1; y <= y2; y++) {
                x = (int16_t)(x1 + (y - y1) * (x2 - x1) / (y2 - y1));
                Dot(x, y);
            }
        } else {
            for (y = y1; y >= y2; y--) {
                x = (int16_t)(x1 + (y - y1) * (x2 - x1) / (y2 - y1));
                Dot(x, y);
            }
        }
    } else if (x1 != x2) {
        if (x1 < x2) {
            for (x = x1; x <= x2; x++) {
                y = (int16_t)(y1 + (x - x1) * (y2 - y1) / (x2 - x1));
                Dot(x, y);
            }
        } else {
            for (x = x1; x >= x2; x--) {
                y = (int16_t)(y1 + (x - x1) * (y2 - y1) / (x2 - x1));
                Dot(x, y);
            }
        }
    } else {
        Dot(x1, y1);
    }
}

static void Rectangle(uint8_t x1, uint8_t y1, uint8_t x2,
                      uint8_t y2) /* draw a rectangle */
{
    Line(x1, y1, x1, y2); // horizontal line
    Line(x2, y1, x2, y2);
    Line(x1, y1, x2, y1); // vertical line
    Line(x1, y2, x2, y2);
}

static void Circle(uint8_t x1, uint8_t y1, uint8_t r) /* draw a circle */
{
    int16_t x, y, span, offset;
    int32_t r2 = (int32_t)r * (int32_t)r;

    span = (int16_t)(((int16_t)r * 3) / 4);

    for (y = (int16_t)y1 - span; y <= (int16_t)y1 + span; y++) {
        int32_t dy = y - (int16_t)y1;
        int32_t rem = r2 - dy * dy;
        if (rem < 0) {
            rem = 0;
        }

        offset = (int16_t)(sqrtf((float)rem) + 0.5f);
        Dot((int16_t)x1 + offset, y);
        Dot((int16_t)x1 - offset, y);
    }

    for (x = (int16_t)x1 - span; x <= (int16_t)x1 + span; x++) {
        int32_t dx = x - (int16_t)x1;
        int32_t rem = r2 - dx * dx;
        if (rem < 0) {
            rem = 0;
        }

        offset = (int16_t)(sqrtf((float)rem) + 0.5f);
        Dot(x, (int16_t)y1 + offset);
        Dot(x, (int16_t)y1 - offset);
    }
}

int main(void)
{
    uint8_t x, y, i;

    Kit_initialize(); // initialize OK-128 kit
    Delay_ms(50);     // wait for system stabilization
    LCD_initialize(); // initialize text LCD module

    Clear_screen(); // initialize GLCD screen

    LCD_string(0x80, "Graphic LCD Test"); // display title on text LCD
    LCD_string(0xC0, "  Graph Screen  ");
    Beep();

    while (true) {
        for (i = 0, x = 0, y = 0; i <= 7;
             i++, x += 4, y += 8) { // graphic show 1
            Rectangle(x, y, 63 - x, 127 - y);
            Delay_ms(300);
        }

        Delay_ms(1000);
        for (i = 0; i <= 63; i++) { // (scroll up)
            GLCD_command(0xC0, 0xC0 + i);
            Delay_ms(100);
        }

        GLCD_command(0xC0, 0xC0);
        Delay_ms(3000);
        Clear_screen();

        for (i = 0, x = 0, y = 0; i <= 7;
             i++, x += 4, y += 4) { // graphic show 2
            Rectangle(x, y, 63 - x, 63 - y);
            Rectangle(x, y + 64, 63 - x, 127 - y);
            Delay_ms(300);
        }

        Delay_ms(3000);
        Clear_screen();

        Rectangle(0, 0, 63, 127); // graphic show 3
        Delay_ms(300);
        for (i = 0, x = 7, y = 15; i <= 7; i++, x += 8, y += 16) {
            Line(x, 0, 0, y);
            Line(0, 127 - y, x, 127);
            Delay_ms(300);
        }

        for (i = 0, x = 7, y = 15; i <= 7; i++, x += 8, y += 16) {
            Line(63, y, x, 127);
            Line(x, 0, 63, 127 - y);
            Delay_ms(300);
        }

        for (i = 0, x = 0, y = 0; i <= 7; i++, x += 4, y += 8) {
            Rectangle(x, y, 63 - x, 127 - y);
            Delay_ms(300);
        }

        Delay_ms(3000);
        Clear_screen();

        Rectangle(0, 0, 63, 127); // graphic show 4
        Delay_ms(300);
        for (i = 7; i <= 63; i += 8) {
            Circle(31, 63, i);
            Delay_ms(300);
        }

        Delay_ms(1000);
        for (i = 63; i != 0; i--) { // (scroll down)
            GLCD_command(0xC0, 0xC0 + i);
            Delay_ms(100);
        }

        GLCD_command(0xC0, 0xC0);
        Delay_ms(3000);
        Clear_screen();

        for (i = 3; i <= 31; i += 4) { // graphic show 5
            Circle(31, 31, i);
            Circle(31, 95, i);
            Delay_ms(300);
        }

        Delay_ms(3000);
        Clear_screen();
    }
}
