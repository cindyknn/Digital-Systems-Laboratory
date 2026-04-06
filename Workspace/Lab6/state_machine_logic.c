#include "state_machine_logic.h"
#include "delay.h"
#include "buttons.h"
#include "timing.h"
#include "buzzer.h"
#include "leds.h"
#include <ti/devices/msp/msp.h>

#include <stdio.h>

int notes[26] = {E6, D6, C6, D6, E6, E6, E6, D6, D6, D6, E6, E6, E6, E6, D6, C6, D6, E6, E6, E6, C6, D6, D6, E6, D6, C6};
int times[26] = {qtr, qtr, qtr, qtr, qtr, qtr, half, qtr, qtr, half, qtr, qtr, half, qtr, qtr, qtr, qtr, qtr, qtr, qtr, qtr, qtr, qtr, qtr, qtr, whole};

uint16_t led1[] = {0x0, 0x0, 0xE5F0, 0x1010, 0xE000, 0x0000, 0xE000, 0x0000, 0xE000, 0x0000, 0xFFFF, 0xFFFF};
uint16_t led2[] = {0x0, 0x0, 0xE000, 0x0000, 0xE510, 0x10F0, 0xE000, 0x0000, 0xE000, 0x0000, 0xFFFF, 0xFFFF};
uint16_t led3[] = {0x0, 0x0, 0xE000, 0x0000, 0xE000, 0x0000, 0xE510, 0xF010, 0xE000, 0x0000, 0xFFFF, 0xFFFF};
uint16_t led4[] = {0x0, 0x0, 0xE000, 0x0000, 0xE000, 0x0000, 0xE000, 0x0000, 0xE510, 0x0010, 0xFFFF, 0xFFFF};
uint16_t led_C[] = {0x0, 0x0, 0xE510, 0x10F0, 0xE510, 0xF010, 0xE510, 0x0010, 0xE5F0, 0x1010, 0xFFFF, 0xFFFF};
uint16_t led_D[] = {0x0, 0x0, 0xE510, 0xF010, 0xE510, 0x0010, 0xE5F0, 0x1010, 0xE510, 0x10F0, 0xFFFF, 0xFFFF};
uint16_t led_E[] = {0x0, 0x0, 0xE510, 0x0010, 0xE5F0, 0x1010, 0xE510, 0x10F0, 0xE510, 0xF010, 0xFFFF, 0xFFFF};
uint16_t offTxPacket[] = {0x0, 0x0, 0xE000, 0x0000, 0xE000, 0x0000, 0xE000, 0x0000, 0xE000, 0x0000, 0xFFFF, 0xFFFF};
int message_len = sizeof(led1) / sizeof(led1[0]);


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
                    EnableBuzzer();
                    SetBuzzerPeriod(notes[current_state.note_index]);
                    
                    switch (notes[current_state.note_index]) {
                        case C6: 
                            while (!SendSPIMessage(led_C, message_len)) 
                            {
                                // Block until previous message is complete                
                            } 
                            printf("C6\n");
                            break;
                        case D6:
                            while (!SendSPIMessage(led_D, message_len)) 
                            {
                                // Block until previous message is complete                
                            } 
                            printf("D6\n");
                            break;
                        case E6:
                            while (!SendSPIMessage(led_E, message_len)) 
                            {
                                // Block until previous message is complete                
                            } 
                            printf("E6\n");
                            break;
                        default:
                            printf("default\n");
                            break;
                    }
 
                } else {
                    DisableBuzzer();
                    while (!SendSPIMessage(offTxPacket, message_len)) 
                    {
                        // Block until previous message is complete                
                    } 
                    printf("off\n");
                }
                break;
            
            case BUTTONS:
                // If short press, enable PWM and set period/duty cycle
                if (current_state.sw1.button_state == BUTTON_SHORT_PRESS) {
                    EnableBuzzer();
                    SetBuzzerPeriod(G5);
                    while (!SendSPIMessage(led1, message_len)) 
                    {
                        // Block until previous message is complete                
                    }
                } else if (current_state.sw2.button_state == BUTTON_SHORT_PRESS) {
                    EnableBuzzer();
                    SetBuzzerPeriod(C6);
                    while (!SendSPIMessage(led2, message_len)) 
                    {
                        // Block until previous message is complete                
                    }
                } else if (current_state.sw3.button_state == BUTTON_SHORT_PRESS) {
                    EnableBuzzer();
                    SetBuzzerPeriod(E6);
                    while (!SendSPIMessage(led3, message_len)) 
                    {
                        // Block until previous message is complete                
                    }
                } else if (current_state.sw4.button_state == BUTTON_SHORT_PRESS) {
                    EnableBuzzer();
                    SetBuzzerPeriod(G6);
                    while (!SendSPIMessage(led4, message_len)) 
                    {
                        // Block until previous message is complete                
                    }
                } else {
                    DisableBuzzer();
                    while (!SendSPIMessage(offTxPacket, message_len)) 
                    {
                        // Block until previous message is complete                
                    }                    
                }
                break;
            
            default:
                break;
        }
    }
}
