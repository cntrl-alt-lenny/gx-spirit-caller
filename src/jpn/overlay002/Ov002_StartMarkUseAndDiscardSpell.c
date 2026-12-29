#include "../game/ov002_effect_steps.h"
#include "../game/ov002_request.h"
#include "../game/ov002_start_effect.h"

int Ov002_StartMarkUseAndDiscardSpell(Ov002Effect *effect, Ov002Effect *previous) {
    Ov002_StartMarkOncePerTurn(effect, previous);
    Ov002_RequestDiscardAsCost(effect->player, 1, 0, 1);
    return 1;
}
