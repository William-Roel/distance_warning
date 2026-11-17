#ifndef RGB_H
#define RGB_H

#include <stdint.h>
#include <avr/io.h>

void rgb_init(void);
void rgb_set_color(uint8_t color);

// Define RGB LED pin masks without blue
#define RGB_RED                 (1<<PORTD5)
#define RGB_GREEN               (1<<PORTD6)
#define RGB_OFF                 (0)



#endif // RGB_H