#ifndef GAME_CPS_RANDOM_H_
#define GAME_CPS_RANDOM_H_

/* A random number is the high word of state = multiplier * state + increment. */
typedef struct CpsRandom {
    unsigned long long state;
    unsigned long long multiplier;
    unsigned long long increment;
} CpsRandom;

extern CpsRandom gCpsRandom;

#endif /* GAME_CPS_RANDOM_H_ */
