#ifndef state_machine_logic_include
#define state_machine_logic_include


/* Define states as a tuple */
typedef struct {
    int hour; 
    int minute;
    int pwm_substate; // 0-3 for 25% duty cycle
    int substate_counter; // Tracks substates until 1 second passes
}  state_t;


state_t GetNextState(state_t current_state);
int GetStateOutputGPIOA(state_t current_state);

#endif /* state_machine_logic_include */
