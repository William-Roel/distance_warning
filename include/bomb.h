#ifndef BOMB_H
#define BOMB_H



typedef enum { //Get the current phase based on elapsed time
    PHASE_1 = 1,
    PHASE_2,
    PHASE_3,
    PHASE_4,
    TIME_UP = 0
} BombPhase;

BombPhase bomb_get_phase(uint32_t elapsed_time);
uint16_t bomb_beep_period(BombPhase phase);
#endif // BOMB_H