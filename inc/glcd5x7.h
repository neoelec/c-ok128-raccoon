/* -------------------------------------------------------------------------- */
/*  glcd5x7.h : 5x7 ASCII-Only Graphic LCD Driver (HG12605NY-LY, 8x20 grid)   */
/* -------------------------------------------------------------------------- */
#ifndef GLCD5X7_H
#define GLCD5X7_H

#include <stdbool.h>

#include "ok128.h"

extern bool glcd5x7_cursor_flag;
extern uint8_t glcd5x7_xcursor, glcd5x7_ycursor;

void GLCD5x7_xy(uint8_t x, uint8_t y);
void GLCD5x7_character(uint8_t character);
void GLCD5x7_string(uint8_t x, uint8_t y, const char *string);

#endif /* GLCD5X7_H */
