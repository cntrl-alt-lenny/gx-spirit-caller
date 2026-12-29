#include "../game/ov002_effect_steps.h"
#include "../game/ov002_start_effect.h"

int Ov002_StartMarkMonsterOrChooseEffect(Ov002Effect *effect, Ov002Effect *previous) {
    if (effect->slot <= LAST_MONSTER_SLOT) {
        return Ov002_StartMarkOncePerTurn(effect, previous);
    }
    return Ov002_StartChooseEffectAndPayCost(effect, previous);
}
