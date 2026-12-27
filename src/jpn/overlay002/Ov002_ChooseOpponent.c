#include "../game/ov002_effect_steps.h"

extern void Ov002_AppendEffectChoice(Ov002Effect *self, u16 val);

int Ov002_ChooseOpponent(Ov002Effect *effect) {
    Ov002_AppendEffectChoice(effect, 1 - effect->player);
    return 1;
}
