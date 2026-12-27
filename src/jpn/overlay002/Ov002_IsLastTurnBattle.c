#include "../game/ov002_duel.h"

#define LAST_TURN_BATTLE 6

/* Last Turn runs the ordinary battle table only in this state. */
int Ov002_IsLastTurnBattle(void) {
    return data_ov002_022cf08c.lastTurnState == LAST_TURN_BATTLE;
}
