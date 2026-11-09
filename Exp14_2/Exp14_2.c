/* ========================================================================== */
/*         Exp14_2.c : Digital Clock on LCD Module and 7-Segment LED          */
/* ========================================================================== */
/*                         Designed and programmed by Duck-Yong Yoon in 2005. */

#include <stdbool.h>

#include <ok128.h>

static const uint8_t cursor_ring[9] = {
    0xCF, 0x84, 0x87, 0x8A, 0x8E, 0xC3, 0xC6, 0xC9, 0xCC,
};
static uint8_t cursor_idx;
static uint8_t rtc_year, rtc_month, rtc_date, rtc_hour, rtc_minute, rtc_second;
static uint8_t old_second, blink;

static void DSP_RTC(void) /* display clock from RTC */
{
    static const char *const weekday_str[8] = {
        "SAT", "SUN", "MON", "TUE", "WED", "THU", "FRI", "SAT",
    };
    static bool chimed = false;
    uint8_t weekday, raw_hour;

    while ((RTC_A & 0x80) != 0) {
        ; // wait if DS12C887 update is in progress
    }

    rtc_year = RTC_YEAR;
    rtc_month = RTC_MONTH;
    rtc_date = RTC_DATE;
    weekday = RTC_WEEKDAY;
    raw_hour = RTC_HOUR;
    rtc_minute = RTC_MINUTE;
    rtc_second = RTC_SECOND;

    rtc_hour = raw_hour & 0x7FU;

    LCD_command(0x0C); // cursor OFF

    LCD_command(0x81); // display year
    LCD_02hex(0x20);
    LCD_02hex(rtc_year);

    LCD_command(0x86); // display month
    LCD_02hex(rtc_month);

    LCD_command(0x89); // display date
    LCD_02hex(rtc_date);

    LCD_string(0x8C, weekday_str[(weekday <= 7U) ? weekday : 0U]);

    LCD_command(0xC2); // display hour
    LCD_02hex(rtc_hour);
    LCD_command(0xCB); // display AM, PM
    LCD_data((raw_hour < 0x80U) ? 'A' : 'P');

    LCD_command(0xC5); // display minute
    LCD_02hex(rtc_minute);

    LCD_command(0xC8); // display second
    LCD_02hex(rtc_second);

    LCD_command(cursor_ring[cursor_idx]); // go cursor position
    LCD_command(0x0F);                    // cursor ON

    if ((rtc_minute == 0x00U) && (rtc_second == 0x00U)) {
        if (!chimed) {
            Beep();
            chimed = true;
        }
    } else {
        chimed = false;
    }
}

static void DSP_LED(void) /* display clock on 7-segment LED */
{
    uint8_t sec_mod, dot;

    if (rtc_second == old_second) { // check 0.5 sec
        if (blink < 255U) {
            blink++;
        }
    } else {
        blink = 0;
        old_second = rtc_second;
    }

    dot = (blink < 60U) ? 0x01U : 0x00U;
    sec_mod = rtc_second & 0x1FU;

    if ((sec_mod < 0x11U) || (sec_mod > 0x15U)) {
        uint8_t dash = (blink < 60U) ? Bin2LED('-') : 0x00U;

        LCD_DATABUS = Bin2LED(rtc_hour >> 4);
        DIG_SELECT = 0x80;
        Delay_ms(1);
        LCD_DATABUS = Bin2LED(rtc_hour & 0x0FU);
        DIG_SELECT = 0x40;
        Delay_ms(1);
        LCD_DATABUS = dash;
        DIG_SELECT = 0x20;
        Delay_ms(1);
        LCD_DATABUS = Bin2LED(rtc_minute >> 4);
        DIG_SELECT = 0x10;
        Delay_ms(1);
        LCD_DATABUS = Bin2LED(rtc_minute & 0x0FU);
        DIG_SELECT = 0x08;
        Delay_ms(1);
        LCD_DATABUS = dash;
        DIG_SELECT = 0x04;
        Delay_ms(1);
        LCD_DATABUS = Bin2LED(rtc_second >> 4);
        DIG_SELECT = 0x02;
        Delay_ms(1);
        LCD_DATABUS = Bin2LED(rtc_second & 0x0FU);
        DIG_SELECT = 0x01;
        Delay_ms(1);
    } else {
        LCD_DATABUS = Bin2LED(0x20U >> 4);
        DIG_SELECT = 0x80;
        Delay_ms(1);
        LCD_DATABUS = Bin2LED(0x20U & 0x0FU);
        DIG_SELECT = 0x40;
        Delay_ms(1);
        LCD_DATABUS = Bin2LED(rtc_year >> 4);
        DIG_SELECT = 0x20;
        Delay_ms(1);
        LCD_DATABUS = (uint8_t)(Bin2LED(rtc_year & 0x0FU) | dot);
        DIG_SELECT = 0x10;
        Delay_ms(1);
        LCD_DATABUS = Bin2LED(rtc_month >> 4);
        DIG_SELECT = 0x08;
        Delay_ms(1);
        LCD_DATABUS = (uint8_t)(Bin2LED(rtc_month & 0x0FU) | dot);
        DIG_SELECT = 0x04;
        Delay_ms(1);
        LCD_DATABUS = Bin2LED(rtc_date >> 4);
        DIG_SELECT = 0x02;
        Delay_ms(1);
        LCD_DATABUS = (uint8_t)(Bin2LED(rtc_date & 0x0FU) | dot);
        DIG_SELECT = 0x01;
        Delay_ms(1);
    }

    DIG_SELECT = 0x00; // clear 7-segment LED before next LCD bus access
}

