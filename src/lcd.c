#include <util/delay.h>
#include "lcd.h"
#include "lcd_i2c.h"

// Function to send a byte of data to the LCD over I2C
uint8_t lcd_byte_send(uint8_t byte, uint8_t rs) {

    // Send the high nibble first
    if (lcd_i2c_nibble_send((byte >> 4) & 0x0F, rs) == 1) {
        // Send the low nibble next
        if (lcd_i2c_nibble_send(byte & 0x0F, rs) == 1) {
            return 1; // Return success if both nibbles are sent successfully
            }
        }
    return 0; // Return failure if any nibble send fails
}


// Function to initialize the LCD over I2C
uint8_t lcd_init(void) {
    // Send initialization commands to the LCD
    _delay_ms(50); // 0. Wait for more than 40ms after power rises above 2.7V

    // 1. Send first nibble(0011) to set the LCD to 4-bit mode
    if (lcd_i2c_nibble_send(0x03, 0) == 0){        
        return 0;
    }
    _delay_ms(5); // Wait for more than 4.1ms after the first nibble

    // 2. Send second nibble(0011) to set the LCD to 4-bit mode
    if (lcd_i2c_nibble_send(0x03, 0) == 0){        
        return 0; 
    }
    _delay_us(150); // Wait for more than 100us after the second nibble

    // 3. Send third nibble(0011) to set the LCD to 4-bit mode
    if (lcd_i2c_nibble_send(0x03, 0) == 0){        
        return 0;
    }

    // 4. Send fourth nibble(0010) to set the LCD to 4-bit mode
    if (lcd_i2c_nibble_send(0x02, 0) == 0){        
        return 0;
    }

    if (lcd_byte_send(0x28, 0) == 0){        
        return 0; //Function set: 4-bit, 2 line, 5x8 dots
    }
    if (lcd_byte_send(0x08, 0) == 0){
        return 0; // Display off, cursor off, blink off
    } 
    
    if (lcd_byte_send(0x01, 0) == 0){       
        return 0; // Clear display, return DDRAM to 0
    }_delay_ms(2); // Wait for 2ms reset after clear display command

    if (lcd_byte_send(0x06, 0) == 0){        
        return 0; // Entry mode set: increment cursor, without display shift
    }

    if (lcd_byte_send(0x0C, 0) == 0){       
        return 0; // Display on, cursor off, blink off
    }
    return 1; // Success
}