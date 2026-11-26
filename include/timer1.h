#ifndef TIMER1_H
#define TIMER1_H

#include <stdint.h>


void timer1_init(void);
uint32_t timer1_get_millis(void);
uint32_t timer1_get_tick(void);

#endif // TIMER1_H