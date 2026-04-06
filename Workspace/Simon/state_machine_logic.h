#ifndef state_machine_logic_include
#define state_machine_logic_include

#include <stdint.h>
#include <stdbool.h>
#include "leds.h" // For LED state type

// // Note freqs: E6 =1318Hz, D6 =1174, C6 =1046, G6 =1567, G5 =784
// // Freq = 8000000/period
// #define E6 6070
// #define D6 6814
// #define C6 7648
// #define G6 5105
// #define G5 10204

// // Note durations
// #define qtr 1120 // 700ms
// #define half 2240 // 1400ms
// #define whole 4480 // 2800ms

// // Array for notes and durations of Mary Had A Little Lamb
// extern int pnotes[26];
// extern int ptimes[26];
// extern int wnotes[4];
// extern int lnotes[4];
// extern int wltimes[4];
// extern uint16_t led1[];
// extern uint16_t led2[];
// extern uint16_t led3[];
// extern uint16_t led4[];
// extern uint16_t led_C[];
// extern uint16_t led_D[];
// extern uint16_t led_E[];
// extern uint16_t led_win[];
// extern uint16_t led_lose[];
// extern uint16_t led_seq[];
// extern uint16_t offTxPacket[];
// extern int message_len;

extern int sequence_len;

// 3 button states
typedef enum {
    BUTTON_IDLE = 0,
    BUTTON_BOUNCING,
    BUTTON_SHORT_PRESS,
} button_state_t;

// Operating modes: Play music, Win, Lose, Play sequence, Press buttons
typedef enum {
    MUSIC = 0,
    WIN,
    LOSE,
    SEQUENCE,
    BUTTONS,
} mode_t;

typedef struct {
    button_state_t button_state;
    int button_time;
} button_t;

typedef struct {
    uint16_t seed;        // Seed for random number generator
    int timeout_counter;  // Record time since previous button was depressed, timeout_counter > 2s => FAIL
    int curr_seq;         // Length of current sequence iteration, should increment by 1 each round from 0 to sequence length
    int curr_index;       // Current index in sequence iteration from 0 to curr_seq, used in Sequence mode
} game_t;

// heirarchical state variable
typedef struct {
    mode_t mode;
    int note_index;     // Index of note in music array
    int note_time;      // Timer for how long note has been playing
    int note_play;      // Flag for whether play/stop current note
    int tick_counter;
    game_t game;
    button_t sw[4];
} state_t;


state_t GetNextState(state_t current_state, uint32_t input);

void GetStateOutput(state_t current_state);

void PerformButton(uint16_t sw);

#endif /* state_machine_logic_include */
