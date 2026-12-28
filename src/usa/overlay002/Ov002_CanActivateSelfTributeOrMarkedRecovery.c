#include "../game/ov002_effect_steps.h"

extern int Ov002_CanTribute(int tributingPlayer, int player, int slot);

int Ov002_CanActivateSelfTributeOrMarkedRecovery(Ov002Effect *effect, Ov002Effect *context) {
    if (effect->category != OFF_FIELD_TRIGGER) {
        if (Ov002_CanTribute(effect->player ^ effect->swapPlayer, effect->player,
                effect->slot) != 0) {
            goto one;
        }
        return 0;
    }
    if (context != 0) {
        return 0;
    }
    if (TURN.turnPlayer != effect->player) {
        return 0;
    }
    if (TURN.flags & 1) {
        return 0;
    }
    if (Ov002_SlotHasEffect(effect->player, PLAYER_EFFECTS, effect->id) == 0) {
        return 0;
    }
    if (Ov002_CountListableCards(effect->player, effect->id, 0) == 0) {
        return 0;
    }
    goto one;
one:
    return 1;
}
