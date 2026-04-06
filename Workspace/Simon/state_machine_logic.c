#include "state_machine_logic.h"
#include "delay.h"
#include "buttons.h"
#include "timing.h"
#include "buzzer.h"
#include "leds.h"
#include "music.h"
#include "colors.h"
#include "random.h"
#include <ti/devices/msp/msp.h>
#include <stdio.h>


// int pnotes[26] = {E6, D6, C6, D6, E6, E6, E6, D6, D6, D6, E6, E6, E6, E6, D6, C6, D6, E6, E6, E6, C6, D6, D6, E6, D6, C6};
// int ptimes[26] = {qtr, qtr, qtr, qtr, qtr, qtr, half, qtr, qtr, half, qtr, qtr, half, qtr, qtr, qtr, qtr, qtr, qtr, qtr, qtr, qtr, qtr, qtr, qtr, whole};

// int wnotes[4] = {C6, D6, E6, G6};
// int lnotes[4] = {E6, D6, C6, G5};
// int wltimes[4] = {qtr, qtr, qtr, half};

// uint16_t led1[] = {0x0, 0x0, 0xE5F0, 0x1010, 0xE000, 0x0000, 0xE000, 0x0000, 0xE000, 0x0000, 0xFFFF, 0xFFFF};
// uint16_t led2[] = {0x0, 0x0, 0xE000, 0x0000, 0xE510, 0x10F0, 0xE000, 0x0000, 0xE000, 0x0000, 0xFFFF, 0xFFFF};
// uint16_t led3[] = {0x0, 0x0, 0xE000, 0x0000, 0xE000, 0x0000, 0xE510, 0xF010, 0xE000, 0x0000, 0xFFFF, 0xFFFF};
// uint16_t led4[] = {0x0, 0x0, 0xE000, 0x0000, 0xE000, 0x0000, 0xE000, 0x0000, 0xE510, 0x0010, 0xFFFF, 0xFFFF};
// uint16_t led_C[] = {0x0, 0x0, 0xE510, 0x10F0, 0xE510, 0xF010, 0xE510, 0x0010, 0xE5F0, 0x1010, 0xFFFF, 0xFFFF};
// uint16_t led_D[] = {0x0, 0x0, 0xE510, 0xF010, 0xE510, 0x0010, 0xE5F0, 0x1010, 0xE510, 0x10F0, 0xFFFF, 0xFFFF};
// uint16_t led_E[] = {0x0, 0x0, 0xE510, 0x0010, 0xE5F0, 0x1010, 0xE510, 0x10F0, 0xE510, 0xF010, 0xFFFF, 0xFFFF};
// uint16_t led_win[] = {0x0, 0x0, 0xE510, 0xF010, 0xE510, 0xF010, 0xE510, 0xF010, 0xE510, 0xF010, 0xFFFF, 0xFFFF};    // All Green
// uint16_t led_lose[] = {0x0, 0x0, 0xE510, 0x10F0, 0xE510, 0x10F0, 0xE510, 0x10F0, 0xE510, 0x10F0, 0xFFFF, 0xFFFF};   // All Red
// uint16_t led_seq[] = {0x0, 0x0, 0xE5F0, 0x1010, 0xE5F0, 0x1010, 0xE5F0, 0x1010, 0xE5F0, 0x1010, 0xFFFF, 0xFFFF};   // All Blue
// uint16_t offTxPacket[] = {0x0, 0x0, 0xE000, 0x0000, 0xE000, 0x0000, 0xE000, 0x0000, 0xE000, 0x0000, 0xFFFF, 0xFFFF};
// int message_len = sizeof(led1) / sizeof(led1[0]);

int sequence_len = 5 + 1; // Always add 1 to the desired sequence length because of indexing


