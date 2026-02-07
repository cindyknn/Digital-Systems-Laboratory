#include "state_machine_logic.h"
#include <ti/devices/msp/msp.h>
#include <initialize_leds.h>


#define MY_BITS ( (1) | (1<<26) | (1<<24) | (1<<22) | (1<<18) | (1<<16) | (1<<14) | (1<<12) | (1<<10) | (1<<8) | (1<<6) | (1<<28) | (1<<27) | (1<<25) | (1<<23) | (1<<21) | (1<<17) | (1<<15) | (1<<13) | (1<<11) | (1<<9) | (1<<7) | (1<<5) | (1<<1) )

#define MY_HOURS (0x00000001 | 0x04000000 | 0x01000000 | 0x00400000 | 0x00040000 | 0x00010000 | 0x00004000 | 0x00001000 | 0x00000400 | 0x00000100 | 0x00000040 | 0x10000000 )

#define MY_MINS ( 0x08000000 | 0x02000000 | 0x00800000 | 0x00200000 | 0x00020000 | 0x00008000 | 0x00002000 | 0x00000800 | 0x00000200 | 0x00000080 | 0x00000020 | 0x00000002 )

#define HOUR12 = (1)
#define HOUR1 = (1<<26)
#define HOUR2 = (1<<24)
#define HOUR3 = (1<<22)
#define HOUR4 = (1<<18)
#define HOUR5 = (1<<16)
#define HOUR6 = (1<<14)
#define HOUR7 = (1<<12)
#define HOUR8 = (1<<10)
#define HOUR9 = (1<<8)
#define HOUR10 = (1<<6)
#define HOUR11 = (1<<28)
#define MIN12 = (1<<27)
#define MIN1 = (1<<25)
#define MIN2 = (1<<23)
#define MIN3 = (1<<21)
#define MIN4 = (1<<17)
#define MIN5 = (1<<15)
#define MIN6 = (1<<13)
#define MIN7 = (1<<11)
#define MIN8 = (1<<9)
#define MIN9 = (1<<7)
#define MIN10 = (1<<5)
#define MIN11 = (1<<1)


int GetNextState(int current_state)
{
    //Separate Hours and Minutes
    //int temp_hours = MY_HOURS & current_state;
    //int temp_mins = MY_MINS & current_state;

    //if (current_state == OFF) {
    //    return 0x00000001; // If the LED is off -> on
    //}
    int current_hour = MY_HOURS & current_state;
    int current_min = MY_MINS & current_state;
    
    switch (current_min) {
        case 0x00000000:
            return 0x08000001;
            break;
        case 0x08000000:
            return 0x02000000 | current_hour;
            break;
        case 0x02000000:
            return 0x00800000 | current_hour;
            break;
        case 0x00800000:
            return 0x00200000 | current_hour;
            break;
        case 0x00200000:
            return 0x00020000 | current_hour;
            break;
        case 0x00020000:
            return 0x00008000 | current_hour;
            break;
        case 0x00008000:
            return 0x00002000 | current_hour;
            break;
        case 0x00002000:
            return 0x00000800 | current_hour;
            break;
        case 0x00000800:
            return 0x00000200 | current_hour;
            break;
        case 0x00000200:
            return 0x00000080 | current_hour;
            break;
        case 0x00000080:
            return 0x00000020 | current_hour;
            break;
        case 0x00000020:
            return 0x00000002 | current_hour;
            break;
        case 0x00000002:
            
            
            //Run switch statement to change hours
            switch (current_hour) {
                case 0x00000001:
                    return 0x04000000 | 0x08000000;
                    break;
                case 0x04000000:
                    return 0x01000000 | 0x08000000;
                    break;
                case 0x01000000:
                    return 0x00400000 | 0x08000000;
                    break;
                case 0x00400000:
                    return 0x00040000 | 0x08000000;
                    break;
                case 0x00040000:
                    return 0x00010000 | 0x08000000;
                    break;
                case 0x00010000:
                    return 0x00004000 | 0x08000000;
                    break;
                case 0x00004000:
                    return 0x00001000 | 0x08000000;
                    break;
                case 0x00001000:
                    return 0x00000400 | 0x08000000;
                    break;
                case 0x00000400:
                    return 0x00000100 | 0x08000000;
                    break;
                case 0x00000100:
                    return 0x00000040 | 0x08000000;
                    break;
                case 0x00000040:
                    return 0x10000000 | 0x08000000;
                    break;
                case 0x10000000:
                    return 0x00000001 | 0x08000000;
                    break;}

                    
            return 0x08000000 | current_hour;
            break;
    }
        

    //Run switch to change hours only if minute loops


    /*if (current_state == OFF) {
        return 0x00000001; // If the LED is off -> on
    }
    else {
        if (current_state == ON1)
            return ON2;
        else
            return OFF; // If the LED is on -> off
    }*/
}

int GetStateOutputGPIOA(int current_state) {
    //Return the state as is - the state will be the binary string for the output
    return current_state;
    //if ((current_state == ON1) || (current_state == ON2)) {
    //    return 0x00000000;
    //}
    //else {
    //    return 0x00000001;
    //}
}

int GetStateOutputGPIOB(int current_state) {
    return 0;
};
