#include <avr/io.h>
#include <stdint.h>
#include "twi.h"

static int twi_wait_int(void)
{
    uint16_t timeout = TWI_TIMEOUT;
    while (!(TWCR & (1 << TWINT)))
    {
        if (--timeout == 0)
            return -1; // Timeout error
    }
    return 0; // Success
}

int twi_init(void)
{
    // Set SCL frequency to 100kHz
    TWSR = 0x00; // Prescaler value
    TWBR = ((F_CPU / TWI_SCL_CLOCK) - 16) / 2; // Bit rate register value

    // Enable TWI
    TWCR = (1 << TWEN);

    return 0;
}

int twi_start(void)
{
    // Send START condition
    TWCR = (1 << TWINT) | (1 << TWSTA) | (1 << TWEN);


    if(twi_wait_int() != 0)
        return -1; // Timeout error

    // Check if START condition was transmitted successfully
    if ((TWSR & 0xF8) != TWI_START){
        return -1; // Error
    }
    return 0; // Success
}

int twi_write(uint8_t data, uint8_t expected_status)
{
    // Load data into TWDR register
    TWDR = data;
    // Clear TWINT to start transmission
    TWCR = (1 << TWINT) | (1 << TWEN);
    if (twi_wait_int() != 0)
        return -1; // Timeout error

    // Check if data was transmitted successfully
    if ((TWSR & 0xF8) != expected_status)
        return -1; // Error

    return 0; // Success
}

int twi_stop(void)
{
    uint16_t timeout = TWI_TIMEOUT;
    // Send STOP condition
    TWCR = (1 << TWINT) | (1 << TWSTO) | (1 << TWEN);
    // Wait for STOP condition to be executed on bus
    while (TWCR & (1 << TWSTO))
    {
        if (--timeout == 0){
            return -1; // Timeout error
        }
    }  
    return 0; // Success
}