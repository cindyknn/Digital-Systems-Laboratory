/*
 * Copyright (c) 2026, Caleb Kemere
 * All rights reserved, see LICENSE.md
 *
 */

#include <ti/devices/msp/msp.h>
#include "delay.h"
#include "buttons.h"
#include "timing.h"
#include "buzzer.h"
#include "leds.h"
#include "colors.h"
#include "state_machine_logic.h"


int main(void)
{
    InitializeButtonGPIO();
    InitializeBuzzer();
    InitializeLEDInterface();
    InitializeTimerG0();
    
    DisableBuzzer();

    SetTimerG0Delay(20); // 20 ticks at 32 kHz is 0.6 ms
    EnableTimerG0();

    state_t state; // initialize state machine
    state.mode = MUSIC;
    state.note_index = 0;
    state.note_time = 0;
    state.note_play = 1;
    state.tick_counter = 0;
    state.game.seed = 0;
    state.game.timeout_counter = 0;
    state.game.curr_seq = 1;
    state.game.curr_index = -1;
    state.sw[0].button_state = BUTTON_IDLE;
    state.sw[0].button_time = 0;
    state.sw[1].button_state = BUTTON_IDLE;
    state.sw[1].button_time = 0;
    state.sw[2].button_state = BUTTON_IDLE;
    state.sw[2].button_time = 0;
    state.sw[3].button_state = BUTTON_IDLE;
    state.sw[3].button_time = 0;

    while (1) {
        
        if (timer_wakeup) { // Ignore SPI wakeups
            uint32_t input = GPIOA->DIN31_0 & (SW1 + SW2 + SW3 + SW4);
            
            GetStateOutput(state);
            state = GetNextState(state, input);            
        }

        __WFI(); // Go to sleep until timer counts down again.
    }

}

