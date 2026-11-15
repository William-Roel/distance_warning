#include <stdint.h>
#include <util/delay.h>
#include "twi.h"
#include "lcd_i2c.h"

// Function to send a byte of data to the LCD over I2C
uint8_t lcd_i2c_byte_send(uint8_t byte, uint8_t rs) {

    // Send the high nibble first
    if (lcd_i2c_nibble_send((byte >> 4) & 0x0F, rs) == 1) {
        // Send the low nibble next
        if (lcd_i2c_nibble_send(byte & 0x0F, rs) == 1) {
            return 1; // Return success if both nibbles are sent successfully
            }
        }
    return 0; // Return failure if any nibble send fails
}

// Function to send a nibble to the LCD over I2C
uint8_t lcd_i2c_nibble_send(uint8_t nibble, uint8_t rs) {
    // Ensure only the lower nibble is used and shift it to the upper nibble position
    nibble = (nibble & 0x0F) << 4; 

    //add backlight bit and RS bit to the nibble
    nibble |= LCD_I2C_BACKLIGHT; // Ensure backlight is on
    if (rs) {
        nibble |= LCD_I2C_RS; // Set RS bit if specified
    }

    // Create the enable pulse by setting the EN bit, then clearing it
    uint8_t enable_pulse = nibble | LCD_I2C_EN; // Set the EN bit
    if (twi_start() == 0) {
        if (twi_write(LCD_I2C_ADDRESS << 1, TWI_SLA_W_ACK) == 0) {
            if (twi_write(enable_pulse, TWI_DATA_ACK) == 0) {
                // Clear the EN bit to complete the pulse
                if (twi_write(nibble, TWI_DATA_ACK) == 0) {
                    twi_stop(); // Stop the TWI communication
                    return 1; // Success
                }
            }
        }
    }
    twi_stop(); // Stop the TWI communication
    return 0; // Failure
}

uint8_t lcd_i2c_init(void) {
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

    if (lcd_i2c_byte_send(0x28, 0) == 0){        
        return 0; //Function set: 4-bit, 2 line, 5x8 dots
    }
    if (lcd_i2c_byte_send(0x08, 0) == 0){
        return 0; // Display off, cursor off, blink off
    } 
    
    if (lcd_i2c_byte_send(0x01, 0) == 0){       
        return 0; // Clear display, return DDRAM to 0
    }_delay_ms(2); // Wait for 2ms reset after clear display command

    if (lcd_i2c_byte_send(0x06, 0) == 0){        
        return 0; // Entry mode set: increment cursor, without display shift
    }

    if (lcd_i2c_byte_send(0x0C, 0) == 0){       
        return 0; // Display on, cursor off, blink off
    }
    return 1; // Success
}