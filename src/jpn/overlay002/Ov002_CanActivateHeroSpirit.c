#include "../game/ov002_effect_steps.h"

int Ov002_CanActivateHeroSpirit(Ov002Effect *effect) {
    if (TURN.phase != BATTLE_PHASE) {
        return 0;
    }
    return Ov002_SlotHasEffect(effect->player, PLAYER_EFFECTS, effect->id) != 0;
}
