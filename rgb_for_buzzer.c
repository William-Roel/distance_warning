#include <avr/io.h>
#include <stdint.h>
#include "rgb_for_buzzer.h"


void buzzer_rgb_init(void) {
    //Reset the PORTD5 and PORTD6 to 0 to turn off the RGB LED initially
    PORTD &= ~(RGB_RED | RGB_GREEN);

    // Initialize RGB LED pins as outputs
    DDRD |= (1 << DDD5) | (1 << DDD6); // Set PORTD5 and PORTD6 as output for red and green);
}

//Set color except blue, since blue is not used in this project
void buzzer_rgb_set_color(uint8_t color) {
    // Set the RGB LED colors
    if (color & RGB_RED) {
        PORTD |= RGB_RED;
    } else {
        PORTD &= ~RGB_RED;
    }

    if (color & RGB_GREEN) {
        PORTD |= RGB_GREEN;
    } else {
        PORTD &= ~RGB_GREEN;
    }
}