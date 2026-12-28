#include "../game/ov002_effect_steps.h"

extern void Ov002_TributeOwnSlot(int bit, int fld);

int Ov002_StartTributeSelf(Ov002Effect *effect, Ov002Effect *unusedPrevious) {
    Ov002_TributeOwnSlot(effect->player, effect->slot);
    return 1;
}
