/* Ov002_IsLastTurnBattle: returns 1 iff `data_ov002_022cf08c.lastTurnState == 6`. */
#include "../game/ov002_duel.h"

int Ov002_IsLastTurnBattle(void) {
    return data_ov002_022cf08c.lastTurnState == 6;
}
