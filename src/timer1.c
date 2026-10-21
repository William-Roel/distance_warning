#include <avr/io.h>
#include "timer1.h"
#include <stdint.h>
#include <avr/interrupt.h>

static volatile uint32_t timer1_millis = 0; // Variable to store the number of milliseconds elapsed

void timer1_init(void) {
    // Set TCCR1A
    TCCR1A = 0;

    // Set OCR1A
    OCR1A = 249; // Set compare value for 1ms interrupt (assuming 16MHz clock)

    // Enable Timer1 Compare A Match Interrupt
    TIMSK1 |= (1 << OCIE1A);

    //Select bit WGM12 in TCCR1B to enable CTC mode
    TCCR1B |= (1 << WGM12);
    TCCR1B |= (1 << CS11) | (1 << CS10); // Set prescaler to 64

    //Enable global interrupts
    SREG |= (1 << SREG_I);

}

ISR(TIMER1_COMPA_vect) {
    timer1_millis++; // Increment the millisecond counter
}

uint32_t timer1_get_millis(void) {
    uint8_t sreg = SREG; // Save the current state of the status register
    cli(); // Disable interrupts
    uint32_t millis = timer1_millis; // Read the millisecond counter
    SREG = sreg; // Restore the previous state of the status register
    return millis;
}
