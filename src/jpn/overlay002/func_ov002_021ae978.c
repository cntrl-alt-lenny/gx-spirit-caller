#include "../game/ov002_list.h"

/* Apply time-up rules from the start of the duel. */
int Ov002_InitDuelWithTimeAlreadyUp(void) {
    Ov002_InitDuel();
    DUEL.timeUpTurn = 0;
    DUEL.duelKind = 1;
    return 1;
}
