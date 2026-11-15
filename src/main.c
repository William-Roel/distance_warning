#include <avr/io.h>
#include <stdint.h>
#include <util/delay.h>
#include "timer1.h"
#include "buzzer.h"
#include "rgb_for_buzzer.h"
#include "bomb.h"
#include "adc.h"
#include "twi.h"

int main(void)
{
    // Initialize Timer1
    timer1_init();
    // Initialize buzzer
    buzzer_init();
    // Initialize RGB LED
    buzzer_rgb_init();
    // Get the initial time in milliseconds
    uint32_t start_millis = timer1_get_millis();
    // Initialize TWI (I2C) interface
    twi_init();

    // Main loop
    while (1)
    {
        uint32_t elapsed_ms = timer1_get_millis() - start_millis; // Calculate elapsed time
        BombPhase current_phase = bomb_get_phase(elapsed_ms); // Get the current phase based on elapsed time

        // Control the buzzer based on the current phase
        if (current_phase == PHASE_1)
        {// Phase 1: Beep and blink green for 100ms every 1 second
            if ((elapsed_ms % bomb_beep_period(current_phase)) < 100)
            {
                buzzer_on();
                buzzer_rgb_set_color(RGB_GREEN);
            }
            else
            {
                buzzer_off();
                buzzer_rgb_set_color(RGB_OFF);
            }
        }
        else if(current_phase == PHASE_2)
        {//Phase 2: Beep and blink yellow for 50ms every 500ms
            if((elapsed_ms) % bomb_beep_period(current_phase) < 50)
            {
                buzzer_on();
                buzzer_rgb_set_color(RGB_RED | RGB_GREEN);
            }
            else
            {
                buzzer_off();
                buzzer_rgb_set_color(RGB_OFF);
            }
        }
        else if(current_phase == PHASE_3)
        {//Phase 3: Beep and blink red for 50ms every 250ms
            if((elapsed_ms) % bomb_beep_period(current_phase) < 50)
            {
                buzzer_on();
                buzzer_rgb_set_color(RGB_RED);
            }
            else
            {
                buzzer_off();
                buzzer_rgb_set_color(RGB_OFF);
            }
        }
        else if (current_phase == PHASE_4)
        {//Phase 4: Beeping and turn on red all the phase's time
            buzzer_on();
            buzzer_rgb_set_color(RGB_RED);
        }
        else if(current_phase == TIME_UP)
        {// 40s passed, turn off the buzzer and turn off led after 3s delay
            buzzer_off();
            if(elapsed_ms % 3000 < 100)
            {
                buzzer_rgb_set_color(RGB_OFF);
            }
        }
    }
}
