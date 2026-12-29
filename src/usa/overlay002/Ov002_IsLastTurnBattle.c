#include "../game/ov002_duel.h"
#include "../game/ov002_battle.h"

#define LAST_TURN_BATTLE 6

/* Last Turn runs the ordinary battle table only in this state. */
int Ov002_IsLastTurnBattle(void) {
    return gOv002_Duel.lastTurnState == LAST_TURN_BATTLE;
}
