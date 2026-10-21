#include <avr/io.h>
#include <stdint.h>
#include "twi.h"

int twi_init(void)
{
    // Set SCL frequency to 100kHz
    TWSR = 0x00; // Prescaler value
    TWBR = ((F_CPU / 100000UL) - 16) / 2; // Bit rate register value

    // Enable TWI
    TWCR = (1 << TWEN);

    return 0;
}

int twi_start(uint8_t address)
{
    // Send START condition
    TWCR = (1 << TWINT) | (1 << TWSTA) | (1 << TWEN);
    while (!(TWCR & (1 << TWINT))); // Wait for TWINT flag set

    // Check if START condition was transmitted successfully
    if ((TWSR & 0xF8) != address)
        return -1; // Error

    return 0; // Success
}

int twi_write(uint8_t data, uint8_t expected_status)
{
    // Load data into TWDR register
    TWDR = data;
    // Clear TWINT to start transmission
    TWCR = (1 << TWINT) | (1 << TWEN);
    while (!(TWCR & (1 << TWINT))); // Wait for TWINT flag set

    // Check if data was transmitted successfully
    if ((TWSR & 0xF8) != expected_status)
        return -1; // Error

    return 0; // Success
}

int twi_stop(void)
{
    // Send STOP condition
    TWCR = (1 << TWINT) | (1 << TWSTO) | (1 << TWEN);
    // Wait for STOP condition to be executed on bus
    while (TWCR & (1 << TWSTO));

    return 0; // Success
}