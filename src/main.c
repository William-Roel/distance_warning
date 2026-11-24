#include <util/delay.h>
#include <avr/io.h>
#include <stdint.h>
#include "twi.h"
#include "buzzer.h"
#include "rgb.h"
#include "lcd_i2c.h"
#include "lcd.h"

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
        _delay_ms(1000);
        //Print PLANTING: to LCD
        lcd_print_text("PLANTING:");

        lcd_clear();
        lcd_set_cursor(1,0);
        lcd_print_text(""); 
    }
    while(1){
        // Main loop    
    }   
}
