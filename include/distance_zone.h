#ifndef DISTANCE_ZONE_H
#define DISTANCE_ZONE_H



typedef enum { //Get the current phase based on elapsed time
    PHASE_1 = 1,
    PHASE_2,
    PHASE_3,
    PHASE_4,
    TIME_UP = 0
} DistanceZone;

DistanceZone distance_zone_get_phase(uint32_t elapsed_time);
uint16_t distance_zone_beep_period(DistanceZone phase);
#endif // DISTANCE_ZONE_H