#include "../game/ov002_effect_steps.h"

extern int Ov002_CountActiveCards(int id);
extern int Ov002_LacksPlayerEffect1A1B(int bit0);

int Ov002_CanActivateSetSelfFaceDown(Ov002Effect *effect) {
    if (Ov002_CountActiveCards(LIGHT_OF_INTERVENTION) != 0) {
        return 0;
    }
    if (Ov002_LacksPlayerEffect1A1B(effect->player) == 0) {
        return 0;
    }
    return Ov002_SlotHasEffect(effect->player, effect->slot, EFFECT_KEY_SET_SELF) == 0 ? 1 : 0;
}
