#include "../game/ov002_list.h"

extern int Ov002_InitDuel(void);

/* Initialise a kind 1 duel with the time limit set to turn zero. */
int func_ov002_021ae978(void) {
    Ov002_InitDuel();
    DUEL.timeUpTurn = 0;
    DUEL.duelKind = 1;
    return 1;
}
