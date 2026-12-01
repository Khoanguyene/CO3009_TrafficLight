#ifndef CO3009_LCD_H
#define CO3009_LCD_H

#include <stdint.h>

#define LCD_COLUMNS 16U
#define LCD_ROWS 2U

/* Rows are numbered 0 and 1. Text is truncated or padded to 16 cells. */
void lcd_set_line(uint8_t row, const char *text);

/* Call every 10 ms from the dispatcher. */
void lcd_update(void);

#endif
