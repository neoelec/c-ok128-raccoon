/* -------------------------------------------------------------------------- */
/*  ok128.h : I/O Address Definition &                                        */
/*                                 User Function for OK-128 V2.2 Training Kit */
/* -------------------------------------------------------------------------- */
#ifndef OK128_H
#define OK128_H

#include <avr/io.h>
#include <stdint.h>

#define LCD_DATABUS \
    (*(volatile uint8_t *)0x2000) // LCD/GLCD data, 7-segment LED pattern
#define LCD_CONTROL (*(volatile uint8_t *)0x2100) // LCD/GLCD control signal
#define DIG_SELECT (*(volatile uint8_t *)0x2200)  // 7-segment LED digit select

#define RTC_SECOND (*(volatile uint8_t *)0x2300) // DS12C887 RTC
#define RTC_SEC_ALM (*(volatile uint8_t *)0x2301)
#define RTC_MINUTE (*(volatile uint8_t *)0x2302)
#define RTC_MIN_ALM (*(volatile uint8_t *)0x2303)
#define RTC_HOUR (*(volatile uint8_t *)0x2304)
#define RTC_HOUR_ALM (*(volatile uint8_t *)0x2305)
#define RTC_WEEKDAY (*(volatile uint8_t *)0x2306)
#define RTC_DATE (*(volatile uint8_t *)0x2307)
#define RTC_MONTH (*(volatile uint8_t *)0x2308)
#define RTC_YEAR (*(volatile uint8_t *)0x2309)
#define RTC_A (*(volatile uint8_t *)0x230A)
#define RTC_B (*(volatile uint8_t *)0x230B)
#define RTC_C (*(volatile uint8_t *)0x230C)
#define RTC_D (*(volatile uint8_t *)0x230D)
#define RTC_FLAG (*(volatile uint8_t *)0x230F)

void Kit_initialize(void);
void Delay_us(uint8_t time_us);
void Delay_ms(uint16_t time_ms);
void Beep(void);
uint8_t Key_input(void);

void LCD_command(uint8_t command);
void LCD_data(uint8_t data);
void LCD_string(uint8_t command, const char *string);
void LCD_initialize(void);
void LCD_2dec(uint8_t number);
void LCD_3dec(uint16_t number);
void LCD_4dec(uint16_t number);
void LCD_5dec(uint16_t number);
void LCD_s3dec(int16_t number);
void LCD_02dec(uint8_t number);
void LCD_03dec(uint8_t number);
void LCD_02hex(uint8_t number);
void LCD_04hex(uint16_t number);
void LCD_08bin(uint8_t number);
void LCD_1dec1(float number);
void LCD_1dec2(float number);
void LCD_1dec3(float number);
void LCD_2dec0(float number);
void LCD_2dec1(float number);
void LCD_2dec2(float number);
void LCD_s1dec2(float number);
void LCD_s1dec3(float number);
void LCD_s2dec1(uint8_t number);
uint8_t Bin2LED(uint8_t number);

void GLCD_command(uint8_t signal, uint8_t command);
void GLCD_data(uint8_t signal, uint8_t character);
void GLCD_clear(void);

#endif /* OK128_H */
