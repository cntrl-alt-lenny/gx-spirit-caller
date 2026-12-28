#include "../game/ov002_chain.h"
#include "../game/ov002_turn.h"

/* In the player's own turn, up to the Battle Phase. */
int Ov002_CanActivateMeteorain(Ov002Effect *effect) {
    if (TURN.turnPlayer != effect->player) {
        return 0;
    }
    return (u32)TURN.phase <= BATTLE_PHASE;
}
