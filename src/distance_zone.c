
#include "distance_zone.h"

// Upper limit of each zone (ZONE_1 -> ZONE_4)
// TODO: still the old time limits in ms, replace with distance thresholds in cm (50 / 35 / 20 / 10)
static const uint32_t distance_zone[4] = {50, 35, 20, 10};

// Beep period (ms) for ZONE_1 -> ZONE_3, ZONE_4 beeps continuously
static const uint16_t beep_period[3] = {1000, 500, 250}; 


DistanceZone distance_zone_get_zone(uint32_t distance)
{
    if(distance > distance_zone[0])
    {
        return OUT_OF_RANGE; // out of range
    }
    else if(distance > distance_zone[1])
    {
        return ZONE_1;
    }
    else if(distance > distance_zone[2])
    {
        return ZONE_2;
    }
    else if(distance > distance_zone[3])
    {
        return ZONE_3;
    }
    else
    {
        return ZONE_4; // Very close, continuous beep
    }
}



// Get the beep period of the current warning zone
uint16_t distance_zone_beep_period(DistanceZone zone)
{
    switch (zone)
    {
        case ZONE_1:
            return beep_period[0];
        case ZONE_2:
            return beep_period[1];
        case ZONE_3:
            return beep_period[2];
        default:
            return 0; // No beep period for OUT_OF_RANGE
    }
}