static uint8_t BCD_increment(uint8_t number) /* BCD increment (0x00..0x98) */
{
    uint8_t bin = (uint8_t)((number >> 4) * 10U + (number & 0x0FU) + 1U);
    return (uint8_t)(((bin / 10U) << 4) | (bin % 10U));
}

static uint8_t BCD_decrement(uint8_t number) /* BCD decrement (0x01..0x99) */
{
    uint8_t bin = (uint8_t)((number >> 4) * 10U + (number & 0x0FU) - 1U);
    return (uint8_t)(((bin / 10U) << 4) | (bin % 10U));
}

static void Cursor_left(void) /* go cursor left */
{
    cursor_idx = (cursor_idx == 0U) ? 8U : (uint8_t)(cursor_idx - 1U);
}

static void Cursor_right(void) /* go cursor right */
{
    cursor_idx = (cursor_idx == 8U) ? 0U : (uint8_t)(cursor_idx + 1U);
}

static void Increment(void) /* increment time */
{
    uint8_t val, pm, h;

    switch (cursor_ring[cursor_idx]) {
    case 0x84:
        val = RTC_YEAR;
        RTC_YEAR = (val == 0x99U) ? 0x00U : BCD_increment(val);
        break;
    case 0x87:
        val = RTC_MONTH;
        RTC_MONTH = (val == 0x12U) ? 0x01U : BCD_increment(val);
        break;
    case 0x8A:
        val = RTC_DATE;
        RTC_DATE = (val == 0x31U) ? 0x01U : BCD_increment(val);
        break;
    case 0x8E:
        val = RTC_WEEKDAY;
        RTC_WEEKDAY = (val == 0x07U) ? 0x01U : (uint8_t)(val + 1U);
        break;
    case 0xC3:
        val = RTC_HOUR;
        pm = val & 0x80U;
        h = val & 0x7FU;
        h = (h == 0x12U) ? 0x01U : BCD_increment(h);
        RTC_HOUR = pm | h;
        break;
    case 0xC6:
        val = RTC_MINUTE;
        RTC_MINUTE = (val == 0x59U) ? 0x00U : BCD_increment(val);
        break;
    case 0xC9:
        val = RTC_SECOND;
        RTC_SECOND = (val == 0x59U) ? 0x00U : BCD_increment(val);
        break;
    case 0xCC:
        RTC_HOUR ^= 0x80U;
        break;
    default:
        break;
    }
}

static void Decrement(void) /* decrement time */
{
    uint8_t val, pm, h;

    switch (cursor_ring[cursor_idx]) {
    case 0x84:
        val = RTC_YEAR;
        RTC_YEAR = (val == 0x00U) ? 0x99U : BCD_decrement(val);
        break;
    case 0x87:
        val = RTC_MONTH;
        RTC_MONTH = (val == 0x01U) ? 0x12U : BCD_decrement(val);
        break;
    case 0x8A:
        val = RTC_DATE;
        RTC_DATE = (val == 0x01U) ? 0x31U : BCD_decrement(val);
        break;
    case 0x8E:
        val = RTC_WEEKDAY;
        RTC_WEEKDAY = (val == 0x01U) ? 0x07U : (uint8_t)(val - 1U);
        break;
    case 0xC3:
        val = RTC_HOUR;
        pm = val & 0x80U;
        h = val & 0x7FU;
        h = (h == 0x01U) ? 0x12U : BCD_decrement(h);
        RTC_HOUR = pm | h;
        break;
    case 0xC6:
        val = RTC_MINUTE;
        RTC_MINUTE = (val == 0x00U) ? 0x59U : BCD_decrement(val);
        break;
    case 0xC9:
        val = RTC_SECOND;
        RTC_SECOND = (val == 0x00U) ? 0x59U : BCD_decrement(val);
        break;
    case 0xCC:
        RTC_HOUR ^= 0x80U;
        break;
    default:
        break;
    }
}

int main(void)
{
    Kit_initialize(); // initialize OK-128 kit
    Delay_ms(50);     // wait for system stabilization
    LCD_initialize(); // initialize text LCD module

    LCD_string(0x80, " 2005/03/01 TUE "); // display title
    LCD_string(0xC0, "  12:00:00 AM   ");
    LCD_command(0x0F); // cursor ON
    cursor_idx = 0;    // initial cursor position (0xCF)

    Delay_ms(200);
    if (RTC_FLAG != 'G') {  // RTC data are available ?
        RTC_FLAG = 'G';     // initialize RTC data flag
        RTC_YEAR = 0x05;    // initialize year(2005)
        RTC_MONTH = 0x03;   // initialize month(03)
        RTC_DATE = 0x01;    // initialize date(01)
        RTC_WEEKDAY = 0x03; // initialize weekday(TUE)
        RTC_HOUR = 0x12;    // initialize hour(12)
        RTC_MINUTE = 0x00;  // initialize minute(00)
        RTC_SECOND = 0x00;  // initialize second(00)
        RTC_A = 0x2F;       // oscillator ON, SQW=2Hz
        RTC_B = 0x00;       // interrupt disable, SQW disable
    }

    while (true) {
        DSP_RTC(); // display clock on LCD module
        DSP_LED(); // display clock on 7-segment LED

        switch (Key_input()) { // key input
        case 0x70:
            Cursor_left(); // if SW4, go cursor left
            break;
        case 0xB0:
            Cursor_right(); // if SW3, go cursor right
            break;
        case 0xD0:
            Increment(); // if SW2, increment time
            break;
        case 0xE0:
            Decrement(); // if SW1, decrement time
            break;
        default:
            break;
        }
    }
}
