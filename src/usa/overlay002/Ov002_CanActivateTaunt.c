#include "../game/ov002_chain.h"
#include "../game/ov002_turn.h"

/* In the first Main Phase of the other player's turn. */
int Ov002_CanActivateTaunt(Ov002Effect *effect) {
    if (TURN.turnPlayer != 1 - effect->player) {
        return 0;
    }
    return TURN.phase == MAIN_PHASE_1;
}
