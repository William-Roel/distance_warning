#include <util/delay.h>
#include <avr/io.h>
#include <stdint.h>
#include "twi.h"
#include "buzzer.h"
#include "rgb_for_buzzer.h"
#include "lcd_i2c.h"

int main(void){
    // Initialize TWI
    twi_init();
    // Initialize buzzer
    buzzer_init();
    //Initialize RGB LED
    buzzer_rgb_init();
    // Initialize LCD
    uint8_t success = 0; // Variable to store the result of LCD send operation
    // 0 is failure, 1 is success
    if(lcd_i2c_init() == 1){
        success = lcd_i2c_byte_send(0x41, 1); // Example: Send A to LCD
        if (success == 1) {
            // Handle send success
            buzzer_rgb_set_color(RGB_GREEN); // Set RGB LED to green on success
            }
            else {
            // Handle send failure
                buzzer_rgb_set_color(RGB_RED | RGB_GREEN); // Set RGB LED to yellow on failure
            }
    }
    else {
        // Handle initialization failure
        buzzer_rgb_set_color(RGB_RED); // Set RGB LED to red on initialization failure
    }
    while(1){
        // Main loop
        
    }
}
