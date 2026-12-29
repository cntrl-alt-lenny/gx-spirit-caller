#include "../game/ov002_effect_steps.h"
#include "../game/ov002_choose_targets.h"

int Ov002_ChooseOpponent(Ov002Effect *effect) {
    Ov002_AppendEffectChoice(effect, 1 - effect->player);
    return 1;
}
