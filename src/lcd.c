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
uint8_t lcd_set_cursor(uint8_t line, uint8_t position) {
    // Validate line and position
    if (line < 1 || line > 2 || position > 15) {
        return 0; // Invalid line or position
    }

    // Calculate the DDRAM address based on the line and position
    uint8_t address = (line == 1) ? 0x80 + position : 0xC0 + position;

    // Send the command to set the cursor position
    if (lcd_byte_send(address, 0) == 1) {
        return 1; // Success
    }
    return 0; // Failure
}

uint8_t lcd_clear(void) {
    // Send the clear display command (0x01)
    if (lcd_byte_send(0x01, 0) == 1) {
        _delay_ms(2); // Wait for 2ms after clear display command
        lcd_set_cursor(1, 0); // Move cursor to the beginning of the first line
        return 1; // Success
    }
    return 0; // Failure
}

uint8_t lcd_clear_line(uint8_t line) {
    // Move the cursor to the beginning of the specified line
    if(lcd_set_cursor(line, 0) == 0){
        return 0; // Failure to move cursor
    }
    // Writing 16 spaces to clear the line
    for (uint8_t i = 0; i < 16; i++) { // Assuming a 16-character wide display
        if (lcd_byte_send(' ', 1) == 0) {
            return 0; // Failure if any space fails to send
        }
    }
    // Move the cursor back to the beginning of the line after clearing 
    if(lcd_set_cursor(line, 0) == 0){
        return 0; // Failure to move cursor back
    }
    return 1; // Success
}


uint8_t lcd_print_text(const char *text){
    uint8_t characters = 0;
    while(text[characters] != '\0'){
        if(lcd_byte_send(text[characters], 1) == 0){
            return 0; //Failed when printing the character
        }
        characters++;
    }
    return 1; // Successfully print all characters
}

uint8_t lcd_print_number(uint16_t number) {
    // Printing function only supports numbers from 0 to 999
    uint8_t hundreds = (number / 100) + '0';
    uint8_t tens = ((number / 10) % 10) + '0';
    uint8_t units = (number % 10) + '0';

    if(hundreds == '0'){
        hundreds = ' '; // Replace leading zero with space
    }
    if(tens == '0' && hundreds == ' '){
        tens = ' '; // Replace leading zero with space if hundreds is also space
    }
    if(lcd_byte_send(hundreds, 1) == 0){
        return 0; // Failed when printing the hundreds digit
    }
    if(lcd_byte_send(tens, 1) == 0){
        return 0; // Failed when printing the tens digit
    }
    if(lcd_byte_send(units, 1) == 0){
        return 0; // Failed when printing the units digit
    }
    return 1; // Successfully printed the number
}