state_t GetNextState(state_t current_state, uint32_t input)
{
    state_t new_state = current_state;
    new_state.tick_counter = new_state.tick_counter + 1;

    // Button edge detection
    int button_just_pressed = 0; // =1 for exactly one tick when pushed
    int no_buttons_pressed = 1;

    // SW1
    if ((input & SW1) == 0) {
        new_state.sw[0].button_time++;
        if (new_state.sw[0].button_time == 8) button_just_pressed = 1;
        no_buttons_pressed = 0;
    } else {
        new_state.sw[0].button_time = 0;
        new_state.sw[0].button_state = BUTTON_IDLE;
    }
    // SW2
    if ((input & SW2) == 0) {
        new_state.sw[1].button_time++;
        if (new_state.sw[1].button_time == 8) button_just_pressed = 1;
        no_buttons_pressed = 0;
    } else {
        new_state.sw[1].button_time = 0;
        new_state.sw[1].button_state = BUTTON_IDLE;
    }
    // SW3
    if ((input & SW3) == 0) {
        new_state.sw[2].button_time++;
        if (new_state.sw[2].button_time == 8) button_just_pressed = 1;
        no_buttons_pressed = 0;
    } else {
        new_state.sw[2].button_time = 0;
        new_state.sw[2].button_state = BUTTON_IDLE;
    }
    // SW4
    if ((input & SW4) == 0) {
        new_state.sw[3].button_time++;
        if (new_state.sw[3].button_time == 8) button_just_pressed = 1;
        no_buttons_pressed = 0;
    } else {
        new_state.sw[3].button_time = 0;
        new_state.sw[3].button_state = BUTTON_IDLE;
    }

    switch (current_state.mode) { 
        case MUSIC:
            // Transition back to SEQUENCE mode if any button is pressed
            if (button_just_pressed) {
                new_state.mode = SEQUENCE;
                new_state.note_index = 0;
                new_state.note_time = 0;
                new_state.note_play = 1;
                
                // Generate seed
                uint16_t seed = (uint16_t) (new_state.tick_counter & 0xFFFF);
                if (seed == 0) seed = 0xABCD;
                new_state.game.seed = seed;
                
                new_state.game.timeout_counter = 0;
                new_state.game.curr_seq = 1;
                new_state.game.curr_index = -1;
                
            } else {
                
                new_state.note_time = new_state.note_time + 1;

                if (new_state.note_time >= ptimes[new_state.note_index]) {
                    // Update note index
                    new_state.note_index = (current_state.note_index + 1) % 26;
                    new_state.note_time = 0;
                    new_state.note_play = 1;
                }
                else if (new_state.note_time >= ptimes[new_state.note_index] - 200) {
                    new_state.note_play = 0;
                }
                
            }
            break;
        
        case WIN:                
            // Transition back to MUSIC mode if any button is pressed
            if (button_just_pressed) {
                new_state.mode = MUSIC;
                new_state.note_index = 0;
                new_state.note_time = 0;
                new_state.note_play = 1;                
            } else {
                
                new_state.note_time = new_state.note_time + 1;

                if (new_state.note_time >= wltimes[new_state.note_index]) {
                    // Update note index
                    new_state.note_index = (current_state.note_index + 1) % 4;
                    new_state.note_time = 0;
                    new_state.note_play = 1;
                }
                else if (new_state.note_time >= wltimes[new_state.note_index] - 200) {
                    new_state.note_play = 0;
                }
                
            }
            break;
        
        case LOSE:
            // Transition back to MUSIC mode if any button is pressed
            if (button_just_pressed) {
                new_state.mode = MUSIC;
                new_state.note_index = 0;
                new_state.note_time = 0;
                new_state.note_play = 1;
            } else {
                
                new_state.note_time = new_state.note_time + 1;

                if (new_state.note_time >= wltimes[new_state.note_index]) {
                    // Update note index
                    new_state.note_index = (current_state.note_index + 1) % 4;
                    new_state.note_time = 0;
                    new_state.note_play = 1;
                }
                else if (new_state.note_time >= wltimes[new_state.note_index] - 200) {
                    new_state.note_play = 0;
                }
                
            }
            break;

        case SEQUENCE:                     
            // Transition to BUTTONS mode after displaying the current sequence
            if (new_state.game.curr_index > new_state.game.curr_seq) {
                new_state.mode = BUTTONS;
                new_state.note_index = 0;
                new_state.note_time = 0;
                new_state.note_play = 1;                
                new_state.game.timeout_counter = 0;
                new_state.game.curr_index = 0;
                
            } else {
                new_state.note_time = new_state.note_time + 1;

                if (new_state.note_time >= half) { 
                    // Update note index
                    new_state.game.curr_index++;
                    new_state.note_time = 0;
                    new_state.note_play = 1;
                }
                else if (new_state.note_time >= half - 200) {
                    new_state.note_play = 0;                        
                }
                
            }
            break;
        
        case BUTTONS:
            
            int wrong = 0;
            srand(current_state.game.seed);
            uint16_t random_val = 0; 
            
            for (int i = 0; i <= new_state.game.curr_index; i++) {
                random_val = rand();
            } 
            

            // SW1
            if ((input & SW1) == 0) {
                new_state.sw[0].button_time++;
                
                // 1. State logic: Keep state as PRESS as long as it is held
                if (new_state.sw[0].button_time >= 8) {
                    new_state.sw[0].button_state = BUTTON_SHORT_PRESS;
                } else if (new_state.sw[0].button_time > 0) {
                    new_state.sw[0].button_state = BUTTON_BOUNCING;
                }
                
                // 2. Game logic: Only advance the game exactly once
                if (new_state.sw[0].button_time == 8) {    
                    if (random_val == 0) {
                        new_state.game.curr_index++;
                        new_state.game.timeout_counter = 0;
                    } else {
                        wrong = 1;
                    }
                }
            } 
            // SW2
            else if ((input & SW2) == 0) {
                new_state.sw[1].button_time++;
                
                if (new_state.sw[1].button_time >= 8) {
                    new_state.sw[1].button_state = BUTTON_SHORT_PRESS;
                } else if (new_state.sw[1].button_time > 0) {
                    new_state.sw[1].button_state = BUTTON_BOUNCING;
                }
                
                if (new_state.sw[1].button_time == 8) {    
                    if (random_val == 1) {
                        new_state.game.curr_index++;
                        new_state.game.timeout_counter = 0;
                    } else {
                        wrong = 1;
                    }
                }
            }
            // SW3
            else if ((input & SW3) == 0) {
                new_state.sw[2].button_time++;
                
                if (new_state.sw[2].button_time >= 8) {
                    new_state.sw[2].button_state = BUTTON_SHORT_PRESS;
                } else if (new_state.sw[2].button_time > 0) {
                    new_state.sw[2].button_state = BUTTON_BOUNCING;
                }
                
                if (new_state.sw[2].button_time == 8) {    
                    if (random_val == 2) {
                        new_state.game.curr_index++;
                        new_state.game.timeout_counter = 0;
                    } else {
                        wrong = 1;
                    }
                }
            }
            // SW4
            else if ((input & SW4) == 0) {
                new_state.sw[3].button_time++;
                
                if (new_state.sw[3].button_time >= 8) {
                    new_state.sw[3].button_state = BUTTON_SHORT_PRESS;
                } else if (new_state.sw[3].button_time > 0) {
                    new_state.sw[3].button_state = BUTTON_BOUNCING;
                }
                
                if (new_state.sw[3].button_time == 8) {    
                    if (random_val == 3) {
                        new_state.game.curr_index++;
                        new_state.game.timeout_counter = 0;
                    } else {
                        wrong = 1;
                    }
                }
            }

            // Increment timeout only if no buttons are being pushed
            if (no_buttons_pressed) {
                new_state.game.timeout_counter++;
            }
            
            // Define mode change conditions
            int round_fin = (new_state.game.curr_index == new_state.game.curr_seq) ? 1 : 0;
            int game_fin = ((new_state.game.curr_seq + 1) == sequence_len) ? 1 : 0;
            int timeout = (new_state.game.timeout_counter > 4800) ? 1 : 0;     // 1600 * 2s timeout = 3200, + 1s buffer = 4800 ticks

            // 1. Handle timeouts or wrong presses immediately by transitioning to LOSE mode
            if (timeout || wrong) {
                new_state.mode = LOSE;
                new_state.game.curr_seq = 1; // Reset for next game
            } 
            // 2. Handle round/game completion only if button has been released
            else if (round_fin && no_buttons_pressed) {
                if (game_fin) {
                    new_state.mode = WIN;
                    new_state.game.curr_seq = 1;
                } else {
                    new_state.mode = SEQUENCE;
                    new_state.game.curr_seq++;
                }
            }

            // 3. Reset variables if transitioning out of BUTTONS mode
            if (new_state.mode != BUTTONS) {
                new_state.note_index = 0;
                new_state.note_time = 0;
                new_state.note_play = 1;
                new_state.game.timeout_counter = 0;
                new_state.game.curr_index = -1; 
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
                    SetBuzzerPeriod(pnotes[current_state.note_index]);
                    
                    switch (pnotes[current_state.note_index]) {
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
            
            case WIN:                
                // Play the 4-note "Game Over - Win" animation
                if (current_state.note_play == 1) {
                    EnableBuzzer();
                    SetBuzzerPeriod(wnotes[current_state.note_index]);
                                        
                    switch (wnotes[current_state.note_index]) {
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
                        case G6:
                            while (!SendSPIMessage(led_win, message_len)) 
                            {
                                // Block until previous message is complete                
                            }
                            printf("G6\n");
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
            
            case LOSE:
                // Play the 4-note "Game Over - Loss" animation
                if (current_state.note_play == 1) {
                    EnableBuzzer();
                    SetBuzzerPeriod(lnotes[current_state.note_index]);
                    
                    switch (lnotes[current_state.note_index]) {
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
                        case G5:
                            while (!SendSPIMessage(led_lose, message_len)) 
                            {
                                // Block until previous message is complete                
                            }
                            printf("G5\n");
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

            case SEQUENCE:            
                // Flash all LEDs blue to signal the start and end of displaying the sequence
                if (current_state.game.curr_index == -1 || current_state.game.curr_index == current_state.game.curr_seq) {
                    if (current_state.note_play == 1) {
                        DisableBuzzer();
                        while (!SendSPIMessage(led_seq, message_len)) 
                        {
                            // Block until previous message is complete                
                        }
                        printf("seq\n");    
                    } else {
                        PerformButton(4);
                    }
                    
                } else {                    
                    srand(current_state.game.seed);
                    uint16_t random_val = 0; 
                    // Generating random number at curr_index
                    for (int i = 0; i <= current_state.game.curr_index; i++) {
                        random_val = rand();
                    }                    

                    if (current_state.note_play == 1) {
                        PerformButton(random_val);  
                    } else {
                        PerformButton(4);
                    }
                    
                }               
                
                break;
            
            case BUTTONS:
                // If short press, enable PWM and set period/duty cycle
                if (current_state.sw[0].button_state == BUTTON_SHORT_PRESS) {
                    PerformButton(0);
                } else if (current_state.sw[1].button_state == BUTTON_SHORT_PRESS) {
                    PerformButton(1);
                } else if (current_state.sw[2].button_state == BUTTON_SHORT_PRESS) {
                    PerformButton(2);
                } else if (current_state.sw[3].button_state == BUTTON_SHORT_PRESS) {
                    PerformButton(3);
                } else {
                    PerformButton(4);                  
                }
                break;
            
            default:
                break;
        }
    }
}

// Helper method for turning on LED and Buzzer note corresponding to each of 4 buttons
void PerformButton(uint16_t sw) {    
    // Enable PWM and set period/duty cycle
    if (sw == 0) {
        EnableBuzzer();
        SetBuzzerPeriod(G5);
        while (!SendSPIMessage(led1, message_len)) 
        {
            // Block until previous message is complete                
        }
        printf("G5\n");  
    } else if (sw == 1) {
        EnableBuzzer();
        SetBuzzerPeriod(C6);
        while (!SendSPIMessage(led2, message_len)) 
        {
            // Block until previous message is complete                
        }
        printf("C6\n");  
    } else if (sw == 2) {
        EnableBuzzer();
        SetBuzzerPeriod(E6);
        while (!SendSPIMessage(led3, message_len)) 
        {
            // Block until previous message is complete                
        }
        printf("E6\n");  
    } else if (sw == 3) {
        EnableBuzzer();
        SetBuzzerPeriod(G6);
        while (!SendSPIMessage(led4, message_len)) 
        {
            // Block until previous message is complete                
        }
        printf("G6\n");  
    } else {
        DisableBuzzer();
        while (!SendSPIMessage(offTxPacket, message_len)) 
        {
            // Block until previous message is complete                
        }
        printf("off\n");                      
    }
}
