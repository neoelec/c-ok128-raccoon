/* ========================================================================== */
/*              Exp16_3.c : Digital Clock on Graphic LCD Module               */
/* ========================================================================== */
/*                         Designed and programmed by Duck-Yong Yoon in 2005. */

#include <stdbool.h>

#include <glcd128.h>

static void GLCD_2dec1(float number) /* floating-point number xx.x */
{
    uint16_t i, j;

    if (number < 0.0f) {
        number = 0.0f;
    }

    j = (uint16_t)(number * 10.0f + 0.5f);
    i = j / 100; // 10^1
    if (i == 0) {
        GLCD_English(' ');
    } else {
        GLCD_English((uint8_t)(i + '0'));
    }

    j = j % 100; // 10^0
    i = j / 10;
    GLCD_English((uint8_t)(i + '0'));
    GLCD_English('.');

    i = j % 10; // 10^-1
    GLCD_English((uint8_t)(i + '0'));
}

int main(void)
{
    static const char *const weekday_str[8] = { "토", "일", "월", "화",
                                                "수", "목", "금", "토" };
    uint8_t i;
    uint16_t AD_result;

    Kit_initialize(); // initialize OK-128 kit
    Delay_ms(50);     // wait for system stabilization
    LCD_initialize(); // initialize text LCD module

    GLCD_clear();        // initialize GLCD screen
    cursor_flag = false; // cursor off

    LCD_string(0x80, "Graphic LCD Test"); // display title on text LCD
    LCD_string(0xC0, " English/Korean ");
    Beep();

    GLCD_string(0, 0, "2005년 03월 01일"); // display title
    GLCD_string(1, 0, " 오전  12:00:00 ");
    GLCD_string(2, 0, "    (화요일)    ");
    GLCD_string(3, 0, "현재기온  00.0도");

    ADMUX = 0x09; // ADC1*10 with external AREF (differential input)
    Delay_us(200);

    while (true) {
        for (i = 0; i < 10; i++) {
            uint8_t year, month, date, weekday, hour, minute, second;

            while ((RTC_A & 0x80) != 0) {
                ; // wait if DS12C887 update is in progress
            }

            year = RTC_YEAR;
            month = RTC_MONTH;
            date = RTC_DATE;
            weekday = RTC_WEEKDAY;
            hour = RTC_HOUR;
            minute = RTC_MINUTE;
            second = RTC_SECOND;

            GLCD_xy(0, 0); // display year
            GLCD_02hex(0x20);
            GLCD_02hex(year);
            GLCD_xy(0, 7); // display month
            GLCD_02hex(month);
            GLCD_xy(0, 12); // display date
            GLCD_02hex(date);

            GLCD_string(1, 3, (hour < 0x80U) ? "전" : "후");
            GLCD_xy(1, 7); // display hour
            GLCD_02hex(hour & 0x7FU);
            GLCD_xy(1, 10); // display minute
            GLCD_02hex(minute);
            GLCD_xy(1, 13); // display second
            GLCD_02hex(second);

            GLCD_string(2, 5, weekday_str[(weekday <= 7U) ? weekday : 0U]);
            Delay_ms(100);
        }

        AD_result = 0;
        for (i = 0; i < 64; i++) { // read ADC by 64 times
            uint16_t raw;

            ADCSRA = 0xD7; // ADC start with 125 kHz
            while ((ADCSRA & 0x10) == 0x00) {
            }

            raw = ADC;
            if (raw >= 0x0200U) { // clamp negative 10-bit 2's complement offset
                raw = 0U;
            }

            AD_result += raw;
            Delay_us(10);
        }

        AD_result = AD_result / 64;
        GLCD_xy(3, 10); // display temperature(XX.X)
        GLCD_2dec1((float)AD_result * 50.0f / 512.0f);
    }
}
