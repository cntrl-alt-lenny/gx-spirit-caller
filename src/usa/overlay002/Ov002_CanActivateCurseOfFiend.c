#include "../game/ov002_effect_steps.h"

extern int Ov002_FindInHand(u32 player, u32 copy);
extern int Ov002_CountMonsters(int player);

/* Only in the player's own Standby Phase, for no event after EVENT_END_PHASE, not from the hand,
 * and with a monster on either side. */
int Ov002_CanActivateCurseOfFiend(Ov002Effect *effect) {
    if (TURN.phase != STANDBY_PHASE) {
        return 0;
    }
    if (TURN.turnPlayer != effect->player) {
        return 0;
    }
    if (effect->event > EVENT_END_PHASE) {
        return 0;
    }
    if (Ov002_FindInHand(effect->player, effect->copy) >= 0) {
        return 0;
    }
    if (Ov002_CountMonsters(effect->player) > 0) {
        return 1;
    }
    return Ov002_CountMonsters(1 - effect->player) > 0 ? 1 : 0;
}
