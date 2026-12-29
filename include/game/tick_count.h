#ifndef GAME_TICK_COUNT_H_
#define GAME_TICK_COUNT_H_

/* Shared between the timer interrupt and normal code. */
extern volatile unsigned long long gOsTickOverflows;

extern unsigned int gOsTickResetPending;

extern unsigned short gOSi_IsTickInitialised;

#endif
