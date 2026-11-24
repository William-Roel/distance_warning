#ifndef DISTANCE_ZONE_H
#define DISTANCE_ZONE_H



// Warning zones: the closer the obstacle, the higher the zone
typedef enum {
    ZONE_1 = 1,       // Far       : green LED blinks, slow beep
    ZONE_2,           // Medium    : yellow LED blinks, medium beep
    ZONE_3,           // Near      : red LED blinks, fast beep
    ZONE_4,           // Very near : red LED solid, continuous beep
    OUT_OF_RANGE = 0  // No obstacle detected / beyond the farthest threshold: LED off, buzzer silent
} DistanceZone;

// Map a measurement to its warning zone
// TODO: input is still elapsed time (ms) from the old logic, change it to distance (cm)
DistanceZone distance_zone_get_zone(uint32_t elapsed_time);
// Beep period (ms) of a zone, 0 means no periodic beep (solid or silent)
uint16_t distance_zone_beep_period(DistanceZone zone);
#endif // DISTANCE_ZONE_H