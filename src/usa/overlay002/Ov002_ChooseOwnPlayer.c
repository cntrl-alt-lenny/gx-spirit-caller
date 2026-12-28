#include "../game/ov002_effect_steps.h"

int Ov002_ChooseOwnPlayer(Ov002Effect *effect) {
    Ov002_AppendEffectChoice(effect, effect->player);
    return 1;
}
