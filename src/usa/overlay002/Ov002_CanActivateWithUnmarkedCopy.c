#include "../game/ov002_effect_steps.h"

extern int Ov002_SlotHasEffectValue(int side, int slot, int effectId, int value);

int Ov002_CanActivateWithUnmarkedCopy(Ov002Effect *effect) {
    return Ov002_SlotHasEffectValue(effect->player, PLAYER_EFFECTS, effect->id, effect->copy) == 0;
}
