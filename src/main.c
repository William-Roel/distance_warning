#include <util/delay.h>
#include <avr/io.h>
#include <stdint.h>
#include "twi.h"
#include "buzzer.h"
#include "rgb.h"
#include "lcd_i2c.h"
#include "lcd.h"
#include "password.h"

int main(void){
    // Initialize TWI
    twi_init();
    // Initialize buzzer
    buzzer_init();
    //Initialize RGB LED
    rgb_init();
    // Initialize LCD
    uint8_t success = 0; // Variable to store the result of LCD send operation
    // 0 is failure, 1 is success
    if(lcd_init() == 1){
        // Set the cursor to the first line and first position (0-indexed)
        lcd_set_cursor(1, 0);

        lcd_byte_send(0x50, 1);
        lcd_byte_send(0x4C, 1);
        lcd_byte_send(0x41, 1);
        lcd_byte_send(0x4E, 1);
        lcd_byte_send(0x54, 1);
        lcd_byte_send(0x49, 1);
        lcd_byte_send(0x4E, 1);
        lcd_byte_send(0x47, 1);
        lcd_byte_send(0x3A, 1); // Print PLANTING: to the LCD

        // Add 123456 as a password
        password_astheris();
        password_add_digit(1);
        _delay_ms(500);
        password_add_digit(2);
        _delay_ms(500);
        password_add_digit(3);
        _delay_ms(500);
        password_add_digit(4);
        _delay_ms(500);
        password_add_digit(5);
        _delay_ms(500);
        password_add_digit(6);
        password_storage();

        password_add_digit(0);
        _delay_ms(500);
        password_add_digit(2);
        _delay_ms(500);
        password_add_digit(3);
        _delay_ms(500);
        password_add_digit(4);
        _delay_ms(500);
        password_add_digit(5);
        _delay_ms(500);
        password_add_digit(6);
        password_verify();

        if(password_verify() == PASSWORD_CORRECT){
            rgb_set_color(RGB_GREEN);
            _delay_ms(1000);
        }
        else if(password_verify() == PASSWORD_INCORRECT){
            rgb_set_color(RGB_RED);
            _delay_ms(1000);
        }
        else{
            rgb_set_color(RGB_GREEN | RGB_RED);
            _delay_ms(1000);
        }
    }
    while(1){
        // Main loop    
    }   
}
