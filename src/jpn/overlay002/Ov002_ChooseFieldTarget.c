#include "../game/ov002_effect_steps.h"
#include "../game/ov002_ai_targets.h"
#include "../game/ov002_choose_targets.h"

int Ov002_ChooseFieldTarget(Ov002Effect *effect, Ov002Effect *previous) {
    if (PLAYER_TYPE[effect->player ^ effect->swapPlayer] == COMPUTER_PLAYER) {
        return Ov002_AiChooseEffectTarget(effect, previous, effect->id);
    }
    return Ov002_ChoosePlayerFieldTarget(effect, previous);
}
