#ifndef random_include
#define random_include

#include <stdint.h>

/* Random number generation */
// -------------------------------------
void srand(uint16_t seed);
uint16_t rand();

// __STATIC_INLINE void update_reg(volatile uint32_t *reg, uint32_t val, uint32_t mask);
// uint32_t GenerateRandomNumber();

#endif // random_include