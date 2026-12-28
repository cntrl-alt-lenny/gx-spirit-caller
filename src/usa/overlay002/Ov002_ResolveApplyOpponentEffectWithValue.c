#include "../game/ov002_effect_steps.h"

extern void Ov002_AddPlayerEffect(int player, int effectKey, int kindAndParameter, int value);

int Ov002_ResolveApplyOpponentEffectWithValue(Ov002Effect *effect) {
    Ov002_AddPlayerEffect(1 - effect->player, effect->id, 1, effect->targets[2]);
    return 0;
}
