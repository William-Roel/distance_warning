#ifndef LCD_H
#define LCD_H

#include <stdint.h>

#define LINE1       0x80
#define LINE2       0xC0

uint8_t lcd_byte_send(uint8_t byte, uint8_t rs);
uint8_t lcd_init(void);
uint8_t lcd_set_cursor(uint8_t line, uint8_t position);
uint8_t lcd_clear(void);
uint8_t lcd_clear_line(uint8_t line);
uint8_t lcd_print_text(const char *text);
uint8_t lcd_print_number(uint16_t number);

#endif //LCD_H