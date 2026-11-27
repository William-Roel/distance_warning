#include <avr/io.h>
#include <stdint.h>
#include "twi.h"
#include "buzzer.h"
#include "rgb.h"
#include "lcd_i2c.h"
#include "lcd.h"
#include "hcsr04.h"
#include "distance_zone.h"
#include "timer1.h"

int main(void)
{
    // Initialize Timer1
    timer1_init();
    // Initialize TWI
    twi_init();
    // Initialize buzzer
    buzzer_init();
    // Initialize RGB LED
    rgb_init();
    // Initialize HCSR04 sensor
    hcsr04_init();
    // Initialize LCD
    lcd_init();
    lcd_set_cursor(1, 0);
    lcd_print_text("Distance: ");

    uint32_t trigger_time = 0; // Variable to store the last trigger time
    DistanceZone current_zone =
        OUT_OF_RANGE; // Variable to store the current distance zone start with out of range
    DistanceZone previous_zone = ZONE_4; // any initial value, except out_of range

    while (1)
    {
        // Main loop
        uint32_t millis = timer1_get_millis(); // Get the current time in milliseconds
        if (millis - trigger_time >= HCSR04_CYCLE_MS)
        {                         // Check if a full measurement cycle has passed since the last trigger
            uint16_t distance_cm; // Variable to store the distance in centimeters
            if (hcsr04_get_distance(&distance_cm))
            {
                current_zone =
                    distance_zone_get_zone(distance_cm); // Get the current zone based on distance
            }
            else
            {
                current_zone = OUT_OF_RANGE; // If no echo received, set zone to OUT_OF_RANGE
            }
            hcsr04_trigger();
            trigger_time = millis; // Update the last trigger time

            // Check if Out of Range has changed
            if ((previous_zone == OUT_OF_RANGE) != (current_zone == OUT_OF_RANGE))
            {
                if (current_zone == OUT_OF_RANGE)
                {
                    lcd_set_cursor(2, 0);
                    lcd_print_text("Out of range   "); // Print Out of range on the second line
                }
                else
                {
                    lcd_clear_line(2); // Clear the second line if we are now in range
                }
            }
            previous_zone = current_zone; // Update previous zone
            lcd_set_cursor(1, 10); // Move cursor to the position where distance will be printed
            if (current_zone != OUT_OF_RANGE)
            {
                lcd_print_number(distance_cm); // Print the distance in cm
                lcd_print_text(" cm");         // Print the unit
            }
            else
            {
                lcd_print_text("      "); // Clear previous distance
            }
        }
        // Control buzzer and RGB LED based on distance
        // ZONE 4: < 10cm
        if (current_zone == ZONE_4)
        {
            buzzer_on();
            rgb_set_color(RGB_RED); // Red color for close distance
        }

        // Zone 3: 10cm - 20cm
        else if (current_zone == ZONE_3)
        {
            if (millis % distance_zone_beep_period(current_zone) < BEEP_ON_SHORT_MS)
            {
                buzzer_on();
                rgb_set_color(RGB_RED); // Blinking Red color for 50ms
            }
            else
            {
                buzzer_off();
                rgb_set_color(RGB_OFF); // Turn off RGB LED for 50ms
            }
        }

        // Zone 2: 20cm - 35cm
        else if (current_zone == ZONE_2)
        {
            if (millis % distance_zone_beep_period(current_zone) < BEEP_ON_LONG_MS)
            {
                buzzer_on();
                rgb_set_color((RGB_RED | RGB_GREEN)); // Blinking Yellow color for 100ms
            }
            else
            {
                buzzer_off();
                rgb_set_color(RGB_OFF); // Turn off RGB LED for 100ms
            }
        }

        // Zone 1: 35cm - 50cm
        else if (current_zone == ZONE_1)
        {
            if (millis % distance_zone_beep_period(current_zone) < BEEP_ON_LONG_MS)
            {
                buzzer_on();
                rgb_set_color(RGB_GREEN); // Blinking Green color for 100ms
            }
            else
            {
                buzzer_off();
                rgb_set_color(RGB_OFF); // Turn off RGB LED for 100ms
            }
        }
        // Out of range: > 50cm
        else
        {
            buzzer_off();
            rgb_set_color(RGB_OFF); // Turn off RGB LED when out of range
        }
    }
}
