#ifndef state_machine_logic_include
#define state_machine_logic_include

#include <stdint.h>


// Note freqs: E6 =1318Hz, D6 =1174, C6 =1046, G6 =1567, G5 =784
// Freq = 8000000/period
#define E6 6070
#define D6 6814
#define C6 7648
#define G6 5105
#define G5 10204

// Note durations
#define qtr 1120 // 700ms
#define half 2240 // 1400ms
#define whole 4480 // 2800ms

// Array for notes and durations of Mary Had A Little Lamb
extern int notes[26];
extern int times[26];
extern uint16_t led1[];
extern uint16_t led2[];
extern uint16_t led3[];
extern uint16_t led4[];
extern uint16_t led_C[];
extern uint16_t led_D[];
extern uint16_t led_E[];
extern uint16_t offTxPacket[];
extern int message_len;

// 3 button states
typedef enum {
    BUTTON_IDLE = 0,
    BUTTON_BOUNCING,
    BUTTON_SHORT_PRESS,
} button_state_t;

// 2 operating modes: Play music vs. Press buttons
typedef enum {
    MUSIC,
    BUTTONS,
} mode_t;

typedef struct {
    button_state_t button_state;
    int button_time;
} button_t;

// heirarchical state variable
typedef struct {
    mode_t mode;
    int note_index;
    int note_time;
    int note_play;
    int tick_counter;
    button_t sw1;
    button_t sw2;
    button_t sw3;
    button_t sw4;
} state_t;


state_t GetNextState(state_t current_state, uint32_t input);

void GetStateOutput(state_t current_state);


#endif /* state_machine_logic_include */
