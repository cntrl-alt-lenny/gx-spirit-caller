#include "../game/ov002_effect_steps.h"
#include "../game/ov002_activation_summon.h"
#include "../game/ov002_summon_rules.h"

int Ov002_CanActivateSelfTributeOrMarkedRecovery(Ov002Effect *effect, Ov002Effect *context) {
    if (effect->category != OFF_FIELD_TRIGGER) {
        if (Ov002_CanTribute(effect->player ^ effect->swapPlayer, effect->player,
                effect->slot) == 0) {
            return 0;
        }
    } else {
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
    }
    return 1;
}
