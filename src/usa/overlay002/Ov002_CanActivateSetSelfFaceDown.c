#include "../game/ov002_effect_steps.h"
#include "../game/ov002_field_counts.h"

int Ov002_CanActivateSetSelfFaceDown(Ov002Effect *effect) {
    if (Ov002_CountActiveCards(LIGHT_OF_INTERVENTION) != 0) {
        return 0;
    }
    if (Ov002_LacksSetBlockingPlayerEffect(effect->player) == 0) {
        return 0;
    }
    return Ov002_SlotHasEffect(effect->player, effect->slot, EFFECT_KEY_SET_SELF) == 0 ? 1 : 0;
}
