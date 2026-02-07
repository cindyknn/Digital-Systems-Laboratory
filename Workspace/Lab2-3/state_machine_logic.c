#include "state_machine_logic.h"
#include "initialize_leds.h"
#include <ti/devices/msp/msp.h>

state_t GetNextState(state_t current_state)
{
    state_t new_state;
    
    // Always advance PWM substate
    new_state.pwm_substate = (current_state.pwm_substate + 1) % 4;
    new_state.substate_counter = current_state.substate_counter + 1;
    
    // Keep current time by default
    new_state.minute = current_state.minute;
    new_state.hour = current_state.hour;
    
    // After 400 substate transitions (1 second), advance time
    if (new_state.substate_counter >= 400) {
        new_state.substate_counter = 0; // Reset counter
        
        new_state.minute = current_state.minute + 1;
        if (new_state.minute > 11) {
            new_state.minute = 0;
            new_state.hour = current_state.hour + 1;
            if (new_state.hour > 11) {
                new_state.hour = 0;
            }
        }
    }
    
    return new_state;
}

int GetStateOutputGPIOA(state_t current_state) {
    int output = led_mask;
    
    // 25% duty cycle: ON only during substate 0
    if (current_state.pwm_substate == 0) {
        output &= ~(0x1 << minute_leds[current_state.minute].pin_number);
        output &= ~(0x1 << hour_leds[current_state.hour].pin_number);
    }
    
    return output;
}