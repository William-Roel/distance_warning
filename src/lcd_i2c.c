#include <stdint.h>
#include <util/delay.h>
#include "twi.h"
#include "lcd_i2c.h"

// Function to send a nibble to the LCD over I2C
uint8_t lcd_i2c_nibble_send(uint8_t nibble, uint8_t rs) {
    // Ensure only the lower nibble is used and shift it to the upper nibble position
    nibble = (nibble & 0x0F) << 4; 

    //add backlight bit and RS bit to the nibble
    nibble |= LCD_I2C_BACKLIGHT; // Ensure backlight is on
    if (rs) {
        nibble |= LCD_I2C_RS; // Set RS bit if specified
    }

    // Create the enable pulse by setting the EN bit, then clearing it
    uint8_t enable_pulse = nibble | LCD_I2C_EN; // Set the EN bit
    if (twi_start() == 0) {
        if (twi_write(LCD_I2C_ADDRESS << 1, TWI_SLA_W_ACK) == 0) {
            if (twi_write(enable_pulse, TWI_DATA_ACK) == 0) {
                // Clear the EN bit to complete the pulse
                if (twi_write(nibble, TWI_DATA_ACK) == 0) {
                    twi_stop(); // Stop the TWI communication
                    return 1; // Success
                }
            }
        }
    }
    twi_stop(); // Stop the TWI communication
    return 0; // Failure
}

