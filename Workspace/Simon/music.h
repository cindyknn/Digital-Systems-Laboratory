#ifndef music_include
#define music_include

#include "state_machine_logic.h"

// // #define G5  783.99

// #define MCLK_FREQUENCY 8000000.0  // Use .0 to ensure floating point math

// // Helper macro for Load Value calculation
// // We subtract 1 from the final value because we are always counting from 0!
// // We add 0.5 to ensure rounding rather than truncation in the divide.
// #define CALC_LOAD(freq) ((uint16_t)((MCLK_FREQUENCY / (freq)) + 0.5) - 1)

// #define G5_LOAD    CALC_LOAD(G5)


// MY EDITS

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
extern int pnotes[26];
extern int ptimes[26];
extern int wnotes[4];
extern int lnotes[4];
extern int wltimes[4];

#endif /* music_include */

// /*
//  *
//  * Copyright (c) 2026, Caleb Kemere
//  * All rights reserved, see LICENSE.md
//  *
//  */