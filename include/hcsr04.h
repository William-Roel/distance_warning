#ifndef HCSR04_H
#define HCSR04_H

#include <stdint.h>
#define HCSR04_NO_ECHO    ((uint16_t)UINT16_MAX) // Define a constant for no echo received

void hcsr04_init(void);
void hcsr04_trigger(void);
uint8_t hcsr04_get_distance(uint16_t *distance_cm);

#endif // HCSR04_H