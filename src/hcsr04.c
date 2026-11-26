#include <avr/io.h>
#include <avr/interrupt.h>
#include <util/delay.h>
#include "hcsr04.h"
#include "timer1.h"

static uint32_t rising_edge = 0;
static volatile uint16_t echo_width = 0;
static volatile uint8_t echo_received_flag = 0;

void hcsr04_init(void)
{
    // Set trigger pin as output (PB0)
    DDRB |= (1 << PB0);
    // Set trigger pin low initially
    PORTB &= ~(1 << PB0);
    // Set echo pin as input (PD2)
    DDRD &= ~(1 << PD2);

    EICRA |= (1 << ISC00);
    EICRA &= ~(1 << ISC01); // Trigger on any changes

    EIFR = (1 << INTF0); // Clear any pending interrupts
    EIMSK |= (1 << INT0); // Enable external interrupt INT0
}

void hcsr04_trigger(void)
{
    // Send a 10us pulse to trigger the sensor
    // Set PB0 to high for 10 microseconds
    PORTB |= (1 << PB0);
    _delay_us(12);
    PORTB &= ~(1 << PB0); // Set PB0 to low after the pulse
}

ISR(INT0_vect)
{
    if (PIND & (1 << PIND2)) // Rising edge detected
    {
        rising_edge = timer1_get_tick();
    }
    else // Falling edge detected
    {
        uint32_t falling_edge = timer1_get_tick();
        echo_width = (uint16_t)(falling_edge - rising_edge);
        echo_received_flag = 1; // Set the flag to indicate that echo width is available
    }
}


uint8_t hcsr04_get_distance(uint16_t *distance_cm)
{
    uint8_t sreg = SREG; // Save the current state of the status register
    cli(); // Disable interrupts

    uint8_t echo_received = echo_received_flag; // Copy the flag value
    uint16_t width = echo_width; // Copy the echo width value
    echo_received_flag = 0; // Reset the flag to indicate that the echo width has been read

    SREG = sreg; // Restore the previous state of the status register
    if (echo_received == 0)
    {
        return 0; // No new echo width available
    }
    *distance_cm = (width * 4) / 58; // Convert echo width to distance in centimeters
    return 1; // Indicate that a new distance is available
}

