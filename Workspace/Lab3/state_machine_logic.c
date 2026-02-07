#include "state_machine_logic.h"
#include "hw_interface.h"
#include <ti/devices/msp/msp.h>


state_t GetNextState(state_t current_state, uint32_t input)
{
    state_t new_state = current_state;
    int min_to_normal = 1600;      // Keep track of time from end of long press transitioning from Minute-Set to Normal mode

    new_state.tick_counter = new_state.tick_counter + 1;

    // Button logic
    if (input == 1) {
        new_state.button_time++;
        if (new_state.button_time >= 1600) {    // Long press: 1 sec = 1600 counter ticks = MAX_COUNTER = 32000/PERIOD
            new_state.button_state = BUTTON_LONG_PRESS;
        } else if (new_state.button_time >= 8) {      // Short press: 5 ms = 0.005 * 1600 = 8 counter ticks 
            new_state.button_state = BUTTON_SHORT_PRESS;
        } else if (new_state.button_time > 0) {     // Debouncing: 0-5ms
            new_state.button_state = BUTTON_BOUNCING;
        } else {
            new_state.button_state = BUTTON_IDLE;
        }
    } else {
        if (new_state.button_state == BUTTON_LONG_PRESS) {
            new_state.mode = (current_state.mode + 1) % 3;      // Transition to next mode

            if (new_state.mode == NORMAL) {     // Reset time counter from end of long press if new mode is Normal
                min_to_normal = 0;
            }
        } else if (new_state.button_state == BUTTON_SHORT_PRESS) {
            if (new_state.mode == HOUR_SET) {   // Transition to next Hour state, keeping same Minute
                new_state.minute = current_state.minute;
                new_state.hour = (current_state.hour + 1) % 12;
            } else if (new_state.mode == MINUTE_SET) {      // Transition to next Minute state, keeping same Hour
                new_state.hour = current_state.hour;
                new_state.minute = (current_state.minute + 1) % 12;
            }
        }
        // Reset Button state and time
        new_state.button_state = BUTTON_IDLE;
        new_state.button_time = 0;

        if (new_state.mode == NORMAL) {
            
            if (new_state.tick_counter >= MAX_COUNTER) {
                new_state.tick_counter = 0;

                if (min_to_normal < 1600) {     // Preserve the new active clock time state for 1 sec before advancing to next state
                    min_to_normal++;    // Increment time counter from end of long press
                    new_state.minute = current_state.minute;
                    new_state.hour = current_state.hour;                
                } else {
                    // Transition to next state in Normal mode
                    new_state.minute = current_state.minute + 1;

                    if (current_state.minute == 11) {
                        new_state.minute = 0;
                        new_state.hour = current_state.hour + 1;
                        if (new_state.hour > 11) {
                            new_state.hour = 0;
                        }
                    }
                }
            }
        }
    }
    
    return new_state;
}

int GetStateOutput(state_t current_state) {
    int output = led_mask;
    if ((current_state.tick_counter % 4) == 0) {
        
        switch (current_state.mode) {
            case NORMAL:
                output &= ~(0x1 << minute_leds[current_state.minute].pin_number);
                output &= ~(0x1 << hour_leds[current_state.hour].pin_number);
                break;
            case HOUR_SET:
                output &= ~(0x1 << minute_leds[current_state.minute].pin_number);
                if (((current_state.tick_counter / 16) % 16) == 0) {    // Flashing Hour LED by turning on for 16 ticks every 16^2 ticks
                    output &= ~(0x1 << hour_leds[current_state.hour].pin_number);
                }
                break;
            case MINUTE_SET:
                output &= ~(0x1 << hour_leds[current_state.hour].pin_number);
                if (((current_state.tick_counter / 16) % 16) == 0) {    // Flashing Minute LED by turning on for 16 ticks every 16^2 ticks
                    output &= ~(0x1 << minute_leds[current_state.minute].pin_number);
                }
                break;
            default:
                break;
        }
        
    }
    return output;
}