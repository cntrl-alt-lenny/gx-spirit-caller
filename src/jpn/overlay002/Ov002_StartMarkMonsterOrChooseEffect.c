#include "../game/ov002_effect_steps.h"

extern int Ov002_StartChooseEffectAndPayCost(void *effect, int previous);
extern int Ov002_StartMarkOncePerTurn(void *effect, int);

int Ov002_StartMarkMonsterOrChooseEffect(Ov002Effect *effect, int previous) {
    if (effect->slot <= LAST_MONSTER_SLOT) {
        return Ov002_StartMarkOncePerTurn(effect, previous);
    }
    return Ov002_StartChooseEffectAndPayCost(effect, previous);
}
