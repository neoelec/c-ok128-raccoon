/* -------------------------------------------------------------------------- */
/*  glcd128.h : 8x16 English & 16x16 Korean Graphic LCD Driver (HG12605NY-LY) */
/* -------------------------------------------------------------------------- */
#ifndef GLCD128_H
#define GLCD128_H

#include <stdbool.h>

#include "ok128.h"

extern bool cursor_flag;
extern uint8_t xcursor, ycursor;

void GLCD_xy(uint8_t x, uint8_t y);
void GLCD_xy_row(uint8_t x, uint8_t y, uint8_t row);
void GLCD_English(uint8_t Ecode);
void GLCD_Korean(uint16_t Kcode);
void GLCD_string(uint8_t x, uint8_t y, const char *string);
void GLCD_02hex(uint8_t number);

#endif /* GLCD128_H */
