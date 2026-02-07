#ifndef state_machine_logic_include
#define state_machine_logic_include

#include <stdint.h>

// PERIOD * MAX_COUNTER = 32000
#define PERIOD 20 // This means updates every 0.625 ms
#define MAX_COUNTER 1600 // This needs to be a multiple of 4 for modulo PWM to work!

// 4 button states
typedef enum {
    BUTTON_IDLE = 0,
    BUTTON_BOUNCING,
    BUTTON_SHORT_PRESS,
    BUTTON_LONG_PRESS,
} button_state_t;

// 3 operating modes
typedef enum {
    NORMAL,
    HOUR_SET,
    MINUTE_SET,
} mode_t;

// heirarchical state variable
typedef struct {
    mode_t mode;
    int hour;
    int minute;
    int tick_counter;
    button_state_t button_state;
    int button_time;
} state_t;

state_t GetNextState(state_t current_state, uint32_t input);

int GetStateOutput(state_t current_state);


#endif /* state_machine_logic_include */
