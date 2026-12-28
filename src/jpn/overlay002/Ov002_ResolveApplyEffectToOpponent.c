#include "../game/ov002_effect_steps.h"

extern void Ov002_AddPlayerEffect(int player, int effectKey, int kindAndParameter, int value);

int Ov002_ResolveApplyEffectToOpponent(Ov002Effect *effect) {
    Ov002_AddPlayerEffect(1 - effect->player, effect->id, 17, 0);
    return 0;
}
