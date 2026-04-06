#include "state_machine_logic.h"
#include "hw_interface.h"
#include <ti/devices/msp/msp.h>

int notes[26] = {E6, D6, C6, D6, E6, E6, E6, D6, D6, D6, E6, E6, E6, E6, D6, C6, D6, E6, E6, E6, C6, D6, D6, E6, D6, C6};
int times[26] = {qtr, qtr, qtr, qtr, qtr, qtr, half, qtr, qtr, half, qtr, qtr, half, qtr, qtr, qtr, qtr, qtr, qtr, qtr, qtr, qtr, qtr, qtr, qtr, whole};

state_t GetNextState(state_t current_state, uint32_t input)
{
    state_t new_state = current_state;

    new_state.tick_counter = new_state.tick_counter + 1;

    switch (current_state.mode) {
            case MUSIC:
                
                if (input != (SW1 + SW2 + SW3 + SW4)) {
                    new_state.mode = BUTTONS;
                } else {
                    
                    new_state.note_time = new_state.note_time + 1;

                    if (new_state.note_time >= times[new_state.note_index]) {
                        // Update note index
                        new_state.note_index = (current_state.note_index + 1) % 26;
                        new_state.note_time = 0;
                        new_state.note_play = 1;
                    }
                    else if (new_state.note_time >= times[new_state.note_index] - 200) {
                        new_state.note_play = 0;
                    }
                    
                }
                break;
            
            case BUTTONS:
                // SW1
                if ((input & SW1) == 0) {
                    new_state.sw1.button_time++;
                    if (new_state.sw1.button_time >= 8) {    // Short press: 5 ms = 0.005 * 1600 = 8 counter ticks
                        new_state.sw1.button_state = BUTTON_SHORT_PRESS;
                    } else if (new_state.sw1.button_time > 0) {     // Debouncing: 0-5ms
                        new_state.sw1.button_state = BUTTON_BOUNCING;
                    } else {
                        new_state.sw1.button_state = BUTTON_IDLE;
                    }
                } // SW2
                else if ((input & SW2) == 0) {
                    new_state.sw2.button_time++;
                    if (new_state.sw2.button_time >= 8) {    // Short press: 5 ms = 0.005 * 1600 = 8 counter ticks
                        new_state.sw2.button_state = BUTTON_SHORT_PRESS;
                    } else if (new_state.sw2.button_time > 0) {     // Debouncing: 0-5ms
                        new_state.sw2.button_state = BUTTON_BOUNCING;
                    } else {
                        new_state.sw2.button_state = BUTTON_IDLE;
                    }
                } // SW3
                else if ((input & SW3) == 0) {
                    new_state.sw3.button_time++;
                    if (new_state.sw3.button_time >= 8) {    // Short press: 5 ms = 0.005 * 1600 = 8 counter ticks
                        new_state.sw3.button_state = BUTTON_SHORT_PRESS;
                    } else if (new_state.sw3.button_time > 0) {     // Debouncing: 0-5ms
                        new_state.sw3.button_state = BUTTON_BOUNCING;
                    } else {
                        new_state.sw3.button_state = BUTTON_IDLE;
                    }
                } // SW4
                else if ((input & SW4) == 0) {
                    new_state.sw4.button_time++;
                    if (new_state.sw4.button_time >= 8) {    // Short press: 5 ms = 0.005 * 1600 = 8 counter ticks
                        new_state.sw4.button_state = BUTTON_SHORT_PRESS;
                    } else if (new_state.sw4.button_time > 0) {     // Debouncing: 0-5ms
                        new_state.sw4.button_state = BUTTON_BOUNCING;
                    } else {
                        new_state.sw4.button_state = BUTTON_IDLE;
                    }
                } // No buttons pressed
                else {
                    // Reset Button state and time
                    new_state.sw1.button_state = BUTTON_IDLE;
                    new_state.sw1.button_time = 0;
                    new_state.sw2.button_state = BUTTON_IDLE;
                    new_state.sw2.button_time = 0;
                    new_state.sw3.button_state = BUTTON_IDLE;
                    new_state.sw3.button_time = 0;
                    new_state.sw4.button_state = BUTTON_IDLE;
                    new_state.sw4.button_time = 0;
                }
                break;
            default:
                break;
    }

    return new_state;
}

void GetStateOutput(state_t current_state) {
    if ((current_state.tick_counter % 4) == 0) {
        
        switch (current_state.mode) {
            case MUSIC:
                //Enable for some time, then Disable for a bit so total time = note duration
                if (current_state.note_play == 1) {
                    EnableTimerA1PWM();
                    SetTimerA1Period(notes[current_state.note_index]);
                } else {
                    DisableTimerA1PWM();
                }
                break;
            
            case BUTTONS:
                // If short press, enable PWM and set period/duty cycle
                if (current_state.sw1.button_state == BUTTON_SHORT_PRESS) {
                    EnableTimerA1PWM();
                    SetTimerA1Period(G5);
                } else if (current_state.sw2.button_state == BUTTON_SHORT_PRESS) {
                    EnableTimerA1PWM();
                    SetTimerA1Period(C6);
                } else if (current_state.sw3.button_state == BUTTON_SHORT_PRESS) {
                    EnableTimerA1PWM();
                    SetTimerA1Period(E6);
                } else if (current_state.sw4.button_state == BUTTON_SHORT_PRESS) {
                    EnableTimerA1PWM();
                    SetTimerA1Period(G6);
                } else {
                    DisableTimerA1PWM();
                }
                break;
            
            default:
                break;
        }
    }
}
