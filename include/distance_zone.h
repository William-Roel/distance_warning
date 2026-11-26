#ifndef DISTANCE_ZONE_H
#define DISTANCE_ZONE_H

#include <stdint.h>

// How long the buzzer/LED stays ON at the start of each beep period (ms).
// Must be shorter than the shortest beep period (250 ms), otherwise the beep never stops.
#define BEEP_ON_LONG_MS  100 // ZONE_1, ZONE_2: slower beeps, longer "tiit"
#define BEEP_ON_SHORT_MS 50  // ZONE_3: fast beeps, short "tit"

// Warning zones: the closer the obstacle, the higher the zone
typedef enum {
    ZONE_1 = 1,       // Far       : green LED blinks, slow beep
    ZONE_2,           // Medium    : yellow LED blinks, medium beep
    ZONE_3,           // Near      : red LED blinks, fast beep
    ZONE_4,           // Very near : red LED solid, continuous beep
    OUT_OF_RANGE = 0  // No obstacle detected / beyond the farthest threshold: LED off, buzzer silent
} DistanceZone;


DistanceZone distance_zone_get_zone(uint32_t distance);
uint16_t distance_zone_beep_period(DistanceZone zone);
#endif // DISTANCE_ZONE_H