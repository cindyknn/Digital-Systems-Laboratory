#ifndef state_machine_logic_include
#define state_machine_logic_include


typedef struct {
    int outMask;   // The bitmask for this specific ring position
    int nextIdx;   // Where this ring goes next
} RingState;

// Minute FSM (defined in state_machine_logic.c)
extern RingState MinuteFSM[];

// Hour FSM
extern RingState HourFSM[];


int GetNextStateMin(int mIdx);
int GetNextStateHour(int mIdx, int hIdx);

int GetStateOutputGPIOA(int mIdx, int hIdx);
int GetStateOutputGPIOB(int mIdx, int hIdx);


/* Define states as constants */
#define OFF 0
#define ON1  1
#define ON2  2

#endif /* state_machine_logic_include */
