#include <stdint.h>
#include "distance_zone.h"

static const uint32_t defuse_phase[4] = {20000, 30000, 35000, 40000}; // End time of each phase in milliseconds

// Period of beeps for each phase except the last phase
static const uint16_t beep_period[3] = {1000, 500, 250}; 


DistanceZone distance_zone_get_phase(uint32_t elapsed_time)
{
    if(elapsed_time< defuse_phase[0])
    {
        return PHASE_1;
    }
    else if(elapsed_time< defuse_phase[1])
    {
        return PHASE_2;
    }
    else if(elapsed_time< defuse_phase[2])
    {
        return PHASE_3;
    }
    else if(elapsed_time< defuse_phase[3])
    {
        return PHASE_4;
    }
    else
    {
        return TIME_UP; // Time up
    }
}


//Get beep based on distance zone phase
uint16_t distance_zone_beep_period(DistanceZone phase)
{
    switch (phase)
    {
        case PHASE_1:
            return beep_period[0];
        case PHASE_2:
            return beep_period[1];
        case PHASE_3:
            return beep_period[2];
        default:
            return 0; // No beep for PHASE_4 and TIME_UP
    }
}
