#include "../game/ov002_effect_steps.h"

extern int Ov002_StartChooseEffectAndPayCost(Ov002Effect *effect, Ov002Effect *previous);
extern int Ov002_StartMarkOncePerTurn(Ov002Effect *effect, Ov002Effect *unusedPrevious);

int Ov002_StartMarkMonsterOrChooseEffect(Ov002Effect *effect, Ov002Effect *previous) {
    if (effect->slot <= LAST_MONSTER_SLOT) {
        return Ov002_StartMarkOncePerTurn(effect, previous);
    }
    return Ov002_StartChooseEffectAndPayCost(effect, previous);
}
