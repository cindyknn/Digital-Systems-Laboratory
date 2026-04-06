#include "music.h"
#include "colors.h"


// // Define the melody as a const array 
// const animation_note_t animation[] = {
//     {.note = {G5_LOAD, true},  .leds = &leds_on, .duration = 4},
//     {.note = {G5_LOAD, true},  .leds = &leds_on, .duration = 8},
//     {.note = {G5_LOAD, true},  .leds = &leds_on, .duration = 16},
//     {.note = {G5_LOAD, false}, .leds = &leds_off, .duration = 16},
// };

// const int animation_length = sizeof(animation) / sizeof(animation_note_t);

// MY EDITS
int pnotes[26] = {E6, D6, C6, D6, E6, E6, E6, D6, D6, D6, E6, E6, E6, E6, D6, C6, D6, E6, E6, E6, C6, D6, D6, E6, D6, C6};
int ptimes[26] = {qtr, qtr, qtr, qtr, qtr, qtr, half, qtr, qtr, half, qtr, qtr, half, qtr, qtr, qtr, qtr, qtr, qtr, qtr, qtr, qtr, qtr, qtr, qtr, whole};

int wnotes[4] = {C6, D6, E6, G6};
int lnotes[4] = {E6, D6, C6, G5};
int wltimes[4] = {qtr, qtr, qtr, half};
