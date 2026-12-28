#include "../game/ov002_effect_steps.h"

extern int Ov002_StartPayLifePoints(Ov002Effect *effect, Ov002Effect *unusedPrevious);

int Ov002_StartInjectionFairyLily(Ov002Effect *effect, Ov002Effect *previous) {
    Ov002_QueueAddSlotEffect(effect->player, effect->slot, effect->id, 4, 0);
    return Ov002_StartPayLifePoints(effect, previous);
}
