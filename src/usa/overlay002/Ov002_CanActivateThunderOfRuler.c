#include "../game/ov002_chain.h"
#include "../game/ov002_turn.h"

/* In the Standby Phase of the other player's turn. */
int Ov002_CanActivateThunderOfRuler(Ov002Effect *effect) {
    if (TURN.turnPlayer == effect->player) {
        return 0;
    }
    return TURN.phase == STANDBY_PHASE;
}
