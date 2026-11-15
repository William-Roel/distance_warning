#ifndef LCD_I2C_H
#define LCD_I2C_H

#include <stdint.h>
#include "twi.h"


#define LCD_I2C_ADDRESS 0x26 // I2C address of the LCD 
//(7-bit address, left-shifted by 1 for write operation)


#define LCD_I2C_RS    (1 << 0) // Register Select bit (0x01)
#define LCD_I2C_RW    (1 << 1) // Read/Write bit (0x02)
#define LCD_I2C_EN    (1 << 2) // Enable bit (0x04)
#define LCD_I2C_BACKLIGHT (1 << 3) // Backlight control bit (0x08)

#define LCD_I2C_D4    (1 << 4) // Data bit 4 (0x10)
#define LCD_I2C_D5    (1 << 5) // Data bit 5 (0x20)
#define LCD_I2C_D6    (1 << 6) // Data bit 6 (0x40)
#define LCD_I2C_D7    (1 << 7) // Data bit 7 (0x80)


uint8_t lcd_i2c_byte_send(uint8_t byte, uint8_t rs); 
uint8_t lcd_i2c_nibble_send(uint8_t nibble, uint8_t rs);
uint8_t lcd_i2c_init(void);

#endif // LCD_I2C_H