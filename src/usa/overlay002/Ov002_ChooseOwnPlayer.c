#include "../game/ov002_effect_steps.h"

extern void Ov002_AppendEffectChoice(Ov002Effect *self, unsigned int val);

int Ov002_ChooseOwnPlayer(Ov002Effect *effect) {
    Ov002_AppendEffectChoice(effect, effect->player);
    return 1;
}
