#include <avr/io.h>
#include <stdint.h>
#include "adc.h"

void adc_init(void){
    // Set the reference voltage to AVCC with external capacitor at AREF pin
    ADMUX |= (1 << REFS0);
    
    // Set the ADC prescaler to 128 for 16MHz clock (125kHz ADC clock)
    ADCSRA |= (1 << ADPS2) | (1 << ADPS1) | (1 << ADPS0);
    
    // Enable the ADC
    ADCSRA |= (1 << ADEN);

}


uint16_t adc_read(uint8_t channel) {
    // Select the ADC channel (0-7)
    ADMUX = (ADMUX & 0xF0) | (channel & 0x0F);
    
    // Start the conversion
    ADCSRA |= (1 << ADSC);
    
    // Wait for the conversion to complete
    while (ADCSRA & (1 << ADSC));
    
    // Return the ADC value
    return ADC;
}