#include "state_machine_logic.h"
#include <ti/devices/msp/msp.h>


// Minute FSM
RingState MinuteFSM[12] = {
    {(1 << 27),  1},  // LED12B:  Pin PA27,  Next index 1
    {(1 << 25),  2},  // LED1B:  Pin PA25,  Next index 2
    {(1 << 23),  3},  // LED2B:  Pin PA23,  Next index 3
    {(1 << 21),  4},  // LED3B:  Pin PA21,  Next index 4
    {(1 << 17),  5},  // LED4B:  Pin PA17,  Next index 5
    {(1 << 15),  6},  // LED5B:  Pin PA15,  Next index 6
    {(1 << 13),  7},  // LED6B:  Pin PA13,  Next index 7
    {(1 << 11),  8},  // LED7B:  Pin PA11,  Next index 8
    {(1 << 9),  9},  // LED8B:  Pin PA9,  Next index 9
    {(1 << 7),  10},  // LED9B:  Pin PA7,  Next index 10
    {(1 << 5),  11},  // LED10B:  Pin PA5,  Next index 11
    {(1 << 1),  0}, //  LED11B:  Pin PA1,  Next index 0 (Wrap around)
};

// Hour FSM
RingState HourFSM[12] = {
    {(1 << 0),  1},  // LED12A:  Pin PA0,  Next index 1
    {(1 << 26),  2},  // LED1A:  Pin PA26,  Next index 2
    {(1 << 24),  3},  // LED2A:  Pin PA24,  Next index 3
    {(1 << 22),  4},  // LED3A:  Pin PA22,  Next index 4
    {(1 << 18),  5},  // LED4A:  Pin PA18,  Next index 5
    {(1 << 16),  6},  // LED5A:  Pin PA16,  Next index 6
    {(1 << 14),  7},  // LED6A:  Pin PA14,  Next index 7
    {(1 << 12),  8},  // LED7A:  Pin PA12,  Next index 7
    {(1 << 10),  9},  // LED8A:  Pin PA10,  Next index 9
    {(1 << 8),  10},  // LED9A:  Pin PA8,  Next index 10
    {(1 << 6),  11},  // LED10A:  Pin PA6,  Next index 11
    {(1 << 28),  0}, //  LED11A:  Pin PA28,  Next index 0 (Wrap around)
};


int GetNextStateMin(int mIdx)
{
    // Always move the Minute hand forward
    return MinuteFSM[mIdx].nextIdx;
}

int GetNextStateHour(int mIdx, int hIdx)
{
    // Check for wrap around: if Minute index is 11, next state is 0. Implies a full hour has passed.
    if (mIdx == 11) {
        // Move the Hour hand forward if mIdx passes LED11B
        return HourFSM[hIdx].nextIdx;
    } else {
        return hIdx;
    }
}


int GetStateOutputGPIOA(int mIdx, int hIdx) {
    // Combine the Hour mask and Minute mask with bitwise OR so that the Minute and Hour output bits are set to 1.
    return (MinuteFSM[mIdx].outMask | HourFSM[hIdx].outMask);
}

int GetStateOutputGPIOB(int mIdx, int hIdx) {
    return 0;
};
