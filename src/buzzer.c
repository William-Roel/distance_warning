#include <avr/io.h>
#include "buzzer.h"



void buzzer_init(void) {
    // Turn off the buzzer initially
    buzzer_off();

    // Set PD3 as output
    DDRD |= (1 << DDD3);
}

void buzzer_on(void) {
    // Set PD3 to HIGH to turn on the buzzer
    PORTD |= (1 << PORTD3);
}

void buzzer_off(void) {
    // Set PD3 to LOW to turn off the buzzer
    PORTD &= ~(1 << PORTD3);
}