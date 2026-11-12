#ifndef TWI_H
#define TWI_H

#include <stdint.h>

#ifndef F_CPU
#define F_CPU 16000000UL // Define the CPU frequency for bit rate calculation
#endif

#define TWI_SCL_CLOCK 100000UL // Define the desired SCL clock frequency (100kHz)
#define TWI_TIMEOUT 30000U

#define TWI_START 0x08 // START condition transmitted
#define TWI_SLA_W_ACK 0x18 // SLA+W transmitted, ACK received  
#define TWI_SLA_R_ACK 0x40 // SLA+R transmitted, ACK received
#define TWI_DATA_ACK 0x28 // Data byte transmitted, ACK received

static int twi_wait_int(void);
int twi_init(void);
int twi_start(void);
int twi_write(uint8_t data, uint8_t expected_status);
int twi_stop(void);

#endif