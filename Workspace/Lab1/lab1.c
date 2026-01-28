/*
 * This template file implements a simple GPIO output manipulation using
 * a state machine in an infinite loop.
 */

#include <ti/devices/msp/msp.h>
#include "delay.h"
#include "initialize_leds.h"
#include "state_machine_logic.h"

// This results in approximately 1 second of delay assuming 32 MHz CPU_CLK
#define DELAY (16000000*2)

// The 24 LED pins OR'ed together
#define LED_PINS ((1 << 26) | (1 << 25) | (1 << 24) | (1 << 23) | (1 << 22) | (1 << 21) | (1 << 18) | (1 << 17) | (1 << 16) | (1 << 15) | (1 << 14) | (1 << 13) | (1 << 12) | (1 << 11) | (1 << 10) | (1 << 9) | (1 << 8) | (1 << 7) | (1 << 6) | (1 << 5) | (1 << 28) | (1 << 1) | (1 << 0) | (1 << 27))


int main(void) {
    InitializeGPIO();

    // Initialize state indices
    int mIdx = 0; // Minute Index
    int hIdx = 0; // Hour Index

    while (1) {
        // Get new state output bits
        int output = GetStateOutputGPIOA(mIdx, hIdx);
        
        // Write to the port using SET and CLR registers to avoid overwriting other pins        
        GPIOA->DOUTSET31_0 = LED_PINS; // Turn off the previous LEDs using SET register
        GPIOA->DOUTCLR31_0 = output; // Turn on the new LEDs using the CLR register since LED is Active LOW

        // Delay changing states for 1 second
        delay_cycles(DELAY); 
        
        // Update the Minute index and Hour index according to MinuteFSM and HourFSM
        hIdx = GetNextStateHour(mIdx, hIdx);
        mIdx = GetNextStateMin(mIdx);
    }
}



/*
 * Copyright (c) 2026, Caleb Kemere
 * Derived from example code which is
 *
 * Copyright (c) 2023, Texas Instruments Incorporated
 * All rights reserved.
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions
 * are met:
 *
 * *  Redistributions of source code must retain the above copyright
 *    notice, this list of conditions and the following disclaimer.
 *
 * *  Redistributions in binary form must reproduce the above copyright
 *    notice, this list of conditions and the following disclaimer in the
 *    documentation and/or other materials provided with the distribution.
 *
 * *  Neither the name of Texas Instruments Incorporated nor the names of
 *    its contributors may be used to endorse or promote products derived
 *    from this software without specific prior written permission.
 *
 * THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS"
 * AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO,
 * THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR
 * PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT OWNER OR
 * CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL,
 * EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO,
 * PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR PROFITS;
 * OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY,
 * WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR
 * OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE,
 * EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
 */
