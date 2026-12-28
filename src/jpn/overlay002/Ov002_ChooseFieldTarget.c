#include "../game/ov002_effect_steps.h"

extern int Ov002_AiChooseEffectTarget(Ov002Effect *effect, Ov002Effect *previous, int policy);
extern int Ov002_ChoosePlayerFieldTarget(Ov002Effect *self, Ov002Effect *previous);

int Ov002_ChooseFieldTarget(Ov002Effect *effect, Ov002Effect *previous) {
    if (PLAYER_TYPE[effect->player ^ effect->swapPlayer] == COMPUTER_PLAYER) {
        return Ov002_AiChooseEffectTarget(effect, previous, effect->id);
    }
    return Ov002_ChoosePlayerFieldTarget(effect, previous);
}
